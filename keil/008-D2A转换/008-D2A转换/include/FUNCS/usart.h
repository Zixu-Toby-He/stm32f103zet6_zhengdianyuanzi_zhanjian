#ifndef __USART_H
#define __USART_H

#include "stdio.h"
#include "sys.h"

#include "tf.h"

// 信号发送
void uart_send(uint8_t msg);

// baudrate：波特率
// msghandler：信号处理函数
void uart_init(uint32_t baudrate, void (*msghandler)(uint8_t));

#endif


