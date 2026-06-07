#ifndef STM32F10X_HD
#define STM32F10X_HD
#endif

#include "stm32f10x_adc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"

#include "delay.h"
#include "tf.h"


#include "a2d.h"

float A2D_GetVoltage(uint8_t channel)
{
	// 配置规则通道
	ADC_RegularChannelConfig(
		ADC1,
		channel,
		1,                          // 在规则序列中间的转换位置
		ADC_SampleTime_239Cycles5   // 采样时间
	);
	// 激活软件转换函数
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
	// 等待转换结束
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET) {}

	return (3.3 * ADC_GetConversionValue(ADC1)) / (1<<12);
}

uint16_t A2D_GetValue(uint8_t channel)
{
	// 配置规则通道
	ADC_RegularChannelConfig(
		ADC1,
		channel,
		1,                          // 在规则序列中间的转换位置
		ADC_SampleTime_239Cycles5   // 采样时间
	);
	// 激活软件转换函数
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);
	// 等待转换结束
	while (ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC) == RESET) {}

	// 获取转换值
	return ADC_GetConversionValue(ADC1);
}
uint16_t A2D_GetAverage(uint8_t channel, uint8_t times)
{
	uint32_t temp_val = 0;
	uint8_t i = 0;
	for (; i < times; i++)
	{
		temp_val += A2D_GetValue(channel);
		delay_ms(5);
	}
	return temp_val / times;
	
}

// 使用ADC1 的通道1（PA1引脚）
void A2D_Init(void)
{
	ADC_InitTypeDef init_info_adc;
	GPIO_InitTypeDef init_info_gpio;

	// 激活时钟
	RCC_APB2PeriphClockCmd(
		RCC_APB2Periph_GPIOA | RCC_APB2Periph_ADC1,
		ENABLE
	);

	// 激活端口
	init_info_gpio.GPIO_Mode  = GPIO_Mode_AIN;    // 模拟输入
	init_info_gpio.GPIO_Pin   = GPIO_Pin_1;       // 端口 PA1
	init_info_gpio.GPIO_Speed = GPIO_Speed_Input;
	GPIO_Init(GPIOA, &init_info_gpio);

	// 设置 ADC1 时钟分频因子，随后重置 ADC1
	RCC_ADCCLKConfig(RCC_PCLK2_Div6); // 72 MHz / 14 MHz ~ 5.14，选择 6 使得其不超过 14 MHz
	ADC_DeInit(ADC1);

	// 初始化 ADC1
	init_info_adc.ADC_Mode               = ADC_Mode_Independent;      // ADC模式：独立模式
	init_info_adc.ADC_ScanConvMode       = DISABLE;                   // 是否开启ADC扫描模式：否
	init_info_adc.ADC_ContinuousConvMode = DISABLE;                   // 是否开启连续模式：否
	init_info_adc.ADC_ExternalTrigConv   = ADC_ExternalTrigConv_None; // 触发方式：软件触发
	init_info_adc.ADC_DataAlign          = ADC_DataAlign_Right;        // 数据对齐方式：右对齐（低位对低位）
	init_info_adc.ADC_NbrOfChannel       = 1;                         // 规则通道序列长度：1（1个通道）
	ADC_Init(ADC1, &init_info_adc);

	// 激活 ADC1
	ADC_Cmd(ADC1, ENABLE);

	// 校准
	ADC_ResetCalibration(ADC1); // 复位校准
	while (ADC_GetResetCalibrationStatus(ADC1)) {}
	ADC_StartCalibration(ADC1); // 开始AD校准
	while (ADC_GetCalibrationStatus(ADC1)){}
}
