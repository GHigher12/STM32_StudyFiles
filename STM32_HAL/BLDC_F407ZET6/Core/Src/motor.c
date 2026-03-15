/********************************************************************************
* @author: GHigher
* @Software: CLion
* @date: 2024/1/6 16:50
* @version: 1.0
* @description: motor
********************************************************************************/

#include "motor.h"

/**
 *    @brief 控制电机进行正转、反转、停止
 *    @param None
 *    @retval None
 */
void LeftMotor_CW() // 左电机顺时针旋转
{
    LEFT_MOTOR_RUN;
    LEFT_MOTOR_CW;
}
void LeftMotor_CCW()  // 左电机逆时针旋转
{
    LEFT_MOTOR_RUN;
    LEFT_MOTOR_CCW;
}

void RightMotor_CW() // 右电机顺时针旋转
{
    RIGHT_MOTOR_RUN;
    RIGHT_MOTOR_CW;
}
void RightMotor_CCW()  // 右电机逆时针旋转
{
    RIGHT_MOTOR_RUN;
    RIGHT_MOTOR_CCW;
}

void Motor_Stop()  // 电机停止
{
    LEFT_MOTOR_STOP;
    RIGHT_MOTOR_STOP;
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
 *    @retval 速度的正负
 */
int* Load_PWM(int Left_Motor, int Right_Motor)
{

    int *speed_flag;
    speed_flag  = (int *)malloc(2*sizeof(int));
    Limit_PWM(&Left_Motor, &Right_Motor);
    if(Left_Motor>0) {LeftMotor_CW(); *speed_flag = 1;}
    else {LeftMotor_CCW(); *speed_flag = -1;};
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, GFP_Abs(Left_Motor));

    if(Right_Motor>0) {RightMotor_CCW(); *(speed_flag+1) = 1;}
    else {RightMotor_CW(); *(speed_flag+1) = -1;}
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, GFP_Abs(Right_Motor));

    return speed_flag;
}
