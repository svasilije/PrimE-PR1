#include "mq3.h"
#include "adc.h"

static volatile unsigned int mq3_raw = 0;

void MQ3_ADC_Update(unsigned int raw)
{
    mq3_raw = raw;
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
