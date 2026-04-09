#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "./BSP/LED/led.h"

int main(void)
{
	HAL_Init();
	sys_stm32_clock_init(85,2,2,4,8);
	delay_init(170);
	usart_init(115200);
	led_init();
 printf("we are the world! we build the world!\r\n");
	while(1)
	{
			LED0(1);
			LED1(0);
			delay_ms(1000);
		  printf("munber one you need to workd hard!\r\n");
			LED0(0);
			LED1(1);	
			delay_ms(1000);
	}
	
	
}


