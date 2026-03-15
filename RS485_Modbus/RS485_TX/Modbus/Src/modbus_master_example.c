///*
// * modbus_master_example.c
// *
// *  Created on: 2022年4月29日
// *      Author: hello
// */
//
//#include "mbrtu_master.h"
//#include "usart.h"
//#include "tim.h"
//
//#ifdef USE_RTOS
//
//static void mutex_lock(void)
//{
//}
//
//static void mutex_unlock(void)
//{
//}
//
//#endif
//
//static void timerStop(void)
//{
//    HAL_TIM_Base_Stop_IT(&htim3);
//}
//
//static void timerStart(void)
//{
//    __HAL_TIM_SET_COUNTER(&htim3, 0);
//    HAL_TIM_Base_Start_IT(&htim3);
//}
//
//static void delayms(uint32_t nms)
//{
//    HAL_Delay(nms);
//}
//
//static uint32_t sendData(const void *buf, uint32_t len)
//{
//    if (HAL_UART_Transmit(&huart2, (uint8_t *)buf, len, 100) != HAL_OK)
//    {
//        len = 0;
//    }
//    return len;
//}
//
//static void readCoilsCallback(uint16_t usStartAddr, uint16_t usNum, const uint8_t *pucBitsOfCoilsState, uint16_t usLen)
//{
//    uint8_t ucLoops = (usNum - 1) / 8 + 1;
//    uint8_t ucState, ucBits;
//
//    printf(" Read %d coils starting at start address %d: ", usNum, usStartAddr);
//
//    while (ucLoops != 0)
//    {
//        ucState = *pucBitsOfCoilsState++;
//        ucBits = 0;
//        while (usNum != 0 && ucBits < 8)
//        {
//            printf("%d ", ucState & 0X01 ? 1 : 0);
//            ucState >>= 1;
//            usNum--;
//            ucBits++;
//        }
//        ucLoops--;
//    }
//
//    printf("\r\n");
//}
//
//static void readDiscreteInputsCallback(uint16_t usStartAddr, uint16_t usNum, const uint8_t *pucBitsOfDiscreteInputsState, uint16_t usLen)
//{
//    uint8_t ucLoops = (usNum - 1) / 8 + 1;
//    uint8_t ucState, ucBits;
//
//    printf(" Read %d discrete inputs starting at start address %d: ", usNum, usStartAddr);
//
//    while (ucLoops != 0)
//    {
//        ucState = *pucBitsOfDiscreteInputsState++;
//        ucBits = 0;
//        while (usNum != 0 && ucBits < 8)
//        {
//            printf("%d ", ucState & 0X01 ? 1 : 0);
//            ucState >>= 1;
//            usNum--;
//            ucBits++;
//        }
//        ucLoops--;
//    }
//
//    printf("\r\n");
//}
//
//static void readHoldingRegistersCallback(uint16_t usStartAddr, uint16_t usNum, const uint16_t *pusHoldingRegistersVal, uint16_t usLen)
//{
//    uint16_t val;
//    printf(" Read %d hold registers starting at start address %d: ", usNum, usStartAddr);
//    while (usLen--)
//    {
//        val = *pusHoldingRegistersVal++;
//        val = ((val & 0X00FF) << 8) | ((val & 0XFF00) >> 8); // 转换大小端
//        printf("%04X ", val);
//    }
//    printf("\r\n");
//}
//
//static void readInputRegistersCallback(uint16_t usStartAddr, uint16_t usNum, const uint16_t *pusInputRegistersVal, uint16_t usLen)
//{
//    uint16_t val;
//    printf(" Read %d input registers starting at start address %d: ", usNum, usStartAddr);
//    while (usLen--)
//    {
//        val = *pusInputRegistersVal++;
//        val = ((val & 0X00FF) << 8) | ((val & 0XFF00) >> 8); // 转换大小端
//        printf("%04X ", val);
//    }
//    printf("\r\n");
//}
//
//MBRTUMaterTypeDef MBRTUHandle =
//    {
//        .delayms = delayms,
//        .timerStart = timerStart,
//        .timerStop = timerStop,
//        .sendData = sendData,
//        .readCoilsCallback = readCoilsCallback,
//        .readDiscreteInputsCallback = readDiscreteInputsCallback,
//        .readHoldingRegistersCallback = readHoldingRegistersCallback,
//        .readInputRegistersCallback = readInputRegistersCallback,
//
//#ifdef USE_RTOS // 使用了RTOS那么需要实现互斥
//        .lock = mutex_lock,
//        .unlock = mutex_unlock,
//#endif
//};
//
//int main_example()
//{
//    uint8_t BitsOfCoils[2] = {0X0F, 0X03};
//    uint16_t Regs[10] = {0XA000, 0XA001, 0XA002, 0XA003, 0XA004, 0XA005, 0XA006, 0XA007, 0XA008, 0XA009};
//
//    // 定时器初始化,设置为3.5个字符的超时时间
//    // Timer_Init();
//
//    // 串口初始化,初始化波特率等
//    // UART_Init();
//
//    // 读编号为0~9的10路线圈
//    MBRTUMasterReadCoils(&MBRTUHandle, 1, 0, 10, 100);
//
//    // 读编号为0~9的10路离散量输入
//    MBRTUMasterReadDiscreteInputs(&MBRTUHandle, 1, 0, 10, 100);
//
//    // 读编号为0~9的10路保持寄存器
//    MBRTUMasterReadHoldingRegisters(&MBRTUHandle, 1, 0, 10, 100);
//
//    // 读编号为0~9的10路输入寄存器
//    MBRTUMasterReadInputRegisters(&MBRTUHandle, 1, 0, 10, 100);
//
//    // 将编号0线圈设置为1
//    MBRTUMasterWriteSingleCoil(&MBRTUHandle, 1, 0, 1, 100);
//
//    // 将编号0寄存器设置为0XAABB
//    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0, 0XAABB, 100);
//
//    // 将编号0~9的10个线圈状态设置为1100001111
//    MBRTUMasterWriteMultipleCoils(&MBRTUHandle, 1, 0, 10, BitsOfCoils, 100);
//
//    // 将编号0~9的10个寄存器设置为Regs里的值
//    MBRTUMasterWriteMultipleRegisters(&MBRTUHandle, 1, 0, 10, Regs, 100);
//
//    return 0;
//}
//
////	int i;
////	uint8_t* p = (uint8_t *)buf;
////	for(i = 0; i < len; i++)
////	{
////		printf("%02X ", p[i]);
////	}
////	printf("\n");
