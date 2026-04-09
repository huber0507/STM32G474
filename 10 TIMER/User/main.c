// ==================== 头文件区 ====================
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/TIMER/btim.h"
#include "./BSP/RTC/rtc.h"
#include <math.h>   // 正弦波需要

// ==================== 主函数 ====================
int main(void)
{
    static uint32_t last_update = 0;
    float rad = 0.0f;       // 正弦角度
    uint8_t bright = 0;      // 最终亮度 10%~100%
    
    uint8_t h, m, s;

    HAL_Init();
    sys_stm32_clock_init(85, 2, 2, 4, 8);
    delay_init(170);
    usart_init(115200);
    led_init();
    lcd_init();
    btim_timx_int_init(999, 169);
    rtc_init();

    lcd_clear(WHITE);
    lcd_show_string(10,10,200,32,32,"SINE BREATHE",RED);

    while(1)
    {
        // ==================== 【正弦波呼吸】你要的核心算法 ====================
        if(g_btim_tim_cnt - last_update >= 20)  // 20ms 更新一次
        {
            last_update = g_btim_tim_cnt;
            
            // 你的正弦波公式
            float val = sinf(rad);
            rad += 0.03f;
            if(rad > 6.28318f) rad = 0;  // 2π 归零
            
            // 映射亮度：10% ~ 100%（不熄灭）
            bright = (uint8_t)(10 + (90 * (val + 1.0f) / 2.0f));

            // 输出亮度（值越小 = 越亮）
            LED1(0);
            delay_us(bright);
            LED1(1);
            delay_us(100 - bright);
        }

        // ==================== RTC 时间显示 ====================
        if(g_btim_tim_cnt % 500 == 0)
        {
            rtc_get_time(&h, &m, &s, NULL);
            lcd_show_xnum(70, 50, h, 2,24,0,RED);
            lcd_show_string(92,50,20,24,24,":",RED);
            lcd_show_xnum(104,50,m,2,24,0,RED);
            lcd_show_string(126,50,20,24,24,":",RED);
            lcd_show_xnum(138,50,s,2,24,0,RED);
        }
    }
}


