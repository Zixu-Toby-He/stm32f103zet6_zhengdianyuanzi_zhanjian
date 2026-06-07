#include "tf.h"
#include "delay.h"
#include "led.h"
#include "beep.h"

int main()
{
	delay_init();
	LED_Init();
	BEEP_Init();

	while (True)
	{
		BEEP = 1;
		RLED = 1;
		delay_ms(500);
		BEEP = 0;
		RLED = 0;
		delay_ms(500);
	}
	

	return 0;
}