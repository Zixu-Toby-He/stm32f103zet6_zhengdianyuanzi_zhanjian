#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"

#include "delay.h"
#include "led.h"

#ifndef True
#define True (char)1
#endif

#ifndef False
#define False (char)0
#endif
int main()
{
	LED_Init();
	delay_init();
	while (True)
	{
		GPIO_SetBits(GPIOB, GPIO_Pin_5);
		GPIO_SetBits(GPIOE, GPIO_Pin_5);

		delay_ms(100);
		
		GPIO_ResetBits(GPIOB, GPIO_Pin_5);
		GPIO_ResetBits(GPIOE, GPIO_Pin_5);

		delay_ms(100);
	}
	
	
	return 0;
}
