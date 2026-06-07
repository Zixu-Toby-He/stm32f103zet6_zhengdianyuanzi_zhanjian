#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "misc.h"
#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_usart.h"
#include "stm32f10x_adc.h"

#include "delay.h"

#include "usart.h"
#include "a2d.h"
#include "d2a.h"
#include "led.h"

#include "tf.h"

char msg[256] = {
	// 接收
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	// 发送
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0',
	'\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0','\0'
};
uint8_t idx = 0;
void msghandler(uint8_t _msg_)
{

	msg[idx] = _msg_;
	uart_send('\r');
	uart_send('\n');
	msg[++idx] = '\0';
}





int main(void)
{
	float voltage;

	char* ptr;

	LED_Init();
	delay_init(DELAY_MODE_HLCK_DIV_8);
	uart_init(115200, msghandler);
	A2D_Init();
	D2A_Init();
	D2A_setVoltage(2.3);
	while (True)
	{
		if (msg[idx - 1] == '\n')
		{
			voltage = atof(msg);

			if (voltage < 3.3)
			{
				D2A_setVoltage(voltage);
				uart_send('S');
				uart_send('e');
				uart_send('t');
				uart_send(' ');
			}
			else
			{
				uart_send('I');
				uart_send('n');
				uart_send('v');
				uart_send('a');
				uart_send('l');
				uart_send('i');
				uart_send('d');
				uart_send(' ');
			}
				uart_send('v');
				uart_send('o');
				uart_send('l');
				uart_send('t');
				uart_send('a');
				uart_send('g');
				uart_send('e');
				uart_send(':');
				uart_send(' ');
				for (idx = 0; isprint(msg[idx]); idx++)
				{
					uart_send(msg[idx]);
				}
				uart_send(' ');
				uart_send('V');
				uart_send('\r');
				uart_send('\n');
			idx = 0;
		}
		// 12位
		voltage = A2D_GetVoltage(ADC_Channel_1);
		GLED = 0;
		ptr = msg + 192;
		sprintf(ptr, "voltage: %7.3f V\r\n", voltage);
		for (; (*ptr) != '\0'; ptr++)
		{
			uart_send(*ptr);
		}
		
		delay_s(0.2);
		GLED = 1;
		delay_s(0.3);
	}
	
	return 0;
}
