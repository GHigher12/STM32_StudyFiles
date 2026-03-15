#include "transmit.h"


void Transmit_ClockWise()
{
    TRANSMIT_CW_RUN;
    TRANSMIT_CCW_STOP;
}


void Transmit_Counter_ClockWise()
{
    TRANSMIT_CW_STOP;
    TRANSMIT_CCW_RUN;
}

void Transmit_Stop()
{
    TRANSMIT_CW_RUN;
    TRANSMIT_CCW_RUN;
}