#include "stm32f10x_dac.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"

#include "tf.h"

#include "d2a.h"

void D2A_Init(void)
{
	DAC_InitTypeDef  init_info_dac;
	GPIO_InitTypeDef init_info_gpio;

	// DAC 管脚 PA4（通道1） 或 PA5（通道2）
	RCC_APB2PeriphClockCmd( 
		RCC_APB2Periph_GPIOA,
		ENABLE
	);
	// 激活 DAC 时钟（APB1）
	RCC_APB1PeriphClockCmd(
		RCC_APB1Periph_DAC,
		ENABLE
	);
	
	init_info_gpio.GPIO_Pin   = GPIO_Pin_4;
	init_info_gpio.GPIO_Mode  = GPIO_Mode_AIN; // 模拟输入
	init_info_gpio.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(   GPIOA, &init_info_gpio);
	GPIO_SetBits(GPIOA, GPIO_Pin_4);

	// 初始化并激活 DAC1
	init_info_dac.DAC_Trigger                      = DAC_Trigger_None;         // 触发方式：无外部触发
	init_info_dac.DAC_WaveGeneration               = DAC_WaveGeneration_None;  // 是否生成三角波或噪声：否
	init_info_dac.DAC_LFSRUnmask_TriangleAmplitude = DAC_LFSRUnmask_Bit0;      // 屏蔽、幅值设置
	init_info_dac.DAC_OutputBuffer                 = DAC_OutputBuffer_Disable; // 输出缓存：关闭 BOFF1 = 1
	DAC_Init(DAC_Channel_1, &init_info_dac);
	DAC_Cmd( DAC_Channel_1, ENABLE);

	DAC_SetChannel1Data(DAC_Align_12b_R, 0); // 定义12位右对齐格式，并设置初值位低电平
}

void D2A_setVoltage(float volt)
{
	DAC_SetChannel1Data(DAC_Align_12b_R, (uint16_t)((volt * 4096) / 3.3));
}
void D2A_setMilliVoltage(float millivolt)
{
	DAC_SetChannel1Data(DAC_Align_12b_R, (uint16_t)((millivolt * 4096) / 3300));
}
