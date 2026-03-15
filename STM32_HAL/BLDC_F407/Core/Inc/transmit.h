#ifndef __TRANSMIT_H
#define __TRANSMIT_H

#include "main.h"

#define TRANSMIT_CW_RUN HAL_GPIO_WritePin(TRANSMIT_CW_GPIO_Port, TRANSMIT_CW_Pin, GPIO_PIN_SET);
#define TRANSMIT_CW_STOP HAL_GPIO_WritePin(TRANSMIT_CW_GPIO_Port, TRANSMIT_CW_Pin, GPIO_PIN_RESET);
#define TRANSMIT_CCW_RUN HAL_GPIO_WritePin(TRANSMIT_CCW_GPIO_Port, TRANSMIT_CCW_Pin, GPIO_PIN_SET);
#define TRANSMIT_CCW_STOP HAL_GPIO_WritePin(TRANSMIT_CCW_GPIO_Port, TRANSMIT_CCW_Pin, GPIO_PIN_RESET);


void Transmit_ClockWise();
void Transmit_Counter_ClockWise();
void Transmit_Stop();
#endif
