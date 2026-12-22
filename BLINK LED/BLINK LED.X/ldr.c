#include "ldr.h"
#include "adc.h"

static volatile unsigned int ldr_raw = 0;
static unsigned char ldr_dark_state = 0;

void LDR_Init(void)
{
    ConfigureADCPins();
    ADCinit();

    IFS0bits.ADIF = 0;      /* Clear pending flag left set at end of ADCinit() */
    ADCON1bits.ADON = 1;    /* ADCinit() leaves ADON commented out */
}

/* Call this inside your _ADCInterrupt handler: LDR_UpdateFromADC(ADCBUF0); */
void LDR_UpdateFromADC(unsigned int buf0_value)
{
    ldr_raw = buf0_value;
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
