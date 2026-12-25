#include "ldr.h"
#include "adc.h"

static volatile unsigned int ldr_raw = 0;
static unsigned char ldr_dark_state = 0;

void LDR_Init(void)
{
    // adc se pokrece u initAll
}

/* ovo se zove u _ADCInterrupt handler: LDR_UpdateFromADC(ADCBUF0) ali je vec pozvano u adc.c */
void LDR_UpdateFromADC(unsigned int buf0_value)
{
    ldr_raw = buf0_value;
}

unsigned int LDR_ReadRaw(void)
{
    return ldr_raw;
}

/* podrazumijeva LDR vezan na +5V i otpornik na GND, manje = tamnije */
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