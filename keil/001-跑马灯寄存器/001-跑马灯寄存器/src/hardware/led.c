#include "stm32f10x.h"

#include "led.h"

void LED_Init(void)
{
	// 时钟激活 GBIOB
	RCC->APB2ENR |= (1 << 3);
	// 时钟激活 GBIOE
	RCC->APB2ENR |= (1 << 6);

	// 设置 RLED 控制参数（PB5）
	// 设置第 GPIOB_Pin_5 的输入输出状清空
	GPIOB->CRL &= 0xFF0FFFFF;
	// 设置第 GPIOB_Pin_5 模式为 50 MHz 输出（0b11），CNF 为模拟输入模式（0b00）
	GPIOB->CRL |= 0x00300000;
	// 端口输出数据寄存器对应位置设置为高电平
	GPIOB->ODR |= 1<<5;
	
	// 设置 RLED 控制参数（PB5）
	// 设置第 GPIOE_Pin_5 的输入输出状清空
	GPIOE->CRL &= 0xFF0FFFFF;
	// 设置第 GPIOE_Pin_5 模式为 50 MHz 输出（0b11），CNF 为模拟输入模式（0b00）
	GPIOE->CRL |= 0x00300000;
	// 端口输出数据寄存器对应位置设置为高电平
	GPIOE->ODR |= 1<<5;
}
