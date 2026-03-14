#ifndef __DS18B20_H__
#define __DS18B20_H__

#include "main.h"


#define DQ(n)   if(n){HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_SET);}\
												else{HAL_GPIO_WritePin(GPIOB,GPIO_PIN_9,GPIO_PIN_RESET);}

void yanshi_dq(uint32_t i);
uint8_t read() ;
void write(uint16_t dat) ;
void int_ic() ;
uint8_t caozuo() ;

#endif