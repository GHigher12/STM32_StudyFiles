/********************************************************************************
* @author: GHigher
* @Software: CLion
* @date: 2024/1/6 16:50
* @version: 1.0
* @description: motor
********************************************************************************/
#ifndef BLDC_MOTOR_H
#define BLDC_MOTOR_H
#include "main.h"
#include "tim.h"
#include "stdlib.h"

#define LEFT_MOTOR_RUN HAL_GPIO_WritePin(LEFT_MOTOR_BRK_GPIO_Port, LEFT_MOTOR_BRK_Pin, GPIO_PIN_RESET); // LOW电平 左电机运行
#define LEFT_MOTOR_STOP HAL_GPIO_WritePin(LEFT_MOTOR_BRK_GPIO_Port, LEFT_MOTOR_BRK_Pin, GPIO_PIN_SET); // Highe电平 左电机停止
#define LEFT_MOTOR_CW HAL_GPIO_WritePin(LEFT_MOTOR_FR_GPIO_Port, LEFT_MOTOR_FR_Pin, GPIO_PIN_RESET); // LOW电平 左电机顺时针旋转
#define LEFT_MOTOR_CCW HAL_GPIO_WritePin(LEFT_MOTOR_FR_GPIO_Port, LEFT_MOTOR_FR_Pin, GPIO_PIN_SET); // High电平 左电机逆时针旋转


#define RIGHT_MOTOR_RUN HAL_GPIO_WritePin(RIGHT_MOTOR_BRK_GPIO_Port, RIGHT_MOTOR_BRK_Pin, GPIO_PIN_RESET); // LOW电平 右电机运行
#define RIGHT_MOTOR_STOP HAL_GPIO_WritePin(RIGHT_MOTOR_BRK_GPIO_Port, RIGHT_MOTOR_BRK_Pin, GPIO_PIN_SET); // Highe电平 右电机停止
#define RIGHT_MOTOR_CW HAL_GPIO_WritePin(RIGHT_MOTOR_FR_GPIO_Port, RIGHT_MOTOR_FR_Pin, GPIO_PIN_RESET); // LOW电平 右电机顺时针旋转
#define RIGHT_MOTOR_CCW HAL_GPIO_WritePin(RIGHT_MOTOR_FR_GPIO_Port, RIGHT_MOTOR_FR_Pin, GPIO_PIN_SET); // High电平 右电机逆时针旋转

void Limit_PWM(int *motorA, int *motorB);
int* Load_PWM(int Left_Motor, int Right_Motor);
#endif //BLDC_MOTOR_H
