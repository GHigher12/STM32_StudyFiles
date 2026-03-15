#include "led.h"

/**************************************************************************
函数功能：LED闪烁
入口参数：闪烁频率
返回  值：无
**************************************************************************/
void Led_Flash(uint16_t time)
{
    static int temp = 0;
    if(++temp == time)
    {
        HAL_GPIO_TogglePin(LED1_GPIO_Port, LED1_Pin);
        temp=0;
    }
}