#include "ldr.h"
 
static volatile unsigned int ldr_raw = 0;
static unsigned char ldr_dark_state = 0;
 
void LDR_Init(void)
{
    ldr_raw = 0;
    ldr_dark_state = 0;
}
 
/* Call this inside _ADCInterrupt: LDR_UpdateFromADC(ADCBUF1); */
void LDR_UpdateFromADC(unsigned int adc_value)
{
    ldr_raw = adc_value;
}
 
unsigned int LDR_ReadRaw(void)
{
    return ldr_raw;
}
 
/* Assumes LDR is connected to +5V and fixed resistor to GND (lower value = darker) */
unsigned char LDR_IsDark(void)
{
    unsigned int val = ldr_raw;
 
    if (val < LDR_DARK_THRESHOLD) {
        ldr_dark_state = 1;
    } else if (val > LDR_BRIGHT_THRESHOLD) {
        ldr_dark_state = 0;
    }
 
    return ldr_dark_state;
}
 