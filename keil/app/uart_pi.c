#include "uart_pi.h"
#include "sys_state.h"
#include "task_motor.h"
#include "task_servo.h"
#include "ti_msp_dl_config.h"
#include <string.h>

TaskHandle_t uart_pi_handle = NULL;
SemaphoreHandle_t sem_uart_rx = NULL;

#define RX_BUFFER_SIZE 256
volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
volatile uint16_t rx_head = 0;
volatile uint16_t rx_tail = 0;


void UART2_IRQHandler(void)
{
    BaseType_t xHigherPriorityTaskWoken = pdFALSE;
    switch (DL_UART_Main_getPendingInterrupt(uart_pi_INST)) {
        case DL_UART_MAIN_IIDX_RX:
  
            rx_buffer[rx_head] = DL_UART_Main_receiveData(uart_pi_INST);
            rx_head = (rx_head + 1) % RX_BUFFER_SIZE;
            
            // 掏完之后，释放信号量，叫醒在后台挂起等待的 uart_pi_update 任务
            if (sem_uart_rx != NULL) {
                xSemaphoreGiveFromISR(sem_uart_rx, &xHigherPriorityTaskWoken);
            }
            break;
        default:
            break;
    }
    
    // 如果唤醒的任务优先级更高，立刻触发一次任务调度
    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}


// ==========================================
// 🧠 核心解析状态机
// ==========================================
typedef enum {
    WAIT_HEADER1,
    WAIT_HEADER2,
    WAIT_CMD,
    WAIT_LEN,
    WAIT_DATA,
    WAIT_CHECKSUM
} ParseState;

void uart_pi_update(void *argument)
{
    ParseState state = WAIT_HEADER1;
    uint8_t cmd = 0;
    uint8_t len = 0;
    uint8_t data_buf[16]; // 临时存数据的池子
    uint8_t data_idx = 0;
    uint8_t checksum = 0;
    
    // 这个结构体必须和 task_motor 里的完全一致
    struct { float linear_x; float angular_z; } parsed_speed;
    
    for(;;)
    {
        // 阻塞死等串口中断释放的信号量 (不占任何CPU！)
        if (xSemaphoreTake(sem_uart_rx, portMAX_DELAY) == pdTRUE)
        {
            // 只要尾巴还没追上头，就说明缓冲里还有没读完的数据，死命读！
            while (rx_tail != rx_head) 
            {
                uint8_t byte = rx_buffer[rx_tail];
                rx_tail = (rx_tail + 1) % RX_BUFFER_SIZE;
                
                // 状态机解析流水线
                switch (state) {
                    case WAIT_HEADER1:
                        if (byte == 0xAA) state = WAIT_HEADER2;
                        break;
                        
                    case WAIT_HEADER2:
                        if (byte == 0x55) state = WAIT_CMD;
                        else state = WAIT_HEADER1; // 帧头不对，直接打回重练
                        break;
                        
                    case WAIT_CMD:
                        cmd = byte;
                        checksum = cmd; // 开始计算校验和
                        state = WAIT_LEN;
                        break;
                        
                    case WAIT_LEN:
                        len = byte;
                        checksum += len;
                        data_idx = 0;
                        if (len > 16) state = WAIT_HEADER1; // 防爆：长度太长绝对是错位了
                        else if (len == 0) state = WAIT_CHECKSUM;
                        else state = WAIT_DATA;
                        break;
                        
                    case WAIT_DATA:
                        data_buf[data_idx++] = byte;
                        checksum += byte;
                        if (data_idx >= len) state = WAIT_CHECKSUM;
                        break;
                        
                    case WAIT_CHECKSUM:
                        if (byte == checksum) 
                        {
                            // 💥 完美通过校验！开始分配工作！
                            if (cmd == 0x01 && len == 8) {
                                // 【控制底盘】提取浮点数
                                memcpy(&parsed_speed.linear_x, &data_buf[0], 4);
                                memcpy(&parsed_speed.angular_z, &data_buf[4], 4);
                                
                                if(queue_target_speed != NULL) {
                                    xQueueOverwrite(queue_target_speed, &parsed_speed); 
                                }
                            }
                            else if (cmd == 0x02 && len == 1) {
                                // 【控制舵机】读取第 0 个数据字节，里面装的就是“舵机编号”
                                // 假设树莓派发：0x00 代表舵机0，0x01 代表舵机1，0x02 代表舵机2
                                uint32_t servo_id = data_buf[0]; 
                                
                                // 把这个编号作为“任务通知的值 (Notify Value)”发送给舵机任务！
                                if(task_servo_handle != NULL) {
                                    xTaskNotify(task_servo_handle, servo_id, eSetValueWithOverwrite);
                                }
                            }
                        }
                        state = WAIT_HEADER1; // 跑完一次，归位等下一帧
                        break;
                }
            }

            // 标记通信任务处于健康存活状态
            taskENTER_CRITICAL();
            system_health_flags |= (1 << 1);
            taskEXIT_CRITICAL();
        }
    }
}