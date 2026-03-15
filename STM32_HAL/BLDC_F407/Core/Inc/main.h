/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define TRANSMIT_CCW_Pin GPIO_PIN_6
#define TRANSMIT_CCW_GPIO_Port GPIOF
#define TRANSMIT_CW_Pin GPIO_PIN_7
#define TRANSMIT_CW_GPIO_Port GPIOF
#define LEFT_MOTOR_FR_Pin GPIO_PIN_12
#define LEFT_MOTOR_FR_GPIO_Port GPIOB
#define LEFT_MOTOR_BRK_Pin GPIO_PIN_13
#define LEFT_MOTOR_BRK_GPIO_Port GPIOB
#define RIGHT_MOTOR_FR_Pin GPIO_PIN_14
#define RIGHT_MOTOR_FR_GPIO_Port GPIOB
#define RIGHT_MOTOR_BRK_Pin GPIO_PIN_15
#define RIGHT_MOTOR_BRK_GPIO_Port GPIOB
#define LIFT_DOWN_Pin GPIO_PIN_8
#define LIFT_DOWN_GPIO_Port GPIOC
#define LIFIT_UP_Pin GPIO_PIN_9
#define LIFIT_UP_GPIO_Port GPIOC
/* USER CODE BEGIN Private defines */
extern int PWM_MAX, PWM_MIN;
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
