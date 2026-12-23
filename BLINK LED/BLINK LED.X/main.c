#include <stdio.h>
#include <stdlib.h>
#include <p30fxxxx.h>

#include "adc.h"
#include "buzzer.h"
#include "servo.h"
#include "mq3.h"
#include "pir.h"
#include "ldr.h"
#include "uart.h"
#include "glcd.h"
#include "touch.h"

_FOSC(CSW_FSCM_OFF & XT_PLL4);
_FWDT(WDT_OFF);

void uint_to_str(unsigned int val, char *buf)
{
    char tmp[6];
    int k;
    int m;

    if (val == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }

    k = 0;
    while (val > 0) {
        tmp[k] = (char)('0' + (val % 10));
        val = val / 10;
        k = k + 1;
    }

    m = 0;
    while (k > 0) {
        k = k - 1;
        buf[m] = tmp[k];
        m = m + 1;
    }
    buf[m] = '\0';
}

void initAll(void)
{
    initUART1();
    ConfigureLCDPins();
    GLCD_LcdInit();

    ConfigureADCPins();
    ADCinit();

    LDR_Init();
    MQ3_Init();
    touchInit();
    servoInit();
    PIR_Init();

    ADCON1bits.ADON = 1;
}

int main(int argc, char** argv)
{
    int started;
    int active;
    unsigned int count;
    char buf[6];

    count = 0;

    initAll();

    TRISDbits.TRISD9 = 0;
    LATDbits.LATD9   = 0;

    while (1) {
        started = PIR_MotionStarted();
        active  = PIR_Motion();

        if (started == 1) {
            count = count + 1;
            uint_to_str(count, buf);
            RS232_putst("cnt=");
            RS232_putst(buf);
            WriteUART1(13);
            WriteUART1(10);
        }

        if (active == 1) {
            LATDbits.LATD0 = 1;
        } else {
            LATDbits.LATD0 = 0;
        }
    }

    return (EXIT_SUCCESS);
}
