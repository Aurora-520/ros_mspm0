#ifndef __TASK_MOTOR_H
#define __TASK_MOTOR_H

#include "FreeRTOS.h"
#include "queue.h"
#include "task.h"

typedef struct {
    float Kp;               // 比例系数
    float Ki;               // 积分系数
    float Kd;               // 微分系数
    float kp_out;            // 比例项输出
    float ki_out;            // 积分项输出  
    float kd_out;            // 微分项输出
    float target;           // 目标设定速度 (m/s)
    float feedback;         // 当前真实反馈速度 (m/s)
    float error_curr;       // 当前误差 e(k)
    float error_last;       // 上一次误差 e(k-1)
    float error_prev;       // 上上次误差 e(k-2)
    float output;           // PID 最终计算出的控制增量及累加 PWM 输出
    float out_max;          // PWM 输出上限限幅 (对应定时器 Period 的 8000)
    float out_min;          // PWM 输出下限限幅 (对应 -8000)
} PID_TypeDef;


extern TaskHandle_t task_motor_handle;
extern QueueHandle_t queue_target_speed;

extern volatile float current_speed_left;
extern volatile float current_speed_right;
extern volatile PID_TypeDef pid_left;
extern volatile PID_TypeDef pid_right;
extern volatile int32_t Soft_encoder_right_cnt;


void task_motor_update(void *argument);
void Motor_Left_SetPWM(int32_t pwm);
void Motor_Right_SetPWM(int32_t pwm);

#endif /* __TASK_MOTOR_H */