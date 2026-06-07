#ifndef __DELAY_H__
#define __DELAY_H__

#include <stdint.h>
#include "tf.h"

typedef enum
{
	DELAY_MODE_HLCK       = 0,
	DELAY_MODE_HLCK_DIV_8 = 1
}
delay_mode_t;
typedef enum
{
	DELAY_UNIT_us = 1,
	DELAY_UNIT_ms,
	DELAY_UNIT_s
}
delay_unit_t;

// 使用查询实现
void delay_init(delay_mode_t);


void delay(float num, delay_unit_t unit);

// 请勿设置时间超过 1 h
void delay_s( float ns);
// 请勿设计时间超过 1 h
void delay_ms(float nms);

void delay_us(float nus);

#endif





























