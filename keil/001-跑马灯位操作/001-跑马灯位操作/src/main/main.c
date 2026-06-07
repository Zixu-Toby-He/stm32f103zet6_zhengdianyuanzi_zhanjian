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
		PBout(5) = 1;
		PEout(5) = 1;
		delay_ms(500);
		PBout(5) = 0;
		PEout(5) = 0;
		delay_ms(500);
	}
	
	return 0;
}

