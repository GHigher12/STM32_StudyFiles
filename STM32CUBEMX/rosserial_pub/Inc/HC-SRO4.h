#ifndef __HCSR04_H
#define __HCSR04_H	

#include "stm32f1xx_hal.h"



void  Hcsr04Init(void);
void  hcsr04NVIC (void) ;
float  Hcsr04GetLength(void) ;
void Delay_Ms(uint16_t time) ;
void Delay_Us(uint16_t time) ;
#endif

