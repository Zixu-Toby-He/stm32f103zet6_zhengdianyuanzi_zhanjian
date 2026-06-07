#include "button.h"
#include "led.h"
#include "beep.h"
#include "delay.h"

#include "tf.h"

int main()
{
	delay_init();
	LED_Init();
	BEEP_Init();
	BUTTON_Init();
	RLED = False;
	GLED = False;
	BEEP = True;
	while (True)
	{
		BUTTON_actset_t status = BUTTON_GetActSet();
		if (status.act_up == HL)
		{
			RLED = !RLED;
			GLED = !GLED;
			BEEP = !BEEP;
		}
		if (status.act_00 == LH)
		{
			RLED = !RLED;
		}
		if (status.act_01 == LH)
		{
			GLED = !GLED;
		}
		if (status.act_02 == LH)
		{
			BEEP = !BEEP;
		}
		delay_ms(30);
	}
	
}