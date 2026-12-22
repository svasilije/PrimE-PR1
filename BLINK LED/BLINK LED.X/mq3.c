#include "mq3.h"
#include "adc.h"

static volatile unsigned int mq3_raw = 0;

void __attribute__((__interrupt__, no_auto_psv)) _ADCInterrupt(void)
{
    mq3_raw = ADCBUF0;
    IFS0bits.ADIF = 0;
}

void MQ3_Init(void)
{
    ADCinit();
    ADCON1bits.ADON = 1;
}

unsigned int MQ3_ReadRaw(void)
{
    return mq3_raw;
}
