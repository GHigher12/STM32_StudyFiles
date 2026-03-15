/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "motor.h"
#include "pid.h"
#include "ano_upper.h"
#include "string.h"
#include "cJSON.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
//---------电机极对数-------
#define P 5
//---------速度控制数据-------
int PWM_MAX = 1000, PWM_MIN = -1000;  //PWM限制
uint32_t capture_left_Buf[3] = {0};   //左电机存放计数值
uint32_t capture_right_Buf[3] = {0};   //右存放计数值
uint8_t capture_left_Cnt = 0;    //左电机状态标志位
uint8_t capture_right_Cnt = 0;   //右电机状态标志位
uint8_t left_tim_flag = 0;
uint32_t left_time, right_time;   //周期时间
int32_t left_speed, right_speed; //电机速度
int32_t target_L, target_R; //电机速度
int *speed_flag;
//uint32_t Go_PWM = 300;
//uint32_t Turn_PWM = 200;
PID_struct PID_Left;
PID_struct PID_Right;
//uint32_t Left_Speed_target = 1500;
int32_t Left_PWM, Right_PWM;
//---------串口接收数据-------
extern uint8_t Usart4_ReadBuf[255];
//uint8_t Rxdata = ' ';
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM3_Init();
  MX_UART4_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_TIM_IC_Start_IT(&htim4,TIM_CHANNEL_1);  //开启TIM2的捕获通道1
  HAL_TIM_IC_Start_IT(&htim4,TIM_CHANNEL_2);  //开启TIM4的捕获通道2
  __HAL_TIM_ENABLE_IT(&htim4,TIM_IT_UPDATE);  //使能更新中断
  __HAL_UART_ENABLE_IT(&huart4, UART_IT_RXNE); //使能串口接收中断

  PID_Init(&PID_Left);
  PID_Init(&PID_Right);
  cJSON *cJsonData, *cJsonValue;
//  Left_PWM = (int)(Left_Speed_target/2);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

//      if(left_speed < (Left_Speed_target-10)) Left_PWM+=2;
//      if(left_speed > Left_Speed_target+10) Left_PWM-=2;
      Left_PWM = (int32_t)PID_realize(&PID_Left, left_speed);
      Right_PWM = (int32_t)PID_realize(&PID_Right, right_speed);
      printf("Left_pwm = %d, Right_PWM = %d\r\n", Left_PWM, Right_PWM);
      speed_flag = Load_PWM(Left_PWM, Right_PWM);

//      HAL_UART_Receive(&huart4, &Rxdata,1, 0xFF);
//      if(Rxdata == 'w') speed_flag = Load_PWM(Go_PWM, Go_PWM);
//      if(Rxdata == 's') speed_flag = Load_PWM(-Go_PWM, -Go_PWM);
//      if(Rxdata == 'a') speed_flag = Load_PWM(-Turn_PWM, Turn_PWM);
//      if(Rxdata == 'd') speed_flag = Load_PWM(Turn_PWM, -Turn_PWM);
//      if(Rxdata == 'x') {speed_flag = Load_PWM(0, 0); left_speed=right_speed=0;};
      if(Usart_WaitReasFinish() == 0)
      {
          cJsonData = cJSON_Parse((const char *)Usart4_ReadBuf);
          if(cJSON_GetObjectItem(cJsonData, "target_L") != NULL)
          {
              cJsonValue = cJSON_GetObjectItem(cJsonData, "target_L");
              target_L = (int32_t)cJsonValue->valuedouble;
              PID_Left.target_val = (float)target_L;
          }
          if(cJSON_GetObjectItem(cJsonData, "target_R") != NULL)
          {
              cJsonValue = cJSON_GetObjectItem(cJsonData, "target_R");
              target_R = (int32_t)cJsonValue->valuedouble;
              PID_Right.target_val = (float)target_R;
          }
          if(cJsonData != NULL)
          {
              cJSON_Delete(cJsonData);
          }
          memset(Usart4_ReadBuf, 0, 255);
//          printf("target_L:%d,target_R:%d \r\n",target_L, target_R);
      }

      switch (capture_left_Cnt){
          case 0:
              capture_left_Cnt++;
              __HAL_TIM_SET_CAPTUREPOLARITY(&htim4, TIM_CHANNEL_1, TIM_INPUTCHANNELPOLARITY_RISING);
              HAL_TIM_IC_Start_IT(&htim4, TIM_CHANNEL_1);	//启动输入捕获 或者: __HAL_TIM_ENABLE(&htim2);
              break;
          case 3:
              left_time = capture_left_Buf[1]- capture_left_Buf[0];    //周期
              left_speed =  speed_flag[0] * (1000000*60/left_time/P/3);
              capture_left_Cnt = 0;  //清空标志位
              left_tim_flag = 1;
              break;
      }
      switch (capture_right_Cnt){
          case 0:
              capture_right_Cnt++;
              __HAL_TIM_SET_CAPTUREPOLARITY(&htim4, TIM_CHANNEL_2, TIM_INPUTCHANNELPOLARITY_RISING);
              HAL_TIM_IC_Start_IT(&htim4, TIM_CHANNEL_2);	//启动输入捕获       或者: __HAL_TIM_ENABLE(&htim2);
              break;
          case 3:
              right_time = capture_right_Buf[1]- capture_right_Buf[0];    //周期
              right_speed = speed_flag[1] * (1000000*60/right_time/P/3);
              capture_right_Cnt = 0;  //清空标志位
              break;
      }
//      if(left_tim_flag == 0) left_speed = 0;
//      printf("speed_flag = %d\r\n", speed_flag);
//      printf("{\"left_time\":%d,\"right_time\":%d} \r\n",left_time, right_time);
      printf("{\"left_speed\":%d,\"right_speed\":%d} \r\n",left_speed, right_speed);
//      ANO_DT_Send_F2(left_speed, right_speed, (int16_t)PID_Left.target_val, (int16_t)PID_Right.target_val);
      HAL_Delay(1);

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 84;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
//定时器输入捕获中断处理回调函数
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)// 捕获中断发生时执行
{
    if(htim->Instance == TIM4)
    {
        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
        {

            switch(capture_left_Cnt){
                case 1:
                    capture_left_Buf[0] = HAL_TIM_ReadCapturedValue(&htim4,TIM_CHANNEL_1);//获取当前的捕获值
                    capture_left_Cnt++;
                    break;
                case 2:
                    capture_left_Buf[1] = HAL_TIM_ReadCapturedValue(&htim4,TIM_CHANNEL_1);//获取当前的捕获值.
                    HAL_TIM_IC_Stop_IT(&htim4,TIM_CHANNEL_1); //停止捕获   或者: __HAL_TIM_DISABLE(&htim4);
                    capture_left_Cnt++;
            }
        }
        if(htim->Channel == HAL_TIM_ACTIVE_CHANNEL_2)
        {
            switch(capture_right_Cnt){
                case 1:
                    capture_right_Buf[0] = HAL_TIM_ReadCapturedValue(&htim4,TIM_CHANNEL_2);//获取当前的捕获值
                    capture_right_Cnt++;
                    break;
                case 2:
                    capture_right_Buf[1] = HAL_TIM_ReadCapturedValue(&htim4,TIM_CHANNEL_2);//获取当前的捕获值.
                    HAL_TIM_IC_Stop_IT(&htim4,TIM_CHANNEL_2); //停止捕获   或者: __HAL_TIM_DISABLE(&htim4);
                    capture_right_Cnt++;
            }
        }
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
