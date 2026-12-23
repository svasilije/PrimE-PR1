#include <p30fxxxx.h>
#include "mq3.h"

static volatile unsigned int mq3_raw = 0;

void MQ3_Init(void)
{
    ADPCFGbits.PCFG10 = 0;   /* AN10 analogni */
    TRISBbits.TRISB10 = 1;   /* RB10 ulaz */
}

void MQ3_ADC_Update(unsigned int vrijednost)
{
    mq3_raw = vrijednost;
}

unsigned int MQ3_GetRaw(void)
{
    return mq3_raw;
}

unsigned int MQ3_GetValue(void)
{
    long y;

    y = 2000L + ((long)mq3_raw - MQ3_VAZDUH) * 2000L
              / (MQ3_MARKER - MQ3_VAZDUH);

    if (y < 0L)
        y = 0L;
    if (y > 4095L)
        y = 4095L;

    return (unsigned int)y;
}