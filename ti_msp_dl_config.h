/*
 * Copyright (c) 2023, Texas Instruments Incorporated - http://www.ti.com
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * *  Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 *
 * *  Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * *  Neither the name of Texas Instruments Incorporated nor the names of
 *    its contributors may be used to endorse or promote products derived
 *    from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *  ============ ti_msp_dl_config.h =============
 *  Configured MSPM0 DriverLib module declarations
 *
 *  DO NOT EDIT - This file is generated for the MSPM0G350X
 *  by the SysConfig tool.
 */
#ifndef ti_msp_dl_config_h
#define ti_msp_dl_config_h

#define CONFIG_MSPM0G350X
#define CONFIG_MSPM0G3507

#if defined(__ti_version__) || defined(__TI_COMPILER_VERSION__)
#define SYSCONFIG_WEAK __attribute__((weak))
#elif defined(__IAR_SYSTEMS_ICC__)
#define SYSCONFIG_WEAK __weak
#elif defined(__GNUC__)
#define SYSCONFIG_WEAK __attribute__((weak))
#endif

#include <ti/devices/msp/msp.h>
#include <ti/driverlib/driverlib.h>
#include <ti/driverlib/m0p/dl_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 *  ======== SYSCFG_DL_init ========
 *  Perform all required MSP DL initialization
 *
 *  This function should be called once at a point before any use of
 *  MSP DL.
 */


/* clang-format off */

#define POWER_STARTUP_DELAY                                                (16)


#define CPUCLK_FREQ                                                     80000000
/* Defines for SYSPLL_ERR_01 Workaround */
/* Represent 1.000 as 1000 */
#define FLOAT_TO_INT_SCALE                                               (1000U)
#define FCC_EXPECTED_RATIO                                                  2500
#define FCC_UPPER_BOUND                       (FCC_EXPECTED_RATIO * (1 + 0.003))
#define FCC_LOWER_BOUND                       (FCC_EXPECTED_RATIO * (1 - 0.003))

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);


/* Defines for pwm_servo */
#define pwm_servo_INST                                                     TIMA0
#define pwm_servo_INST_IRQHandler                               TIMA0_IRQHandler
#define pwm_servo_INST_INT_IRQN                                 (TIMA0_INT_IRQn)
#define pwm_servo_INST_CLK_FREQ                                          3200000
/* GPIO defines for channel 0 */
#define GPIO_pwm_servo_C0_PORT                                             GPIOA
#define GPIO_pwm_servo_C0_PIN                                      DL_GPIO_PIN_0
#define GPIO_pwm_servo_C0_IOMUX                                   (IOMUX_PINCM1)
#define GPIO_pwm_servo_C0_IOMUX_FUNC                  IOMUX_PINCM1_PF_TIMA0_CCP0
#define GPIO_pwm_servo_C0_IDX                                DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_pwm_servo_C1_PORT                                             GPIOA
#define GPIO_pwm_servo_C1_PIN                                      DL_GPIO_PIN_1
#define GPIO_pwm_servo_C1_IOMUX                                   (IOMUX_PINCM2)
#define GPIO_pwm_servo_C1_IOMUX_FUNC                  IOMUX_PINCM2_PF_TIMA0_CCP1
#define GPIO_pwm_servo_C1_IDX                                DL_TIMER_CC_1_INDEX
/* GPIO defines for channel 2 */
#define GPIO_pwm_servo_C2_PORT                                             GPIOB
#define GPIO_pwm_servo_C2_PIN                                      DL_GPIO_PIN_4
#define GPIO_pwm_servo_C2_IOMUX                                  (IOMUX_PINCM17)
#define GPIO_pwm_servo_C2_IOMUX_FUNC                 IOMUX_PINCM17_PF_TIMA0_CCP2
#define GPIO_pwm_servo_C2_IDX                                DL_TIMER_CC_2_INDEX

/* Defines for pwm_motor_a */
#define pwm_motor_a_INST                                                   TIMG7
#define pwm_motor_a_INST_IRQHandler                             TIMG7_IRQHandler
#define pwm_motor_a_INST_INT_IRQN                               (TIMG7_INT_IRQn)
#define pwm_motor_a_INST_CLK_FREQ                                       80000000
/* GPIO defines for channel 0 */
#define GPIO_pwm_motor_a_C0_PORT                                           GPIOB
#define GPIO_pwm_motor_a_C0_PIN                                   DL_GPIO_PIN_15
#define GPIO_pwm_motor_a_C0_IOMUX                                (IOMUX_PINCM32)
#define GPIO_pwm_motor_a_C0_IOMUX_FUNC               IOMUX_PINCM32_PF_TIMG7_CCP0
#define GPIO_pwm_motor_a_C0_IDX                              DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_pwm_motor_a_C1_PORT                                           GPIOB
#define GPIO_pwm_motor_a_C1_PIN                                   DL_GPIO_PIN_16
#define GPIO_pwm_motor_a_C1_IOMUX                                (IOMUX_PINCM33)
#define GPIO_pwm_motor_a_C1_IOMUX_FUNC               IOMUX_PINCM33_PF_TIMG7_CCP1
#define GPIO_pwm_motor_a_C1_IDX                              DL_TIMER_CC_1_INDEX

/* Defines for pwm_motor_b */
#define pwm_motor_b_INST                                                   TIMA1
#define pwm_motor_b_INST_IRQHandler                             TIMA1_IRQHandler
#define pwm_motor_b_INST_INT_IRQN                               (TIMA1_INT_IRQn)
#define pwm_motor_b_INST_CLK_FREQ                                       80000000
/* GPIO defines for channel 0 */
#define GPIO_pwm_motor_b_C0_PORT                                           GPIOB
#define GPIO_pwm_motor_b_C0_PIN                                    DL_GPIO_PIN_2
#define GPIO_pwm_motor_b_C0_IOMUX                                (IOMUX_PINCM15)
#define GPIO_pwm_motor_b_C0_IOMUX_FUNC               IOMUX_PINCM15_PF_TIMA1_CCP0
#define GPIO_pwm_motor_b_C0_IDX                              DL_TIMER_CC_0_INDEX
/* GPIO defines for channel 1 */
#define GPIO_pwm_motor_b_C1_PORT                                           GPIOB
#define GPIO_pwm_motor_b_C1_PIN                                    DL_GPIO_PIN_3
#define GPIO_pwm_motor_b_C1_IOMUX                                (IOMUX_PINCM16)
#define GPIO_pwm_motor_b_C1_IOMUX_FUNC               IOMUX_PINCM16_PF_TIMA1_CCP1
#define GPIO_pwm_motor_b_C1_IDX                              DL_TIMER_CC_1_INDEX




/* Defines for qei_r */
#define qei_r_INST                                                         TIMG8
#define qei_r_INST_IRQHandler                                   TIMG8_IRQHandler
#define qei_r_INST_INT_IRQN                                     (TIMG8_INT_IRQn)
/* Pin configuration defines for qei_r PHA Pin */
#define GPIO_qei_r_PHA_PORT                                                GPIOA
#define GPIO_qei_r_PHA_PIN                                        DL_GPIO_PIN_26
#define GPIO_qei_r_PHA_IOMUX                                     (IOMUX_PINCM59)
#define GPIO_qei_r_PHA_IOMUX_FUNC                    IOMUX_PINCM59_PF_TIMG8_CCP0
/* Pin configuration defines for qei_r PHB Pin */
#define GPIO_qei_r_PHB_PORT                                                GPIOA
#define GPIO_qei_r_PHB_PIN                                        DL_GPIO_PIN_27
#define GPIO_qei_r_PHB_IOMUX                                     (IOMUX_PINCM60)
#define GPIO_qei_r_PHB_IOMUX_FUNC                    IOMUX_PINCM60_PF_TIMG8_CCP1
/* Pin configuration defines for qei_r IDX Pin */
#define GPIO_qei_r_IDX_PORT                                                GPIOA
#define GPIO_qei_r_IDX_PIN                                         DL_GPIO_PIN_7
#define GPIO_qei_r_IDX_IOMUX                                     (IOMUX_PINCM14)
#define GPIO_qei_r_IDX_IOMUX_FUNC                     IOMUX_PINCM14_PF_TIMG8_IDX


/* Defines for uart_pi */
#define uart_pi_INST                                                       UART2
#define uart_pi_INST_FREQUENCY                                          80000000
#define uart_pi_INST_IRQHandler                                 UART2_IRQHandler
#define uart_pi_INST_INT_IRQN                                     UART2_INT_IRQn
#define GPIO_uart_pi_RX_PORT                                               GPIOB
#define GPIO_uart_pi_TX_PORT                                               GPIOB
#define GPIO_uart_pi_RX_PIN                                       DL_GPIO_PIN_18
#define GPIO_uart_pi_TX_PIN                                       DL_GPIO_PIN_17
#define GPIO_uart_pi_IOMUX_RX                                    (IOMUX_PINCM44)
#define GPIO_uart_pi_IOMUX_TX                                    (IOMUX_PINCM43)
#define GPIO_uart_pi_IOMUX_RX_FUNC                     IOMUX_PINCM44_PF_UART2_RX
#define GPIO_uart_pi_IOMUX_TX_FUNC                     IOMUX_PINCM43_PF_UART2_TX
#define uart_pi_BAUD_RATE                                               (115200)
#define uart_pi_IBRD_80_MHZ_115200_BAUD                                     (43)
#define uart_pi_FBRD_80_MHZ_115200_BAUD                                     (26)
/* Defines for UART_0 */
#define UART_0_INST                                                        UART0
#define UART_0_INST_FREQUENCY                                           80000000
#define UART_0_INST_IRQHandler                                  UART0_IRQHandler
#define UART_0_INST_INT_IRQN                                      UART0_INT_IRQn
#define GPIO_UART_0_RX_PORT                                                GPIOA
#define GPIO_UART_0_TX_PORT                                                GPIOA
#define GPIO_UART_0_RX_PIN                                        DL_GPIO_PIN_11
#define GPIO_UART_0_TX_PIN                                        DL_GPIO_PIN_10
#define GPIO_UART_0_IOMUX_RX                                     (IOMUX_PINCM22)
#define GPIO_UART_0_IOMUX_TX                                     (IOMUX_PINCM21)
#define GPIO_UART_0_IOMUX_RX_FUNC                      IOMUX_PINCM22_PF_UART0_RX
#define GPIO_UART_0_IOMUX_TX_FUNC                      IOMUX_PINCM21_PF_UART0_TX
#define UART_0_BAUD_RATE                                                (115200)
#define UART_0_IBRD_80_MHZ_115200_BAUD                                      (43)
#define UART_0_FBRD_80_MHZ_115200_BAUD                                      (26)





/* Port definition for Pin Group led */
#define led_PORT                                                         (GPIOB)

/* Defines for green: GPIOB.22 with pinCMx 50 on package pin 21 */
#define led_green_PIN                                           (DL_GPIO_PIN_22)
#define led_green_IOMUX                                          (IOMUX_PINCM50)
/* Port definition for Pin Group motor_phase */
#define motor_phase_PORT                                                 (GPIOA)

/* Defines for phase_left_a: GPIOA.22 with pinCMx 47 on package pin 18 */
// pins affected by this interrupt request:["phase_left_a","phase_left_b"]
#define motor_phase_INT_IRQN                                    (GPIOA_INT_IRQn)
#define motor_phase_INT_IIDX                    (DL_INTERRUPT_GROUP1_IIDX_GPIOA)
#define motor_phase_phase_left_a_IIDX                       (DL_GPIO_IIDX_DIO22)
#define motor_phase_phase_left_a_PIN                            (DL_GPIO_PIN_22)
#define motor_phase_phase_left_a_IOMUX                           (IOMUX_PINCM47)
/* Defines for phase_left_b: GPIOA.15 with pinCMx 37 on package pin 8 */
#define motor_phase_phase_left_b_IIDX                       (DL_GPIO_IIDX_DIO15)
#define motor_phase_phase_left_b_PIN                            (DL_GPIO_PIN_15)
#define motor_phase_phase_left_b_IOMUX                           (IOMUX_PINCM37)


/* clang-format on */

void SYSCFG_DL_init(void);
void SYSCFG_DL_initPower(void);
void SYSCFG_DL_GPIO_init(void);
void SYSCFG_DL_SYSCTL_init(void);

bool SYSCFG_DL_SYSCTL_SYSPLL_init(void);
void SYSCFG_DL_pwm_servo_init(void);
void SYSCFG_DL_pwm_motor_a_init(void);
void SYSCFG_DL_pwm_motor_b_init(void);
void SYSCFG_DL_qei_r_init(void);
void SYSCFG_DL_uart_pi_init(void);
void SYSCFG_DL_UART_0_init(void);


bool SYSCFG_DL_saveConfiguration(void);
bool SYSCFG_DL_restoreConfiguration(void);

#ifdef __cplusplus
}
#endif

#endif /* ti_msp_dl_config_h */
