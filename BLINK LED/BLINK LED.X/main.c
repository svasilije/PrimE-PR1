//main program, system initialization and main loop

#include <stdio.h>
#include <stdlib.h>
#include <p30fxxxx.h>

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

void initAll()
{
    initUART1();
    GLCD_LcdInit();
    LDR_Init();
    //buzzer nema init
    MQ3_Init();
    //ConfigureTSPins();  prebaci _ADCInterrupt iz mq3 i odavde u adc biblioteku
    
    touchInit();
    servoInit();

    pirInit();
}

int main(int argc, char** argv)
{
    initAll();

    while (1)
    {
    }

    return (EXIT_SUCCESS);
}