

#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"
#include "./BSP/KEY/key.h"


int main(void)
{
    uint8_t key;
    
    HAL_Init();                                 /* 初始化HAL库 */
    sys_stm32_clock_init(85, 2, 2, 4, 8);       /* 设置时钟,170Mhz */
    delay_init(170);                            /* 延时初始化 */
    led_init();                                 /* 初始化LED */
    key_init();                                 /* 初始化按键 */
    
    while (1)
    {
      key =key_scan(0);	//获取键值
			if(key)
			{
				switch(key)
				{
					case KEY0_PRES:
						LED0_TOGGLE();
					break;
					
					case KEY1_PRES:
						LED1_TOGGLE();
					break;
					
					case KEY2_PRES:
						LED0_TOGGLE();
						LED1_TOGGLE();
					break;
					
					default:break;
				
			  }

    }
		else 
		{
				delay_ms(10);
		}
   }
}




