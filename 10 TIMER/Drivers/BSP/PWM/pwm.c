#include "./BSP/PWM/pwm.h"

TIM_HandleTypeDef g_tim_pwm_handle;

void pwm_init(uint16_t arr, uint16_t psc)
{
    GPIO_InitTypeDef gpio_init_struct = {0};
    TIM_OC_InitTypeDef tim_oc_init_struct = {0};

    PWM_TIMX_CLK_ENABLE();
    PWM_GPIO_CLK_ENABLE();

    // PE1 配置
    gpio_init_struct.Pin = PWM_GPIO_PIN;
    gpio_init_struct.Mode = GPIO_MODE_AF_PP;
    gpio_init_struct.Pull = GPIO_NOPULL;
    gpio_init_struct.Speed = GPIO_SPEED_FREQ_HIGH;
    gpio_init_struct.Alternate = PWM_GPIO_AF;
    HAL_GPIO_Init(PWM_GPIO_PORT, &gpio_init_struct);

    // TIM1 配置
    g_tim_pwm_handle.Instance = PWM_TIMX;
    g_tim_pwm_handle.Init.Prescaler = psc;
    g_tim_pwm_handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    g_tim_pwm_handle.Init.Period = arr;
    g_tim_pwm_handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    g_tim_pwm_handle.Init.RepetitionCounter = 0;
    HAL_TIM_PWM_Init(&g_tim_pwm_handle);

    // 关键：低电平点亮 → 极性设置为 LOW
    tim_oc_init_struct.OCMode = TIM_OCMODE_PWM1;
    tim_oc_init_struct.Pulse = 0;
    tim_oc_init_struct.OCPolarity = TIM_OCPOLARITY_LOW;
    tim_oc_init_struct.OCFastMode = TIM_OCFAST_DISABLE;
    HAL_TIM_PWM_ConfigChannel(&g_tim_pwm_handle, &tim_oc_init_struct, PWM_TIMX_CH);

    // 高级定时器必须开启：PWM + 主输出
    HAL_TIM_PWM_Start(&g_tim_pwm_handle, PWM_TIMX_CH);
    __HAL_TIM_MOE_ENABLE(&g_tim_pwm_handle);
}

// 占空比 0~100
// 0 = 最亮
// 100 = 熄灭
void pwm_set_duty(uint8_t duty)
{
    uint16_t ccr;
    if(duty > 100) duty = 100;

    ccr = (uint32_t)duty * (g_tim_pwm_handle.Init.Period + 1) / 100;
    __HAL_TIM_SET_COMPARE(&g_tim_pwm_handle, PWM_TIMX_CH, ccr);
}

