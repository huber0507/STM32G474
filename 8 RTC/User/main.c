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

// ==================== 全局变量区 ====================
// 【任务1】在这里定义3个全局变量
// 提示：
// 1. 系统运行时间 g_sys_time (uint32_t)
// 2. LED0状态 g_led0_state (uint8_t)
// 3. LED1状态 g_led1_state (uint8_t)
// 你的代码写在这里：
uint32_t g_sys_time =0;
uint8_t g_led0_state =0;
uint8_t g_led1_state=0;





// ==================== 主函数 ====================
int main(void)
{
    // ---------------- 局部变量区 ----------------
    // 【任务2】在这里定义5个局部变量
    // 提示：
    // 1. last_feed (uint32_t)
    // 2. last_led1 (uint32_t)
    // 3. last_print (uint32_t)
    // 4. last_lcd (uint32_t)
    // 5. key_val (uint8_t)
    // 你的代码写在这里：
			uint32_t last_feed =0;
			uint32_t last_led1 =0;
			uint32_t last_print =0;
			uint32_t last_lcd =0;
			uint8_t key_val=0;
			
	
	//新增RTC部分的函数变量
	uint8_t hour, min, sec;    // 时,分,秒
	uint8_t year, month, date;  // 年(0-99,代表2000-2099),月,日
	uint8_t week, ampm;         // 星期,上午/下午


    // ---------------- 第1步：硬件初始化 ----------------
    // 【任务3】按顺序初始化硬件
    // 提示：
    // 1. HAL_Init()
    // 2. sys_stm32_clock_init(85, 2, 2, 4, 8)
    // 3. delay_init(170)
    // 4. led_init()
    // 5. key_init()
    // 6. beep_init()
    // 7. usart_init(115200)
    // 8. lcd_init()
    // 你的代码写在这里：
			HAL_Init();
			sys_stm32_clock_init(85,2,2,4,8);
			delay_init(170);
			led_init();		
			key_init();
			beep_init();
			usart_init(115200);
			lcd_init();
			iwdg_init(IWDG_PRESCALER_64, 800);


	
    // ---------------- 第2步：开机动作 ----------------
    // 【任务4】写开机动作
    // 提示：
    // 1. LCD清屏为黑色 lcd_clear(BLACK)
    // 2. LED0点亮 LED0(0)
    // 3. BEEP响100ms然后停
    // 4. 调用 check_reset_source()
    // 5. 延时100ms
    // 你的代码写在这里：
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
        // 提示：key_val = key_scan(0);
        // 你的代码写在这里：
key_val=key_scan(0);


//自动喂狗
if(HAL_GetTick()-last_feed>=400)
{
		iwdg_feed();
		last_feed=HAL_GetTick();
		printf("Auto Feed Dog!\r\n");
}	


        // 【任务6】LED1心跳闪烁 (500ms一次)
        // 提示：
        // if(HAL_GetTick() - last_led1 >= 500)
        // {
        //     1. 翻转LED1
        //     2. 更新 g_led1_state
        //     3. 更新 last_led1
        // }
        // 你的代码写在这里：
if(HAL_GetTick()-last_led1>=1000)
{
	LED1_TOGGLE();
	g_led1_state=!g_led1_state;
	last_led1=HAL_GetTick();
}


        // 【任务7】系统时间累加 (1000ms一次)
        // 提示：
        // if(HAL_GetTick() - last_print >= 1000)
        // {
        //     1. g_sys_time++
        //     2. printf打印时间
        //     3. 更新 last_print
        // }
        // 你的代码写在这里：
	if(HAL_GetTick()-last_print>=500)
	{
			// ? 分别获取时间和日期
			rtc_get_time(&hour, &min, &sec, &ampm);
			rtc_get_date(&year, &month, &date, &week);
			last_print=HAL_GetTick();
		   printf(">>> RTC: 20%02d-%02d-%02d %02d:%02d:%02d\r\n", 
           year, month, date, hour, min, sec);
	}




        // 【任务8】LCD刷新显示 (200ms一次)
        // 提示：
        // if(HAL_GetTick() - last_lcd >= 200)
        // {
        //     1. 调用 lcd_update_display()
        //     2. 更新 last_lcd
        // }
        // 你的代码写在这里：
	
if(HAL_GetTick()-last_lcd>=200)
{
    lcd_update_display(year, month, date, hour, min, sec, g_led0_state, g_led1_state);
    last_lcd=HAL_GetTick();
}


        // 【任务9】按键逻辑
        // 提示：
        // if(key_val == KEY0_PRES)
        // {
        //     1. printf打印
        //     2. BEEP响50ms然后停
        // }
        // else if(key_val == KEY1_PRES)
        // {
        //     1. 翻转LED0
        //     2. 更新 g_led0_state
        //     3. printf打印
        //     4. BEEP响50ms然后停
        // }
        // 你的代码写在这里：
if(key_val==KEY0_PRES)
{
	iwdg_feed();
	last_feed = HAL_GetTick();
	printf("KEY0 PRESSED!\r\n");
		BEEP(1);
		delay_ms(50);
		BEEP(0);
	
}
else if(key_val==KEY1_PRES)
{
	LED0_TOGGLE();
	g_led0_state=!g_led0_state;
	printf("KEY1 PRESSED!\r\n");
			BEEP(1);
		delay_ms(50);
		BEEP(0);
}


        // 【任务10】系统空闲延时
        // 提示：delay_ms(10);
        // 你的代码写在这里：
	delay_ms(10);

    }
}





