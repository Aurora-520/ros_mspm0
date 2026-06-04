#ifndef __SYS_STATE_H
#define __SYS_STATE_H

#include "FreeRTOS.h"

// 全局多任务健康监控标志位
// 位 0: Task_Motor 健康状态 (1 为活着)
// 位 1: Task_Comm  健康状态 (1 为活着)
extern volatile uint8_t system_health_flags;

#endif /* __SYS_STATE_H */