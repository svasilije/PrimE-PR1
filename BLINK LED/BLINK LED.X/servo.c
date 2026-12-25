// sg90 servo: softverski pwm od 50 hz preko timer2, signal na rb11
#include <p30fxxxx.h>
#include "servo.h"

// fcy = 10 mhz, preskaler 1:8, jedan takt = 0.8 us
#define SERVO_PERIOD 25000U   // 20 ms
#define SERVO_MIN     1250U   // 1 ms, 0 stepeni
#define SERVO_MAX     2500U   // 2 ms, 180 stepeni

static volatile unsigned int pulse = (SERVO_MIN + SERVO_MAX) / 2;

void servoInit(void)
{
    ADPCFGbits.PCFG11 = 1;
    LATBbits.LATB11 = 0;
    TRISBbits.TRISB11 = 0;

    T2CON = 0;
    T2CONbits.TCKPS = 1;      // 1:8
    TMR2 = 0;
    PR2 = SERVO_PERIOD - 1;

    IFS0bits.T2IF = 0;
    IEC0bits.T2IE = 1;
    T2CONbits.TON = 1;
}

void servoSetAngle(uint8_t angle)
{
    if (angle > 180) {
        angle = 180;
    }
    pulse = SERVO_MIN + (unsigned int)(((unsigned long)angle * (SERVO_MAX - SERVO_MIN)) / 180);
}

void __attribute__((__interrupt__, no_auto_psv)) _T2Interrupt(void)
{
    static unsigned int high_time;

    IFS0bits.T2IF = 0;

    if (LATBbits.LATB11 == 0) {
        high_time = pulse;
        PR2 = high_time - 1;
        LATBbits.LATB11 = 1;
    } else {
        PR2 = SERVO_PERIOD - high_time - 1;
        LATBbits.LATB11 = 0;
    }
}