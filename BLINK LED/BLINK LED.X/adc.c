#include <p30fxxxx.h>
#include "adc.h"
#include "touch.h"
#include "mq3.h"

volatile unsigned int adc_pir_raw = 0;
volatile unsigned int adc_ldr_raw = 0;

void ConfigureADCPins(void)
{
    ADPCFGbits.PCFG0 = 0;
    ADPCFGbits.PCFG6 = 0;
    ADPCFGbits.PCFG8 = 0;
    ADPCFGbits.PCFG9 = 0;
    ADPCFGbits.PCFG10 = 0;

    TRISBbits.TRISB0 = 1;  /* PIR senzor    (AN0  -> ADCBUF0) */
    TRISBbits.TRISB6 = 1;  /* fotootpornik  (AN6  -> ADCBUF1) */
    TRISBbits.TRISB8 = 1;  /* touch panel   (AN8  -> ADCBUF2) */
    TRISBbits.TRISB9 = 1;  /* touch panel   (AN9  -> ADCBUF3) */
    TRISBbits.TRISB10 = 1; /* MQ3 senzor    (AN10 -> ADCBUF4) */
}

void ADCinit(void)
{
    ADCON1bits.ADSIDL = 0;
    ADCON1bits.FORM = 0;
    ADCON1bits.SSRC = 7;
    ADCON1bits.SAMP = 1;

    ADCON2bits.VCFG = 7;
    ADCON2bits.CSCNA = 1;
    ADCON2bits.SMPI = 4;   /* 5 conversions per interrupt (SMPI = N - 1) */
    ADCON2bits.BUFM = 0;
    ADCON2bits.ALTS = 0;

    ADCON3bits.SAMC = 31;
    ADCON3bits.ADRC = 1;
    ADCON3bits.ADCS = 31;

    ADCHSbits.CH0NB = 0;
    ADCHSbits.CH0NA = 0;
    ADCHSbits.CH0SA = 0;
    ADCHSbits.CH0SB = 0;

    ADCSSL = 0b0000011101000000; /* AN0, AN6, AN8, AN9, AN10 (0x0741) */
    ADCON1bits.ASAM = 1;

    IFS0bits.ADIF = 0;
    IEC0bits.ADIE = 1;
}

void __attribute__((__interrupt__, no_auto_psv)) _ADCInterrupt(void)
{
    adc_pir_raw = ADCBUF0;                /* AN0  - PIR */
    adc_ldr_raw = ADCBUF1;                /* AN6  - LDR */
    Touch_ADC_Update(ADCBUF2, ADCBUF3);   /* AN8, AN9 - Touch panel */
    MQ3_ADC_Update(ADCBUF4);              /* AN10 - MQ3 */

    IFS0bits.ADIF = 0;
}
