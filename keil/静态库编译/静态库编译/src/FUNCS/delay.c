#include "misc.h"
#include "sys.h"
#include "core_cm3.h"

#include "delay.h"

static uint32_t periods_per_us;
static uint32_t periods_per_ms;
static uint32_t periods_per_125ms;
static uint32_t periods_per_200ms;

void delay_ms_i(uint16_t nms);
void delay_125ms_i();
void delay_us_i(uint32_t nms);


void delay_init(delay_mode_t mode)
{
	SysTick_CLKSourceConfig(mode);
	switch (mode)
	{
		case DELAY_MODE_HLCK:
			periods_per_us    = SystemCoreClock / 8000000;
			periods_per_ms    = SystemCoreClock / 8000;
			periods_per_200ms = SystemCoreClock / 40;
			periods_per_125ms = SystemCoreClock / 64;
			break;
		case DELAY_MODE_HLCK_DIV_8:
			periods_per_us    = SystemCoreClock / 8000000;
			periods_per_ms    = SystemCoreClock / 8000;
			periods_per_200ms = SystemCoreClock / 40;
			periods_per_125ms = SystemCoreClock / 64;
			break;
		default:
			break;
	}
	
}

void delay(float num, delay_unit_t unit)
{
	switch (unit)
	{
		case DELAY_UNIT_us:
			delay_us(num);
			break;
		case DELAY_UNIT_ms:
			delay_ms(num);
			break;
		case DELAY_UNIT_s:
			delay_s(num);
			break;
		default:
			// 可能
			break;
	}
}

void delay_s(float ns)
{
	uint32_t temp;
	
	while (ns > 0.125)
	{
		SysTick->LOAD = periods_per_125ms;
		SysTick->VAL = 0;
		SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
		do
		{
			temp = SysTick->CTRL;
		}
		while(
			(temp & 0x01) &&         // 激活
			(!(temp & 1 << 16))      // 计时到 0
		);
		SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
		SysTick->VAL   = 0;     
		ns -= 0.125;
	}
	// 当前转换定义位 nms （节省变量空间），此时不会造成溢出，故对
	#define nms ns
	nms *= 1000;

	SysTick->LOAD = (uint32_t)(nms * periods_per_ms);
	SysTick->VAL = 0;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	}
	while(
		(temp & 0x01) &&         // 激活
		(!(temp & 1 << 16))      // 计时到 0
	);
	SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
	SysTick->VAL   = 0;
	#undef nms
}

void delay_ms(float nms)
{
	uint32_t temp;
	
	SysTick->LOAD = periods_per_200ms;
	while (nms > 200)
	{
		SysTick->VAL = 0;
		SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
		do
		{
			temp = SysTick->CTRL;
		}
		while(
			(temp & 0x01) &&         // 激活
			(!(temp & 1 << 16))      // 计时到 0
		);
		SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
		SysTick->VAL   = 0;     
		nms -= 200;
	}

	SysTick->LOAD = (uint32_t)(nms * periods_per_ms);
	SysTick->VAL = 0;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	}
	while(
		(temp & 0x01) &&         // 激活
		(!(temp & 1 << 16))      // 计时到 0
	);
	SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
	SysTick->VAL   = 0;
}

void delay_us(float nms)
{
	uint32_t temp;
	
	SysTick->LOAD = periods_per_200ms;
	while (nms > 200000)
	{
		SysTick->VAL = 0;
		SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
		do
		{
			temp = SysTick->CTRL;
		}
		while(
			(temp & 0x01) &&         // 激活
			(!(temp & 1 << 16))      // 计时到 0
		);
		SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
		SysTick->VAL   = 0;     
		nms -= 200000;
	}

	SysTick->LOAD = (uint32_t)(nms * periods_per_ms);
	SysTick->VAL = 0;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	}
	while(
		(temp & 0x01) &&         // 激活
		(!(temp & 1 << 16))      // 计时到 0
	);
	SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
	SysTick->VAL   = 0;
}

void delay_ms_i(uint16_t nms)
{
	uint32_t temp;
	SysTick->LOAD = nms * periods_per_ms;
	SysTick->VAL = 0;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	}
	while(
		(temp & 0x01) &&         // 激活
		(!(temp & 1 << 16))      // 计时到 0
	);
	SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
	SysTick->VAL   = 0;                             //清空计数器
}

void delay_125ms_i()
{
	uint32_t temp;
	SysTick->LOAD = periods_per_125ms;
	SysTick->VAL = 0;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	}
	while(
		(temp & 0x01) &&         // 激活
		(!(temp & 1 << 16))      // 计时到 0
	);
	SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
	SysTick->VAL   = 0;                             //清空计数器
}

void delay_us_i(uint32_t nus)
{
	uint32_t temp;
	SysTick->LOAD = nus * periods_per_us;
	SysTick->VAL = 0;
	SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
	do
	{
		temp = SysTick->CTRL;
	}
	while(
		(temp & 0x01) &&         // 激活
		(!(temp & 1 << 16))      // 计时到 0
	);
	SysTick->CTRL &= (~SysTick_CTRL_ENABLE_Msk);	//关闭计数器
	SysTick->VAL   = 0;   
}