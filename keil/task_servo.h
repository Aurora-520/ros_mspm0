#ifndef __TASK_SERVO_H
#define __TASK_SERVO_H

#include "FreeRTOS.h"
#include "task.h"

extern TaskHandle_t task_servo_handle;

#define SERVO_CLOSE_PWM    1600 
#define SERVO_OPEN_PWM     8000 

void task_servo_update(void *argument);

#endif /* __TASK_SERVO_H */