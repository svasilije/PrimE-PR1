#include <p30fxxxx.h>
#include "adc.h"
#include "touch.h"
#include "mq3.h"
#include "ldr.h"

void ConfigureADCPins(void)
{
    ADPCFGbits.PCFG6 = 0;
    ADPCFGbits.PCFG8 = 0;
    ADPCFGbits.PCFG9 = 0;
    ADPCFGbits.PCFG10 = 0;

    TRISBbits.TRISB6 = 1;
    TRISBbits.TRISB8 = 1;
    TRISBbits.TRISB9 = 1;
    TRISBbits.TRISB10 = 1;
}

void ADCinit(void)
{
    ADCON1bits.ADSIDL = 0;
    ADCON1bits.FORM = 0;
    ADCON1bits.SSRC = 7;

    ADCON2bits.VCFG = 7;
    ADCON2bits.CSCNA = 1;
    ADCON2bits.SMPI = 3;   // 4-1=3
    ADCON2bits.BUFM = 0;
    ADCON2bits.ALTS = 0;

    ADCON3bits.SAMC = 31;
    ADCON3bits.ADRC = 1;
    ADCON3bits.ADCS = 31;

    ADCHS = 0;
    ADCSSL = 0b0000011101000000; // an6, an8, an9, an10

    ADCON1bits.ASAM = 1;

    IFS0bits.ADIF = 0;
    IEC0bits.ADIE = 1;
}

void __attribute__((__interrupt__, no_auto_psv)) _ADCInterrupt(void)
{
    LDR_UpdateFromADC(ADCBUF0);
    Touch_ADC_Update(ADCBUF1, ADCBUF2);
    MQ3_ADC_Update(ADCBUF3);

    IFS0bits.ADIF = 0;
}