#include "stm32f10x.h"

#include "delay.h"
#include "led.h"

#ifndef True
#define True (char)1
#endif

#ifndef False
#define False (char)0
#endif

int main(void)
{
	LED_Init();
	delay_init(10);
	while (True)
	{
		GPIOB->ODR |= 1 << 5;
		GPIOE->ODR |= 1 << 5;
		delay_ms(500);
		GPIOB->ODR = ~(1 << 5);
		GPIOE->ODR = ~(1 << 5);
		delay_ms(500);
	}
	
	return 0;
}

