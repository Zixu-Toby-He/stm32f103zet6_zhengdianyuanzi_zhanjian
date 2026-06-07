#include "beep.h"

void BEEP_Init(void)
{
	RCC->APB2ENR|=1<<3;     //使能PORTB时钟

	GPIOB->CRH&=0XFFFFFFF0;
	GPIOB->CRH|=0X00000003; //PB.8 推挽输出

	BEEP = BEEP_OFF;        //关闭蜂鸣器输出
}






