
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/BEEP/beep.h"
#include <stm32g4xx.h>

int main(void)
{
    HAL_Init();                                 /* 初始化HAL库 */

    sys_stm32_clock_init(85, 2, 2, 4, 8);       /* 设置时钟,170Mhz */
    delay_init(170);                            /* 延时初始化 */
    led_init();                                 /* 初始化LED */
		//beep_init();																 /* 初始化BEEP */
    
    while (1)
    {
        LED0(0);                                /* LED0 亮 */
				LED1(1);
			//	BEEP(0);
        delay_ms(500);
        LED0(1);                                /* LED0 灭 */
				LED1(0);
			//	BEEP(1);
        delay_ms(500);
    }
}




