#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"

#include "led.h"

void LED_Init(void)
{
	// 变量声明
	GPIO_InitTypeDef gpio_init_info;
	
	// GPIOB 时钟信号激活，用于与 LED0 （PB5）通信
	// RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	// GPIOB 时钟信号激活，用于与 LED1 （PE5）通信
	// RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE, ENABLE);

	// 以上两步合成一步，利用或连接
	RCC_APB2PeriphClockCmd(
		RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOE,
		ENABLE
	);

	// GPIO 初始化配置
	gpio_init_info.GPIO_Pin   = GPIO_Pin_5;
	gpio_init_info.GPIO_Speed = GPIO_Speed_50MHz;
	gpio_init_info.GPIO_Mode  = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOB, &gpio_init_info);

	//gpio_init_info.GPIO_Pin   = GPIO_Pin_5;
	//gpio_init_info.GPIO_Speed = GPIO_Speed_50MHz;
	//gpio_init_info.GPIO_Mode  = GPIO_Mode_Out_PP;
	GPIO_Init(GPIOE, &gpio_init_info);

	// 设置初始为高电平
	GPIO_SetBits(GPIOB, GPIO_Pin_5);
	GPIO_SetBits(GPIOE, GPIO_Pin_5);
}
