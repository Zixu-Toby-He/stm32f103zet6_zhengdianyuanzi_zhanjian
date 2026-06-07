#ifndef __LED_H
#define __LED_H	 

#define RLED_GBIO           GPIOB
#define RLED_GBIO_PIN       GPIO_Pin_5
#define RLED_RCC_APB2Periph RCC_APB2Periph_GPIOB

#define GLED_GBIO           GPIOE
#define GLED_GBIO_PIN       GPIO_Pin_5
#define GLED_RCC_APB2Periph RCC_APB2Periph_GPIOB

void LED_Init(void); //≥ı ºªØ

		 				    
#endif
