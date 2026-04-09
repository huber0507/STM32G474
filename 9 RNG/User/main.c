// ==================== 头文件区 ====================
// 这里包含你需要的所有头文件
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/LCD/lcd.h"
#include "./BSP/KEY/key.h"
#include "./BSP/BEEP/beep.h"
#include "./BSP/WDG/wdg.h"
#include "./BSP/RTC/rtc.h"
#include "./BSP/RNG/rng.h"
// ==================== 全局变量区 ====================
// 【任务1】在这里定义3个全局变量

// 你的代码写在这里：
uint32_t g_sys_time =0;
uint8_t g_led0_state =0;
uint8_t g_led1_state=0;
uint32_t g_rng_lucky = 0; 





// ==================== 主函数 ====================
int main(void)
{
    // ---------------- 局部变量区 ----------------


			uint32_t last_feed =0;
			uint32_t last_led1 =0;
			uint32_t last_print =0;
			uint32_t last_lcd =0;
			uint8_t key_val=0;
			uint32_t g_rng_num=0;

			uint32_t g_led1_interval = 1000; 
	
			
	
			//新增RTC部分的函数变量
			uint8_t hour, min, sec;    // 时,分,秒
			uint8_t year, month, date;  // 年(0-99,代表2000-2099),月,日
			uint8_t week, ampm;         // 星期,上午/下午


    // ---------------- 第1步：硬件初始化 ----------------
    // 【任务3】按顺序初始化硬件

			HAL_Init();
			sys_stm32_clock_init(85,2,2,4,8);
			delay_init(170);
			led_init();		
			key_init();
			beep_init();
			usart_init(115200);
			lcd_init();
			iwdg_init(IWDG_PRESCALER_64, 800);
			if(rng_init()!=0)
			{
				printf("Rng_Init Fail!\r\n");
			}
			else
			{
				printf("Rng_Init Success!\r\n");
			}
			


	
    // ---------------- 第2步：开机动作 ----------------
    // 【任务4】写开机动作
			lcd_clear(BLACK);
			LED0(0);
			BEEP(1);
			delay_ms(50);
			BEEP(0);
			check_reset_source();
			delay_ms(100);
			rtc_init();
			
			
		
		
			if(rtc_read_bkr(0) != 0x5050 && rtc_read_bkr(0) != 0x5051)
	{
			// 注意：year只填后两位！2026年就填26
			rtc_set_date(26, 3, 26, 4); // 设置日期：年(26),月(3),日(26),星期(4,代表周四)
			rtc_set_time(23, 29, 0, RTC_HOURFORMAT12_AM); // 设置时间：时(23),分(10),秒(0)
	}
		

    // ---------------- 第3步：主循环 ----------------
    while(1)
    {
        // 【任务5】按键扫描（永远放最前面）

			key_val=key_scan(0);


			//自动喂狗
			if(HAL_GetTick()-last_feed>=400)
			{
					iwdg_feed();
					last_feed=HAL_GetTick();
					printf("Auto Feed Dog!\r\n");
			}	


        // 【任务6】LED1心跳闪烁 (500ms一次)

			if(HAL_GetTick()-last_led1>=g_led1_interval)
			{
				LED1_TOGGLE();
				g_led1_state=!g_led1_state;
				g_led1_interval = rng_get_random_range(500, 2000);
				last_led1=HAL_GetTick();
			}


        // 【任务7】系统时间累加 (1000ms一次)

			if(HAL_GetTick()-last_print>=500)
			{
					// ? 分别获取时间和日期
					rtc_get_time(&hour, &min, &sec, &ampm);
					rtc_get_date(&year, &month, &date, &week);
					g_rng_num=rng_get_random_num();
					last_print=HAL_GetTick();
				printf(">>> RTC: 20%02d-%02d-%02d %02d:%02d:%02d | RNG: %" PRIu32 " \r\n", 
							 year, month, date, hour, min, sec,g_rng_num);
			}




        // 【任务8】LCD刷新显示 (200ms一次)

	
			if(HAL_GetTick()-last_lcd>=200)
			{
					lcd_update_display(year, month, date, hour, min, sec, g_led0_state, g_led1_state,g_rng_num);
					last_lcd=HAL_GetTick();
			}


        // 【任务9】按键逻辑

			if(key_val==KEY0_PRES)
			{
				iwdg_feed();
				last_feed = HAL_GetTick();
				g_rng_lucky = rng_get_random_range(1, 100);
				printf("KEY0 PRESSED! Lucky Num (1-100): %" PRIu32 "\r\n", g_rng_lucky);
					
				BEEP(1);
				delay_ms(50);
				BEEP(0);
				key_val=0;
				delay_ms(200);
				
			}
			else if(key_val==KEY1_PRES)
			{
				LED0_TOGGLE();
				g_led0_state=!g_led0_state;
				g_rng_lucky = rng_get_random_range(1000, 9999);
				printf("KEY1 PRESSED! Lucky Num (1000-9999): %" PRIu32 "\r\n", g_rng_lucky);
				BEEP(1);
				delay_ms(50);
				BEEP(0);
				key_val=0;
				delay_ms(200);
			}


        // 【任务10】系统空闲延时

				delay_ms(10);

    }
}





