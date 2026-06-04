#ifndef __TASK_SERVO_H
#define __TASK_SERVO_H

#include "FreeRTOS.h"
#include "task.h"


extern TaskHandle_t task_servo_handle;

// 定义你在 SysConfig 里配置的 50Hz 舵机控制参数 (Period: 64000)
// 标称模拟舵机：0.5ms(0度) 到 2.5ms(180度)
// 0.5ms 在 20ms 周期中的占空比计数值 = 64000 * (0.5 / 20.0) = 1600
// 2.5ms 在 20ms 周期中的占空比计数值 = 64000 * (2.5 / 20.0) = 8000
#define SERVO_CLOSE_PWM    1600  // 闸门关闭/机械爪初始位置
#define SERVO_OPEN_PWM     8000  // 闸门完全打开投放

/**
 * @brief 舵机动作投放任务（被动挂起模式，全生命周期死守仅限3次动作）
 */
void task_servo_update(void *argument);

#endif /* __TASK_SERVO_H */