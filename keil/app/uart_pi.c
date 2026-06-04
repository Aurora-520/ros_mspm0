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
            
            if (sem_uart_rx != NULL) {
                xSemaphoreGiveFromISR(sem_uart_rx, &xHigherPriorityTaskWoken);
            }
            break;
        default:
            break;
    }
    

    portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}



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
    uint8_t data_buf[16]; 
    uint8_t data_idx = 0;
    uint8_t checksum = 0;
    

    struct { float linear_x; float angular_z; } parsed_speed;
    
    for(;;)
    {

        if (xSemaphoreTake(sem_uart_rx, portMAX_DELAY) == pdTRUE)
        {

            while (rx_tail != rx_head) 
            {
                uint8_t byte = rx_buffer[rx_tail];
                rx_tail = (rx_tail + 1) % RX_BUFFER_SIZE;
                
   
                switch (state) {
                    case WAIT_HEADER1:
                        if (byte == 0xAA) state = WAIT_HEADER2;
                        break;
                        
                    case WAIT_HEADER2:
                        if (byte == 0x55) state = WAIT_CMD;
                        else state = WAIT_HEADER1;
                        break;
                        
                    case WAIT_CMD:
                        cmd = byte;
                        checksum = cmd; 
                        state = WAIT_LEN;
                        break;
                        
                    case WAIT_LEN:
                        len = byte;
                        checksum += len;
                        data_idx = 0;
                        if (len > 16) state = WAIT_HEADER1; 长绝对是错位了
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
                            if (cmd == 0x01 && len == 8) {

                                memcpy(&parsed_speed.linear_x, &data_buf[0], 4);
                                memcpy(&parsed_speed.angular_z, &data_buf[4], 4);
                                
                                if(queue_target_speed != NULL) {
                                    xQueueOverwrite(queue_target_speed, &parsed_speed); 
                                }
                            }
                            else if (cmd == 0x02 && len == 1) {

                                uint32_t servo_id = data_buf[0]; 
                                
                                if(task_servo_handle != NULL) {
                                    xTaskNotify(task_servo_handle, servo_id, eSetValueWithOverwrite);
                                }
                            }
                        }
                        state = WAIT_HEADER1; 
                        break;
                }
            }

       
            taskENTER_CRITICAL();
            system_health_flags |= (1 << 1);
            taskEXIT_CRITICAL();
        }
    }
}