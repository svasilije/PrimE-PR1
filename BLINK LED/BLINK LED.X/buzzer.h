#ifndef BUZZER_H
#define BUZZER_H

#include <p30fxxxx.h>

#define BUZZER_TRIS  TRISDbits.TRISD0
#define BUZZER_LAT   LATDbits.LATD0

/* timer3 tick na 0.3 ms -> 300 tickova = 90 ms buzz treba biti oko 1.67khz */
#define BUZZER_TICKS 300U

void buzz(void);

#endif /* BUZZER_H */
