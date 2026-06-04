#ifndef __TASK_MOTOR_H
#define __TASK_MOTOR_H
#include "FreeRTOS.h"
#include "task.h"

extern QueueHandle_t queue_targetspeed;
extern TaskHandle_t task_motor_handle;
void task_motor_update(void *argument);


#endif