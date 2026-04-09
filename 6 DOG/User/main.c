#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"
#include "./BSP/WDG/wdg.h"
// 1. 包含头文件（你自己写，6个全要）


// 函数声明：判断是不是看门狗复位（我帮你声明，逻辑你自己想）
void check_reset_source(void);

int main(void)
{
    // 2. 定义变量（你自己写）
    uint32_t last_feed = 0;
    uint32_t last_led1 = 0;
    uint32_t last_print = 0;
    uint8_t key_val;

    // 3. 初始化（你自己写，一个都不能少）
    HAL_Init();
    sys_stm32_clock_init(85,2,2,4,8);
    delay_init(170);
    usart_init(115200);
    led_init();
    key_init();

    // 4. 检查复位源（判断是不是看门狗复位）
    check_reset_source();

    // 5. 开机动作
    LED0(0);                 // 点亮LED0
    printf("========== System Start ==========\r\n");

    // 6. 延时再初始化看门狗
    delay_ms(100);

    // 7. 初始化看门狗
    // 提示：预分频64，重装载值800 (溢出时间约1.6秒)
    iwdg_init(IWDG_PRESCALER_64 , 800);

    while(1)
    {

//        // 8. 自动喂狗逻辑 (400ms一次)
//        if(HAL_GetTick() - last_feed >= 400)
//        {
//            iwdg_feed();
//            last_feed = HAL_GetTick();
//            printf("Auto Feed Dog!\r\n");
//        }

        // 9. LED1 闪烁 (600ms一次)
        if(HAL_GetTick() - last_led1 >= 600)
        {
            LED1_TOGGLE();
            last_led1 = HAL_GetTick();
        }

        // 10. 运行状态打印 (1200ms一次)
        if(HAL_GetTick() - last_print >= 1200)
        {
            printf("System Running...\r\n");
            last_print = HAL_GetTick();
        }

        // 11. 按键扫描 (所有按键功能都要有)
        key_val = key_scan(0);
        if(key_val == KEY0_PRES)       // KEY0按下
        {

            printf("KEY0 Pressed! LED2 Toggled!\r\n");
        }
        else if(key_val == KEY1_PRES)  // KEY1按下
        {
            iwdg_feed();            // 手动喂狗
            printf("KEY1 Pressed! Manual Feed Dog!\r\n");
        }

        delay_ms(10);
    }
}

// 12. 检查复位源函数（你自己写逻辑）
void check_reset_source(void)
{
    // 提示：用 __HAL_RCC_GET_FLAG() 函数检查
    // 检查 RCC_FLAG_IWDGRST 标志位
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) == SET)
    {
        printf(">>> Watchdog Reset Occurred!\r\n");
        __HAL_RCC_CLEAR_RESET_FLAGS(); // 清除复位标志
    }
    else
    {
        printf(">>> Power On Reset\r\n");
    }
}

