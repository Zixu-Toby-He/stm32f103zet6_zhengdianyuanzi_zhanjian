#ifndef __BUTTON_H
#define __BUTTON_H

typedef enum
{
	LL = 0, // 低电平
	HH = 1, // 高电平
	HL = 2, // 下降沿
	LH = 3, // 上升沿
}
BUTTON_act_t;

typedef struct
{
	BUTTON_act_t act_up : 2;
	BUTTON_act_t act_00 : 2;
	BUTTON_act_t act_01 : 2;
	BUTTON_act_t act_02 : 2;
}
BUTTON_actset_t;
//typedef uint8_t BUTTON_actset_t;

#define isHigh(BS)    ((BS) & 1)
#define isLow(BS)   (!((BS) & 1))

#define isChange(BS)  ((BS) >> 1)
#define isRise(BS)    ((BS) == LH)
#define isDrop(BS)    ((BS) == HL)



void BUTTON_Init(void);
// 该函数需要在 delay_Init 后调用（基于性能考虑并未添加检查）
BUTTON_actset_t BUTTON_GetActSet(void);

#endif