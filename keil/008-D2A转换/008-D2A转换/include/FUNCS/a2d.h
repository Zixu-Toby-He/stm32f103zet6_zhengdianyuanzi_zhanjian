#ifndef __A2D_H__
#define __A2D_H__

float A2D_GetVoltage(uint8_t channel);
uint16_t A2D_GetValue(uint8_t channel);
uint16_t A2D_GetAverage(uint8_t channel, uint8_t times);

void A2D_Init(void);

#endif
