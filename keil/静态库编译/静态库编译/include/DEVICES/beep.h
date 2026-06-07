#ifndef __BEEP_H
#define __BEEP_H	 
#include "sys.h"

#define BEEP_ON  1
#define BEEP_OFF 0

#define BEEP PBout(8)	// BEEP,蜂鸣器接口		   

void BEEP_Init(void);	//蜂鸣器初始化函数	 				    
#endif

















