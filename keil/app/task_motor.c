#include "task_motor.h"
#include "sys_state.h"
#include "ti_msp_dl_config.h"

QueueHandle_t queue_target_speed = NULL;
TaskHandle_t task_motor_handle = NULL;

#define WHEEL_DIAMETER    0.065f     
#define PI                3.1415926f
#define MOTOR_GEAR_RATIO  21.3f      
#define LINES_PER_ROUND   11.0f      
#define MAX_PWM_LOAD      8000
#define MAX_SAFE_PWM      8000 	

volatile float current_speed_left = 0.0f;
volatile float current_speed_right = 0.0f;
volatile uint32_t debug_left_interrupt_total_cnt = 0;
volatile int32_t Soft_encoder_left_cnt = 0;
volatile int32_t left_pwm_out = 0;
volatile int32_t right_pwm_out = 0;
volatile PID_TypeDef pid_left;
volatile PID_TypeDef pid_right;
volatile float target= 0.25f;
volatile float debug_die = 3200.0f;

void Motor_PID_Init(volatile PID_TypeDef *pid, float kp, float ki, float kd)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
    pid->kp_out = 0.0f;
    pid->ki_out = 0.0f; 
    pid->kd_out = 0.0f;
    pid->target = 0.0f;
    pid->feedback = 0.0f;
    pid->error_curr = 0.0f;
    pid->error_last = 0.0f;
    pid->error_prev = 0.0f;
    pid->output = 0.0f;
    pid->out_max = 8000.0f; 
    pid->out_min = -8000.0f;
}


int32_t Motor_PID_Calculate(volatile PID_TypeDef *pid, float next_feedback)
{
    extern volatile PID_TypeDef pid_left;
    static uint8_t boost_stage_left = 0;  
    static uint8_t boost_stage_right = 0; 
  
    static float last_target_left = 0.0f;
    static float last_target_right = 0.0f;

    static float last_feedback_left = 0.0f;
    static float last_feedback_right = 0.0f;

    uint8_t *boost_stage = (pid == &pid_left) ? &boost_stage_left : &boost_stage_right;
    float *last_target = (pid == &pid_left) ? &last_target_left : &last_target_right;
    float *last_feedback = (pid == &pid_left) ? &last_feedback_left : &last_feedback_right;
    pid->feedback = next_feedback;

    if (pid->target > -0.001f && pid->target < 0.001f)
    {
        pid->output = 0.0f;       
        pid->error_last = 0.0f;   
        pid->error_prev = 0.0f;
        *boost_stage = 0;        
        *last_target = 0.0f;
        *last_feedback = 0.0f; 
        return 0;                 
    }

    if (pid->target * (*last_target) < 0.0f) 
    {
        *boost_stage = 0;          
    }

    *last_target = pid->target;   

    pid->error_curr = pid->target - pid->feedback;
    pid->kp_out = pid->Kp * (pid->error_curr - pid->error_last);
    pid->ki_out = pid->Ki * pid->error_curr; 
    pid->kd_out = pid->Kd * (pid->error_curr - 2.0f * pid->error_last + pid->error_prev);
    
    float delta_output = pid->kp_out + pid->ki_out + pid->kd_out;
    

    pid->output += delta_output;

    pid->error_prev = pid->error_last;
    pid->error_last = pid->error_curr;
    


    *last_feedback = pid->feedback; 

    float final_pwm = pid->output; 
    
    float switch_threshold = pid->target * 0.5f; 
    
    if (pid->target > 0.0f) 
    {
        if (*boost_stage == 0) 
        {
            final_pwm += debug_die; 
            
        
            if (pid->feedback >= switch_threshold) {
                *boost_stage = 1;       
                pid->output += debug_die;  
            }
        }
    }

    else if (pid->target < 0.0f)
    {
        if (*boost_stage == 0) 
        {
            final_pwm -= debug_die; 
            if (pid->feedback <= switch_threshold) {       
                *boost_stage = 1;         
                pid->output -= debug_die;   
            }
        }
    }


    if (final_pwm > pid->out_max) final_pwm = pid->out_max;
    if (final_pwm < pid->out_min) final_pwm = pid->out_min;
    
    if (pid->output > pid->out_max) pid->output = pid->out_max;
    if (pid->output < pid->out_min) pid->output = pid->out_min;
    
    return (int32_t)(final_pwm);
}



void Motor_Left_SetPWM(int32_t pwm)
{
     if (pwm > MAX_SAFE_PWM)  pwm = MAX_SAFE_PWM;
     if (pwm < -MAX_SAFE_PWM) pwm = -MAX_SAFE_PWM;

    if (pwm > 0) 
    {
        DL_TimerG_setCaptureCompareValue(TIMG7, pwm, DL_TIMER_CC_0_INDEX);
        DL_TimerA_setCaptureCompareValue(TIMA1, 0,DL_TIMER_CC_0_INDEX);
    }
    else if (pwm < 0)
    {
        DL_TimerG_setCaptureCompareValue(TIMG7, 0,DL_TIMER_CC_0_INDEX);
        DL_TimerA_setCaptureCompareValue(TIMA1, -pwm, DL_TIMER_CC_0_INDEX);
    }
    else 
    {
        DL_TimerG_setCaptureCompareValue(TIMG7, 0, DL_TIMER_CC_0_INDEX);
        DL_TimerA_setCaptureCompareValue(TIMA1, 0, DL_TIMER_CC_0_INDEX);
    }
 }

void Motor_Right_SetPWM(int32_t pwm)
{
    if (pwm > MAX_SAFE_PWM)  pwm = MAX_SAFE_PWM;
    if (pwm < -MAX_SAFE_PWM) pwm = -MAX_SAFE_PWM;

    if (pwm > 0) 
    {
        DL_TimerG_setCaptureCompareValue(TIMG7, pwm, DL_TIMER_CC_1_INDEX);
        DL_TimerA_setCaptureCompareValue(TIMA1, 0,DL_TIMER_CC_1_INDEX);
    }
    else if (pwm < 0)
    {
        DL_TimerG_setCaptureCompareValue(TIMG7, 0,DL_TIMER_CC_1_INDEX);
        DL_TimerA_setCaptureCompareValue(TIMA1, -pwm, DL_TIMER_CC_1_INDEX);
    }
    else 
    {
        DL_TimerG_setCaptureCompareValue(TIMG7, 0, DL_TIMER_CC_1_INDEX);
        DL_TimerA_setCaptureCompareValue(TIMA1, 0, DL_TIMER_CC_1_INDEX);
    }
}

void task_motor_update(void *argument)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();

    const TickType_t xActionPeriod = pdMS_TO_TICKS(50); 
    
    struct { float linear_x; float angular_z; } rx_speed;
    
    int32_t pulse_left = 0;
    int16_t pulse_right = 0;

    Motor_PID_Init(&pid_right,4200.0f, 420.0f, 20.0f); 
    Motor_PID_Init(&pid_left, 4500.0f, 460.0f, 20.0f);


    for(;;)
    {
        if (xQueueReceive(queue_target_speed, &rx_speed, 0) == pdTRUE) 
        {
            // 中心轮距
            float wheel_base = 0.20f;      

            pid_left.target  = rx_speed.linear_x - (rx_speed.angular_z * wheel_base / 2.0f);
            pid_right.target = rx_speed.linear_x + (rx_speed.angular_z * wheel_base / 2.0f);
        }
        

        taskENTER_CRITICAL();

        int32_t pulse_left = Soft_encoder_left_cnt;
        Soft_encoder_left_cnt = 0;                 
        taskEXIT_CRITICAL();
        current_speed_left = ((float)pulse_left / (LINES_PER_ROUND * 4.0f * MOTOR_GEAR_RATIO)) * (WHEEL_DIAMETER * PI / 0.05f);

        int16_t pulse_right = (int16_t)DL_TimerG_getTimerCount(qei_r_INST);
        DL_TimerG_setTimerCount(qei_r_INST, 0);
        current_speed_right = -((float)pulse_right / (LINES_PER_ROUND * 4.0f * MOTOR_GEAR_RATIO)) * (WHEEL_DIAMETER * PI / 0.05f);

        left_pwm_out  = Motor_PID_Calculate(&pid_left,  current_speed_left);
        right_pwm_out = Motor_PID_Calculate(&pid_right, current_speed_right);
        Motor_Left_SetPWM(left_pwm_out);
        Motor_Right_SetPWM(right_pwm_out);
  
        taskENTER_CRITICAL();
        system_health_flags |= (1 << 0);
        taskEXIT_CRITICAL();

        vTaskDelayUntil(&xLastWakeTime, xActionPeriod);
    }
}


void GROUP1_IRQHandler(void)
{

    uint32_t local_status = DL_GPIO_getEnabledInterruptStatus(motor_phase_PORT, motor_phase_phase_left_a_PIN | motor_phase_phase_left_b_PIN);
    
    if (local_status & (motor_phase_phase_left_a_PIN | motor_phase_phase_left_b_PIN))
    {
        uint8_t A_state = (DL_GPIO_readPins(motor_phase_PORT, motor_phase_phase_left_a_PIN) > 0) ? 1 : 0;
        uint8_t B_state = (DL_GPIO_readPins(motor_phase_PORT, motor_phase_phase_left_b_PIN) > 0) ? 1 : 0;
        
        static uint8_t last_A = 0;
        static uint8_t last_B = 0;
        
        if (A_state != last_A || B_state != last_B)
        {
            if ((last_A == 0 && A_state == 1 && B_state == 0) ||
                (last_A == 1 && A_state == 0 && B_state == 1) ||
                (last_B == 0 && B_state == 1 && A_state == 1) ||
                (last_B == 1 && B_state == 0 && A_state == 0))
            {
                Soft_encoder_left_cnt++;
            }
            else
            {
                Soft_encoder_left_cnt--; 
            }
        }
        
        last_A = A_state;
        last_B = B_state;
        
        DL_GPIO_clearInterruptStatus(motor_phase_PORT, motor_phase_phase_left_a_PIN | motor_phase_phase_left_b_PIN);
    }
}
