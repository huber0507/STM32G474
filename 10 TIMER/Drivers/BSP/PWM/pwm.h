#ifndef __PWM_H
#define __PWM_H

#include "./SYSTEM/sys/sys.h"

// 正点原子 G474 官方正确：PE1 = TIM1_CH2 (AF6)
#define PWM_TIMX                          TIM1
#define PWM_TIMX_CH                       TIM_CHANNEL_2
#define PWM_TIMX_CLK_ENABLE()             do{ __HAL_RCC_TIM1_CLK_ENABLE(); }while(0)

#define PWM_GPIO_PORT                     GPIOE
#define PWM_GPIO_PIN                      GPIO_PIN_1
#define PWM_GPIO_CLK_ENABLE()             do{ __HAL_RCC_GPIOE_CLK_ENABLE(); }while(0)
#define PWM_GPIO_AF                       6       // 官方正确：PE1 映射 TIM1_CH2

void pwm_init(uint16_t arr, uint16_t psc);
void pwm_set_duty(uint8_t duty);

#endif

