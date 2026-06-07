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

void uart_send(uint8_t msg)
{
	while ((USART1->SR & 0x40) == 0) {}; // 等待上一个字符发送完成
	USART1->DR = (u8) msg;
}

void uart_init(uint32_t baudrate, void (*__msghandler__)(uint8_t))
{
	USART_InitTypeDef init_info_usart;
	NVIC_InitTypeDef  init_info_nvic;

	RCC->APB2ENR |= (RCC_APB2Periph_USART1 | RCC_APB2Periph_GPIOA);
	
	// PA9 推挽复用输出，PA10 流式输入（手册）
	#define st9  getCRstat(GPIO_Mode_AF_PP,       GPIO_Speed_50MHz)
	#define st10 getCRstat(GPIO_Mode_IN_FLOATING, GPIO_Speed_Input)
	GPIOA->CRH &= 0XFFFFF00F;
	GPIOA->CRH |= ((st9 << (4*(9-8))) | (st10 << (4*(10-8))));
	#undef st9
	#undef st10
	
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