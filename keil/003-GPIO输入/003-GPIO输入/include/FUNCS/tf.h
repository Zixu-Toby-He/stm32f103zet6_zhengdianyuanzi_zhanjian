#pragma once
#ifndef __TF_H__
#define __TF_H__

#ifndef bool
typedef uint8_t bool;
#endif

#ifndef True
#define True (char)1
#endif

#ifndef False
#define False (char)0
#endif

#define getCRstat(GPIO_Mode,GPIO_Speed) ((GPIO_Mode & 0x0F) | (((GPIO_Mode >> 4) & 0x01) * GPIO_Speed))
#define GPIO_Speed_Input 0

#endif
