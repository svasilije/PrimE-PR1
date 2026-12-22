#ifndef BUZZER_H
#define BUZZER_H

#include <p30fxxxx.h>

#define BUZZER_TRIS  TRISDbits.TRISD0
#define BUZZER_LAT   LATDbits.LATD0

/* Timer3 ticks every 0.1 ms -> 1000 ticks = 100 ms beep (5 kHz square wave) */
#define BUZZER_TICKS 1000U

void buzz(void);

#endif /* BUZZER_H */
