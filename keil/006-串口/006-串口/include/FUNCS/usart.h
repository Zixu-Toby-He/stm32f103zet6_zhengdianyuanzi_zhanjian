#ifndef __USART_H
#define __USART_H

#include "stdio.h"
#include "sys.h"

#include "tf.h"

void USART1_IRQHandler(void);
void uart_init(uint32_t bound, void (*msghandler)(uint8_t));

#endif


