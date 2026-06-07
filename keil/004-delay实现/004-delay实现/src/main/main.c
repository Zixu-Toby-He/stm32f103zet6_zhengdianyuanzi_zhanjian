#include "stm32f10x.h"

#include "core_cm3.h"

#include "delay.h"

#include "button.h"
#include "led.h"
#include "beep.h"

#include "tf.h"


int main(void)
{
	LED_Init();
	BEEP_Init();
	delay_init(DELAY_MODE_HLCK);
	while (True)
	{
		RLED = 0;
		delay(0.5, DELAY_UNIT_s);
		RLED = 1;
		delay(0.5, DELAY_UNIT_s);
	}
	

	return 0;
}