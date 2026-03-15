

#ifndef _YCHUIBOTUSART_H
#define _YCHUIBOTUSART_H


#include "main.h"

extern unsigned char sendCtrlFlag;
extern unsigned char receCtrlFlag;

#define START   0X11

//从linux接收并解析数据到参数地址中
int usartReceiveOneData(uint8_t *USART_Receiver, int *p_leftSpeedSet,int *p_rightSpeedSet,unsigned char *p_crtlFlag);
//封装数据，调用USART1_Send_String将数据发送给linux
void usartSendData(UART_HandleTypeDef *huart,short leftVel, short rightVel,short angle,unsigned char ctrlFlag);
//计算八位循环冗余校验，得到校验值，一定程度上验证数据的正确性
unsigned char getCrc8(unsigned char *ptr, unsigned short len);

#endif
