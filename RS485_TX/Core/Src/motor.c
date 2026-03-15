/********************************************************************************
* @author: GHigher
* @Software: CLion
* @date: 2023/8/3 19:35
* @version: 1.0
* @description: motor
********************************************************************************/
#include "motor.h"
extern MBRTUMaterTypeDef MBRTUHandle;

uint16_t pusRegval_buff1[2] = {0xFFCE, 0x0032};
uint16_t pusRegval_buff2[2] = {0x0032, 0xFFCE};
void Go_Straight()
{
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2088, 0XFFCE, 100);
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2089, 0X0032, 100);
//    MBRTUMasterWriteMultipleRegisters(&MBRTUHandle, 1, 0x2088, 0x000204,pusRegval_buff1,100);

}

void Go_Back()
{
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2088, 0X0032, 100);
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2089, 0XFFCE, 100);
//    MBRTUMasterWriteMultipleRegisters(&MBRTUHandle, 1, 0x2088, 0x000204,pusRegval_buff2,100);
}

void Turn_Left()
{
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2088, 0X000F, 100);
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2089, 0X000F, 100);

}

void Turn_Right()
{
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2088, 0XFFF1, 100);
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2089, 0XFFF1, 100);
}

void Stop()
{
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2088, 0X0000, 100);
    MBRTUMasterWriteSingleRegister(&MBRTUHandle, 1, 0X2089, 0X0000, 100);

}