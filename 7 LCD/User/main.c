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



// ==================== 函数声明区 ====================
// 告诉编译器，这两个函数在后面定义
void check_reset_source(void);
void lcd_update_display(void);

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
if(HAL_GetTick()-last_print>=1000)
{
	g_sys_time++;
	printf("Time: %d \r\n",g_sys_time);
	last_print=HAL_GetTick();
	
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
	lcd_update_display();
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

// ==================== 功能函数区 ====================

/**
 * @brief 检查复位源函数
 */
void check_reset_source(void)
{
    // 【任务11】检查复位源
    // 提示：
    // if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) == SET)
    // {
    //     1. printf打印看门狗复位
    //     2. 清除复位标志
    // }
    // else
    // {
    //     1. printf打印上电复位
    // }
    // 你的代码写在这里：

    // 1. 检查看门狗复位标志位
    if(__HAL_RCC_GET_FLAG(RCC_FLAG_IWDGRST) == SET)
    {
        // 2. 如果是看门狗复位，串口打印一句话
        // 提示：printf(">>> Watchdog Reset!\r\n");
        // 你的代码写在这里：
				printf(">>> Watchdog Reset!\r\n");

        // 3. 清除复位标志，避免下次开机误判
        // 提示：__HAL_RCC_CLEAR_RESET_FLAGS();
        // 你的代码写在这里：
				__HAL_RCC_CLEAR_RESET_FLAGS();

    }
    else
    {
        // 4. 如果不是看门狗复位，就是正常上电
        // 提示：printf(">>> Power On Reset!\r\n");
        // 你的代码写在这里：
			printf(">>> Power On Reset!\r\n");

    }
}

/**
 * @brief LCD刷新显示函数
 */
void lcd_update_display(void)
{
    // 【任务12】显示标题
    // 提示：lcd_show_string(10, 10, 220, 32, 32, "STM32 Monitor", RED);
    // 你的代码写在这里：
		lcd_show_string(10,10,220,32,32,"TEST Monitor",RED);


    // 【任务13】显示时间
    // 第1小步：显示前缀 "Time: "，黄色，24号字体，坐标(10, 60)
    // 提示：lcd_show_string(10, 60, 220, 24, 24, "Time: ", YELLOW);
    // 你的代码写在这里：
	lcd_show_string(10,60,220,24,24,"Time: ",RED);

    // 第2小步：显示数字 g_sys_time，黄色，24号字体，坐标(80, 60)，显示5位
    // 提示：lcd_show_num(80, 60, g_sys_time, 5, 24, YELLOW);
    // 你的代码写在这里：
		lcd_show_num(80,60,g_sys_time,5,24,RED);

    // 第3小步：显示单位 "s"，黄色，24号字体，坐标(140, 60)
    // 提示：lcd_show_string(140, 60, 220, 24, 24, "s", YELLOW);
    // 你的代码写在这里：

		lcd_show_string(140,60,220,24,24,"s",RED);

    // 【任务14】显示 LED0 状态
    // 第1小步：显示前缀 "LED0: "，白色，24号字体，坐标(10, 100)
    // 提示：lcd_show_string(10, 100, 220, 24, 24, "LED0: ", WHITE);
    // 你的代码写在这里：
		lcd_show_string(10,100,220,24,24,"LED0:",RED);

    // 第2小步：判断 g_led0_state 的值
    if(g_led0_state == 0)
    {
        // 如果是0，显示 "ON " (注意ON后面有空格！)，绿色，24号字体，坐标(80, 100)
        // 提示：lcd_show_string(80, 100, 220, 24, 24, "ON ", GREEN);
        // 你的代码写在这里：
			lcd_show_string(80,100,220,24,24,"ON ",MAGENTA);

    }
    else
    {
        // 如果是1，显示 "OFF"，红色，24号字体，坐标(80, 100)
        // 提示：lcd_show_string(80, 100, 220, 24, 24, "OFF", RED);
        // 你的代码写在这里：
			lcd_show_string(80,100,220,24,24,"OFF",RED);

    }



    // 【任务15】显示 LED1 状态（完全照着 LED0 抄！）
    // 只需要改这几个地方：
    // 1. 所有的 0 改成 1 (g_led1_state)
    // 2. 坐标 y 从 100 改成 140
    // 第1小步：显示前缀 "LED1: "
    // 你的代码写在这里：

		lcd_show_string(10,140,220,24,24,"LED1:",RED);

    // 第2小步：判断
    if(g_led1_state == 0)
    {
        // 显示 "ON "
        // 你的代码写在这里：
		lcd_show_string(80,140,220,24,24,"ON ",MAGENTA);
		
    }
    else
    {
        // 显示 "OFF"
        // 你的代码写在这里：
		lcd_show_string(80,140,220,24,24,"OFF",RED);

    }

}

