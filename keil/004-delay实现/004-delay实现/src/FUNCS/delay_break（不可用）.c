#include "stm32f10x.h"

#include "core_cm3.h"

#include "button.h"
#include "led.h"
#include "beep.h"

#include "tf.h"

// 使用中断的方式实现延时
static __IO uint32_t TimingDelay_break;
// 延迟 nTime 次中断
void Delay_break(__IO uint32_t nTime)
{
	TimingDelay_break = nTime;
	while (TimingDelay_break != 0){}
}
void SysTick_Handler_break(void)
{
	if(TimingDelay_break != 0)
	{
		TimingDelay_break--;
	}
}
void (*SysTick_Handler)(void); 
void delay_breaks_demo()
{
	SysTick_Handler = SysTick_Handler_break;
	if (SysTick_Config(SystemCoreClock / 1000)) // 中断间隔 1 ms
	{
		BEEP = 1;
		RLED = 1;
		while (True){}
	}
	else
	{
		while (True)
		{
			RLED = 1;
			GLED = 1;
			Delay_break(500);
			RLED = 0;
			GLED = 0;
			Delay_break(500);
		}
	}
}