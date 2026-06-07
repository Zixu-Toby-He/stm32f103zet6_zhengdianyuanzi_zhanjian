#ifndef __LED_H
#define __LED_H	 
#include "sys.h"

#define LED_ON  0
#define LED_OFF 1

#define RLED PBout(5)// PB5：红色LED
#define GLED PEout(5)// PE5：绿色LED

void LED_Init(void);//初始化

		 				    
#endif
