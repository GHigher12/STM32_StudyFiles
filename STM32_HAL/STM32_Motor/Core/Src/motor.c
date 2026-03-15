/********************************************************************************
* @author: GHigher
* @Software: CLion
* @date: 2023/7/27 19:39
* @version: 1.0
* @description: motor
********************************************************************************/


#include "motor.h"

/**
 *    @brief 控制电机进行正转、反转、停止
 *    @param None
 *    @retval None
 */
void LeftMotor_Go() //左电机正转 AIN输出相反电平  BIN也输出相反电平
{
    AIN1_RESET;
    AIN2_SET;
}
void LeftMotor_Back()  //左电机反转
{
    AIN1_SET;
    AIN2_RESET;
}
void LeftMotor_Stop()  //左电机停止 AIN和BIN输出相同电平
{
    AIN1_RESET;
    AIN2_RESET;
}
void RightMotor_Go() //右电机正转 AIN输出相反电平  BIN也输出相反电平
{
    BIN1_SET;
    BIN2_RESET;
}
void RightMotor_Back()  //右电机反转
{
    BIN1_RESET;
    BIN2_SET;
}
void RightMotor_Stop()  //右电机停止 AIN和BIN输出相同电平
{
    BIN1_RESET;
    BIN2_RESET;
}
/**
 *    @brief 绝对值
 *    @param int整数
 *    @retval int整数的绝对值
 */
int GFP_Abs(int p)
{
    int q;
    q=p>0?p:(-p);
    return q;
}

/**
 *    @brief 控制电机进行PWM限速
 *    @param 左右电机的PWM值
 *    @retval None
 */
void Limit_PWM(int *motorA, int *motorB)
{
    if(*motorA>PWM_MAX) *motorA=PWM_MAX;
    if(*motorA<PWM_MIN) *motorA=PWM_MIN;

    if(*motorB>PWM_MAX) *motorB=PWM_MAX;
    if(*motorB<PWM_MIN) *motorB=PWM_MIN;
}

/**
 *    @brief 控制电机进行速度方向控制
 *    @param 左右电机的PWM值
 *    @retval None
 */
void Load_PWM(int Left_Motor, int Right_Motor)
{
    if(Left_Motor>0) LeftMotor_Go();
    else LeftMotor_Back();
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, GFP_Abs(Right_Motor));


    if(Right_Motor>0) RightMotor_Go();
    else RightMotor_Back();
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, GFP_Abs(Left_Motor));
}