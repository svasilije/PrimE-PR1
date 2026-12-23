#include <p30fxxxx.h>
#include "adc.h"
#include "touch.h"
#include "mq3.h"
#include "ldr.h"
 
volatile unsigned int adc_pir_raw = 0;
 
void ConfigureADCPins(void)
{
    ADPCFGbits.PCFG0  = 0;
    ADPCFGbits.PCFG8  = 0;
    ADPCFGbits.PCFG9  = 0;
    ADPCFGbits.PCFG10 = 0;
    ADPCFGbits.PCFG12 = 0; /* CHANGED: Enable AN12 instead of AN6 */
 
    TRISBbits.TRISB0  = 1; /* PIR senzor    (AN0  -> ADCBUF0) */
    TRISBbits.TRISB8  = 1; /* touch panel   (AN8  -> ADCBUF1) */
    TRISBbits.TRISB9  = 1; /* touch panel   (AN9  -> ADCBUF2) */
    TRISBbits.TRISB10 = 1; /* MQ3 senzor    (AN10 -> ADCBUF3) */
    TRISBbits.TRISB12 = 1; /* fotootpornik  (AN12 -> ADCBUF4) */
}
 
void ADCinit(void)
{
    ADCON1bits.ADSIDL = 0;
    ADCON1bits.FORM   = 0;
    ADCON1bits.SSRC   = 7;
    ADCON1bits.SAMP   = 1;
 
    ADCON2bits.VCFG  = 7;
    ADCON2bits.CSCNA = 1;
    ADCON2bits.SMPI  = 4;   /* Still 5 conversions per interrupt (SMPI = N - 1) */
    ADCON2bits.BUFM  = 0;
    ADCON2bits.ALTS  = 0;
 
    ADCON3bits.SAMC = 31;
    ADCON3bits.ADRC = 1;
    ADCON3bits.ADCS = 31;
 
    ADCHSbits.CH0NB = 0;
    ADCHSbits.CH0NA = 0;
    ADCHSbits.CH0SA = 0;
    ADCHSbits.CH0SB = 0;
 
    /* CHANGED: Scan AN0, AN8, AN9, AN10, AN12 (0x1701) */
    ADCSSL = 0b0001011100000001; 
    ADCON1bits.ASAM = 1;
 
    IFS0bits.ADIF = 0;
    IEC0bits.ADIE = 1;
}
 
void __attribute__((__interrupt__, no_auto_psv)) _ADCInterrupt(void)
{
    adc_pir_raw = ADCBUF0;                /* AN0  - PIR */
    Touch_ADC_Update(ADCBUF1, ADCBUF2);   /* AN8, AN9 - Touch panel (Shifted!) */
    MQ3_ADC_Update(ADCBUF3);              /* AN10 - MQ3 (Shifted!) */
    LDR_UpdateFromADC(ADCBUF4);           /* AN12 - LDR (Now ADCBUF4!) */
 
    IFS0bits.ADIF = 0;
}