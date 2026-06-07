#include "sys.h" 	
#include "delay.h"
#include "led.h"
#include "usart.h"

#include "main.h"
//ALIENTEK战舰STM32开发板 实验1
//跑马灯 实验  
//技术支持：www.openedv.com
//广州市星翼电子科技有限公司
int main(void)
{				 
	u8 t=0; 
	Stm32_Clock_Init(9);	//系统时钟设置
	delay_init(72);	  		//延时初始化
	uart_init(72,115200); 	//串口初始化为115200
	LED_Init();
	LED0 = 0;
	LED1 = 1;
  while(1)
	{
		LED0 = !(LED0);
		LED1 = !(LED1);
		printf("t:%d\r\n",t);
		delay_ms(500);
		
		t++;
	}
}

