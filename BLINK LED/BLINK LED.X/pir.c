#include <p30fxxxx.h>
#include "pir.h"

static int s_prev = 0;

void PIR_Init(void)
{
    ADPCFGbits.PCFG0 = 1;  /* RB0 digital (does not touch AN6, AN8, AN9, AN10) */
    TRISBbits.TRISB0 = 1;  /* RB0 input */

    if (PORTBbits.RB0 == 1) {
        s_prev = 1;
    } else {
        s_prev = 0;
    }
}

int PIR_Motion(void)
{
    if (PORTBbits.RB0 == 1) {
        return 1;
    } else {
        return 0;
    }
}

int PIR_MotionStarted(void)
{
    int now;
    int started;

    now = PIR_Motion();

    if (now == 1 && s_prev == 0) {
        started = 1;
    } else {
        started = 0;
    }

    s_prev = now;
    return started;
}
