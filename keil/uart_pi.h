#ifndef __TASK_COMM_H
#define __TASK_COMM_H

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"


extern TaskHandle_t uart_pi_handle;

// 导出串口接收完成的同步二值信号量
extern SemaphoreHandle_t sem_uart_rx;

/**
 * @brief 上位机 UART 通信协议解析与分发任务
 */
void Task_uart_pi_update(void *argument);

#endif /* __TASK_COMM_H */