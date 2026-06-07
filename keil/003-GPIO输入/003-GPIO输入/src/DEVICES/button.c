#include "stm32f10x.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "button.h"
#include "tf.h"
#include "delay.h"

#include "sys.h"

#define BUTTON_UP_VALUE PAin(0)
#define BUTTON_00_VALUE PEin(4)
#define BUTTON_01_VALUE PEin(3)
#define BUTTON_02_VALUE PEin(2)

#define InitVal_UP 1
#define InitVal_00 0
#define InitVal_01 0
#define InitVal_02 0

void BUTTON_Init(void)
{
	RCC->APB2ENR |= RCC_APB2Periph_GPIOA;
	RCC->APB2ENR |= RCC_APB2Periph_GPIOE;

	// PA0
	GPIOA->CRL &= 0xFFFFFFF0;
	GPIOA->CRL |= (getCRstat(GPIO_Mode_IPU, GPIO_Speed_Input) << 0); // 下拉输入

	// PE2、PE3、PE4
	GPIOE->CRL &= 0xFFF000FF;
	GPIOE->CRL |= (getCRstat(GPIO_Mode_IPD, GPIO_Speed_Input)*0x00011100);
	GPIOE->ODR |= 7<<2;                                      // 0b00011100 * 上拉输入
}

typedef struct
{
	uint8_t status_UP : 1;
	uint8_t status_00 : 1;
	uint8_t status_01 : 1;
	uint8_t status_02 : 1;
}
BUTTON_Status;

typedef union
{
	uint8_t       value;
	BUTTON_Status status;
}
BUTTON_Status_C;

BUTTON_Status Button_GetStatus(void)
{
	#define count 8
	uint8_t count_up = 0;
	uint8_t count_00 = 0;
	uint8_t count_01 = 0;
	uint8_t count_02 = 0;
	uint8_t i = 0;
	BUTTON_Status returnVal;

	for (i = 0; i < count; i++)
	{
		count_up += (BUTTON_UP_VALUE != InitVal_UP);
		count_00 += (BUTTON_00_VALUE != InitVal_00);
		count_01 += (BUTTON_01_VALUE != InitVal_01);
		count_02 += (BUTTON_02_VALUE != InitVal_02);
		delay_us(1250);
	}
	returnVal.status_UP = (count_up > count / 2);
	returnVal.status_00 = (count_00 > count / 2);
	returnVal.status_01 = (count_01 > count / 2);
	returnVal.status_02 = (count_02 > count / 2);
	#undef count

	return returnVal;
}

BUTTON_actset_t BUTTON_GetActSet(void)
{
	static BUTTON_Status status_prv = {0, 0, 0, 0};
	BUTTON_Status        status_now = {0, 0, 0, 0};
	
	BUTTON_actset_t returnVal;

	status_now = Button_GetStatus();

	// 前后记录一致
	returnVal.act_up = (((status_now.status_UP ^ status_prv.status_UP) << 1) | (status_now.status_UP));
	returnVal.act_00 = (((status_now.status_00 ^ status_prv.status_00) << 1) | (status_now.status_00));
	returnVal.act_01 = (((status_now.status_01 ^ status_prv.status_01) << 1) | (status_now.status_01));
	returnVal.act_02 = (((status_now.status_02 ^ status_prv.status_02) << 1) | (status_now.status_02));
	status_prv = status_now;
	return returnVal;
}
