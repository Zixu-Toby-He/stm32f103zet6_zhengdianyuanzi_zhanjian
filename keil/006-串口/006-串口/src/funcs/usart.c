#ifndef STM32F10X_HD
#define STM32F10X_HD
#endif

#include "misc.h"
#include "stm32f10x.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_usart.h"

#include "tf.h"

#include "usart.h"

void msghandler_default(uint8_t msg);

void (*_msghandler_)(uint8_t) = msghandler_default;

void USART1_IRQHandler(void)
{
	uint8_t res;
	// 判断中断
	if (USART_GetITStatus(USART1, USART_IT_RXNE))
	{
		// True: 成功判断中断（对应成功接收到信号）
		res = USART_ReceiveData(USART1);
		msghandler(res);
	}
}

void uart_init(uint32_t baudrate, void (*__msghandler__)(uint8_t))
{
	GPIO_InitTypeDef  init_info_gpioa;
	USART_InitTypeDef init_info_usart;
	NVIC_InitTypeDef  init_info_nvic;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,  ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	
	// PA9 推挽复用输出（手册）
	init_info_gpioa.GPIO_Mode  = GPIO_Mode_AF_PP;
	init_info_gpioa.GPIO_Pin   = GPIO_Pin_9;
	init_info_gpioa.GPIO_Speed = GPIO_Speed_10MHz;
	GPIO_Init(GPIOA, &init_info_gpioa);
	
	// PA10 流式输入（手册）
	init_info_gpioa.GPIO_Mode  = GPIO_Mode_IN_FLOATING;
	init_info_gpioa.GPIO_Pin   = GPIO_Pin_10;
	init_info_gpioa.GPIO_Speed = GPIO_Speed_10MHz;
	GPIO_Init(GPIOA, &init_info_gpioa);

	init_info_usart.USART_BaudRate            = baudrate;
	init_info_usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 不使用硬件流
	init_info_usart.USART_Mode                = USART_Mode_Rx | USART_Mode_Tx;  // 发送接收
	init_info_usart.USART_Parity              = USART_Parity_No;                // 不进行奇偶校验
	init_info_usart.USART_StopBits            = USART_StopBits_1;               // 1个停止位
	init_info_usart.USART_WordLength          = USART_WordLength_8b;            // 字长（没有奇偶校验，字长为8）
	USART_Init(USART1, &init_info_usart);

	USART_Cmd(USART1, ENABLE);

	// 设置接收到数据中断
	_msghandler_ = __msghandler__;
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	init_info_nvic.NVIC_IRQChannel                   = USART1_IRQn; // 通道
	init_info_nvic.NVIC_IRQChannelCmd                = ENABLE;      // 开启通道
	init_info_nvic.NVIC_IRQChannelPreemptionPriority = 1;           // 抢占优先级
	init_info_nvic.NVIC_IRQChannelSubPriority        = 1;           // 子优先级
	NVIC_Init(&init_info_nvic);

}

void msghandler_default(uint8_t msg){}