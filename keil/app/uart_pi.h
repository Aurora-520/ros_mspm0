#ifndef __UART_PI_H
#define __UART_PI_H

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

extern TaskHandle_t uart_pi_handle;
extern SemaphoreHandle_t sem_uart_rx;

void uart_pi_update(void *argument);

#endif