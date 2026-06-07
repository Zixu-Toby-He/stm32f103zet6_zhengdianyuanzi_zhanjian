#include "stm32f10x.h"

#include "delay.h"
#include "led.h"

#ifndef True
#define True (char)1
#endif

#ifndef False
#define False (char)0
#endif

typedef union 
{
	struct odr_bits_t
	{
		uint8_t pin_00 : 1;
		uint8_t pin_01 : 1;
		uint8_t pin_02 : 1;
		uint8_t pin_03 : 1;
		uint8_t pin_04 : 1;
		uint8_t pin_05 : 1;
		uint8_t pin_06 : 1;
		uint8_t pin_07 : 1;
		uint8_t pin_08 : 1;
		uint8_t pin_09 : 1;
		uint8_t pin_10 : 1;
		uint8_t pin_11 : 1;
		uint8_t pin_12 : 1;
		uint8_t pin_13 : 1;
		uint8_t pin_14 : 1;
		uint8_t pin_15 : 1;
		uint8_t pin_16 : 1;
		uint8_t pin_17 : 1;
		uint8_t pin_18 : 1;
		uint8_t pin_19 : 1;
		uint8_t pin_20 : 1;
		uint8_t pin_21 : 1;
		uint8_t pin_22 : 1;
		uint8_t pin_23 : 1;
		uint8_t pin_24 : 1;
		uint8_t pin_25 : 1;
		uint8_t pin_26 : 1;
		uint8_t pin_27 : 1;
		uint8_t pin_28 : 1;
		uint8_t pin_29 : 1;
		uint8_t pin_30 : 1;
		uint8_t pin_31 : 1;
	}
	odr_bits;
	uint32_t ord_val;
}
odr_t;


int main(void)
{
	odr_t light_on, light_off;

	LED_Init();
	delay_init(10);
	light_on.ord_val  = 0;
	light_off.ord_val = 0;
	light_off.ord_val --;
	light_on.odr_bits.pin_05  = 1;
	light_off.odr_bits.pin_05 = 0;
	while (True)
	{
		GPIOB->ODR |= light_on.ord_val;
		GPIOE->ODR &= light_off.ord_val;
		delay_ms(500);
		GPIOB->ODR &= light_off.ord_val;
		GPIOE->ODR |= light_on.ord_val;
		delay_ms(500);
	}
	
	return 0;
}

