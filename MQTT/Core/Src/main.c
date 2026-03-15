/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2022 STMicroelectronics.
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
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "oled.h"
#include "esp8266.h"
#include "onenet.h"
#include "dht11.h"
#include "bh1750.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t alarmFlag = 1;//是否报警的标志
//uint8_t alarm_is_free = 10;//报警器是否被手动操作，如果被手动操作即设置为0
char oledBuf[20];
uint8_t humidityH;   //湿度整数部分
uint8_t humidityL;   //湿度小数部分
uint8_t temperatureH;   //温度整数部分
uint8_t temperatureL;   //温度小数部分
uint16_t Light;
uint8_t Led_Status=0;
char PUB_BUF[256];//上传数据的buf
const char *devSubTopic[] = {"/mysmarthome/sub"};
const char devPubTopic[] = "/mysmarthome/pub";
uint8_t ESP8266_INIT_OK = 0;//esp8266初始化完成标志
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
    unsigned short timeCount = 0;	//发送间隔变量
    unsigned char *dataPtr = NULL;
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
  MX_USART1_UART_Init();
  MX_USART2_UART_Init();
  MX_I2C1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  /* USER CODE BEGIN 2 */
    OLED_Init();
    OLED_ColorTurn(0);//0姝ｅ父鏄剧ず锛?1 鍙嶈壊鏄剧ず
    OLED_DisplayTurn(0);//0姝ｅ父鏄剧ず 1 灞忓箷缈昏浆鏄剧ず
    OLED_Clear();
    DHT11_Init();
    HAL_TIM_Base_Start_IT(&htim2);
    UsartPrintf(&huart1, "Hardware init OK\r\n");
    if(!ESP8266_INIT_OK){
        OLED_Clear();
        sprintf(oledBuf,"Waiting For");
        OLED_ShowString(16,0,(u8*)oledBuf,16);//8*16 “ABC”
        sprintf(oledBuf,"WiFi");
        OLED_ShowString(48,18,(u8*)oledBuf,16);//8*16 “ABC”
        sprintf(oledBuf,"Connection");
        OLED_ShowString(24,36,(u8*)oledBuf,16);//8*16 “ABC”
        OLED_Refresh();
    }
    ESP8266_Init();					//初始化ESP8266
    OLED_Clear();
    sprintf(oledBuf,"Waiting For");
    OLED_ShowString(16,0,(u8*)oledBuf,16);//8*16 “ABC”
    sprintf(oledBuf,"MQTT Server");
    OLED_ShowString(16,18,(u8*)oledBuf,16);//8*16 “ABC”
    sprintf(oledBuf,"Connection");
    OLED_ShowString(24,36,(u8*)oledBuf,16);//8*16 “ABC”
    OLED_Refresh();

    while(OneNet_DevLink())
        HAL_Delay(500);//接入OneNET
    OLED_Clear();

    HAL_GPIO_WritePin(BEEP_GPIO_Port,BEEP_Pin,GPIO_PIN_RESET);
    HAL_Delay(500);
    HAL_GPIO_WritePin(BEEP_GPIO_Port,BEEP_Pin,GPIO_PIN_SET);
    MX_TIM2_Init();
    HAL_TIM_Base_Start_IT(&htim2);
    OneNet_Subscribe(devSubTopic, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1) {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
      if (timeCount % 40 == 0)//1000ms / 25 = 40 一秒执行一次
      {
          /********** 温湿度传感器获取数据**************/
          DHT11_Read_Data(&humidityH, &humidityL, &temperatureH, &temperatureL);
          UsartPrintf(&huart1, "\r\n");
          UsartPrintf(&huart1, "温度：%d.%d  湿度：%d.%d ", humidityH, humidityL, temperatureH, temperatureL);
          /********** 光照度传感器获取数据**************/
          Light = Get_BH1750_Value();
          UsartPrintf(&huart1, "光照度：%d lx\r\n", Light);
          UsartPrintf(&huart1, "\r\n");

//      if (alarm_is_free == 10)//报警器控制权是否空闲 alarm_is_free == 10 初始值为10
//      {
//          if ((humidityH < 80) && (temperatureH < 30) && (Light < 1000))
//          {
//              HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_RESET);
//              HAL_GPIO_WritePin(BEEP_GPIO_Port,BEEP_Pin,GPIO_PIN_RESET);
//          }
//          else
//          {
//              HAL_GPIO_WritePin(LED_GPIO_Port,LED_Pin,GPIO_PIN_SET);
//              HAL_GPIO_WritePin(BEEP_GPIO_Port,BEEP_Pin,GPIO_PIN_SET);
//          }
//      }
//      if (alarm_is_free < 10)alarm_is_free++;
  }
          if(++timeCount >= 200)	// 5000ms / 25 = 200 发送间隔5000ms
          {
              Led_Status = HAL_GPIO_ReadPin(LED_GPIO_Port,LED_Pin);//读取LED0的状态
              alarmFlag = HAL_GPIO_ReadPin(BEEP_GPIO_Port,BEEP_Pin);
              UsartPrintf(&huart1,"=========================================\r\n");
              UsartPrintf(&huart1,"发布数据\r\n");
              UsartPrintf(&huart1, "OneNet_Publish\r\n");
              sprintf(PUB_BUF,"{\"Hum\":%d.%d,\"Temp\":%d.%d,\"Light\":%d,\"Led\":%d,\"Beep\":%d}",
                      humidityH,humidityL,temperatureH,temperatureL,Light,Led_Status?0:1,alarmFlag);
              OneNet_Publish(devPubTopic, PUB_BUF);
              UsartPrintf(&huart1,"=========================================\r\n");
              timeCount = 0;
              ESP8266_Clear();
          }
      //数据解析
      dataPtr = ESP8266_GetIPD(2);
      if(dataPtr != NULL)
          OneNet_RevPro(dataPtr);

      HAL_Delay(10);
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
//void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
//{
//    HAL_Delay(10);
//    switch(GPIO_Pin){
//        case KEY1_Pin:
//            HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
//            break;
//        case KEY2_Pin:
//            HAL_GPIO_TogglePin(BEEP_GPIO_Port,BEEP_Pin);
//            break;
//    }
//}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim==&htim2)
    {
        sprintf(oledBuf,"Light:%dLx",Light);
        OLED_ShowString(0,0,(uint8_t*)oledBuf,16);//8*16 “ABC”
        sprintf(oledBuf,"Hum:%d.%d %%",humidityH,humidityL);
        OLED_ShowString(0,16,(uint8_t*)oledBuf,16);//8*16 “ABC”
        sprintf(oledBuf,"Temp:%d.%d C",temperatureH,temperatureL);
        OLED_ShowString(0,32,(uint8_t *)oledBuf,16);//8*16 “ABC”
        OLED_Refresh();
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
