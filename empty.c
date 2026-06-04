#include "ti_msp_dl_config.h" 
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "task_motor.h"
#include "uart_pi.h"
#include "task_servo.h"
#include "sys_state.h"

volatile uint8_t system_health_flags = 0;
volatile size_t system_free_heap_bytes;

extern void GROUP1_IRQHandler(void);
extern void xPortPendSVHandler(void);
extern void vPortSVCHandler(void);
extern void xPortSysTickHandler(void);

TaskHandle_t task_led_handle = NULL;

/**
 * @brief 
 */
void task_led_update(void *argument)
{
    for(;;)
    {
			system_free_heap_bytes = xPortGetFreeHeapSize();
        DL_GPIO_togglePins(led_PORT, led_green_PIN);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

int main(void)
{
    SYSCFG_DL_init();
    extern void xPortPendSVHandler(void);
    extern void xPortSysTickHandler(void);
    // queue_target_speed = xQueueCreate(1, sizeof(float) * 2);
    queue_target_speed = xQueueCreate(1, sizeof(struct { float linear_x; float angular_z; }));
    sem_uart_rx = xSemaphoreCreateBinary();
    if (queue_target_speed != NULL && sem_uart_rx != NULL)
    {

        
        xTaskCreate(task_motor_update, "motor_task", 1024, NULL, 3, &task_motor_handle);
        xTaskCreate(uart_pi_update,    "uart_pi",    1024, NULL, 2, &uart_pi_handle);
        xTaskCreate(task_servo_update, "servo_task", 512, NULL, 1, &task_servo_handle);
        xTaskCreate(task_led_update,   "led_task",   512, NULL, 1, &task_led_handle); 

   
        DL_Interrupt_registerInterrupt(GPIOA_INT_IRQn, GROUP1_IRQHandler);
        NVIC_SetPriority(GPIOA_INT_IRQn, 5); 
        NVIC_EnableIRQ(UART2_INT_IRQn);
        NVIC_EnableIRQ(GPIOA_INT_IRQn);    
        vTaskStartScheduler();
    }

    while (1) 
    {
        __BKPT(0); 
    }
}


void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
    static StaticTask_t xIdleTaskTCB;
    static StackType_t uxIdleTaskStack[ configMINIMAL_STACK_SIZE ];
    *ppxIdleTaskTCBBuffer = &xIdleTaskTCB;
    *ppxIdleTaskStackBuffer = uxIdleTaskStack;
    *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
}

void vApplicationGetTimerTaskMemory( StaticTask_t **ppxTimerTaskTCBBuffer, StackType_t **ppxTimerTaskStackBuffer, uint32_t *pulTimerTaskStackSize )
{
    static StaticTask_t xTimerTaskTCB;
    static StackType_t uxIdleTaskStack[ configTIMER_TASK_STACK_DEPTH ];
    *ppxTimerTaskTCBBuffer = &xTimerTaskTCB;
    *ppxTimerTaskStackBuffer = uxIdleTaskStack;
    *pulTimerTaskStackSize = configTIMER_TASK_STACK_DEPTH;
}

void vApplicationStackOverflowHook( TaskHandle_t xTask, char *pcTaskName )
{
    while( 1 );
}

void vApplicationIdleHook(void)
{
   
}