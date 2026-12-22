#include <p30fxxxx.h>
#include "timer.h"
#include "buzzer.h"

static volatile unsigned int buzz_ticks = 0;

void __attribute__((__interrupt__, no_auto_psv)) _T3Interrupt(void)
{
    IFS0bits.T3IF = 0;

    if (buzz_ticks > 0U) {
        BUZZER_LAT ^= 1;
        buzz_ticks--;
    } else {
        T3CONbits.TON = 0;
        BUZZER_LAT = 0;
    }
}

void buzz(void)
{
    BUZZER_LAT = 0;
    BUZZER_TRIS = 0;

    Init_T3();
    buzz_ticks = BUZZER_TICKS;
    T3CONbits.TON = 1;

    while (buzz_ticks > 0U) {
        /* Wait for beep to finish */
    }
}
