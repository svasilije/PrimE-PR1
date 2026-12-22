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

void initAll(void)
{
    initUART1();
    ConfigureLCDPins();
    GLCD_LcdInit();

    ConfigureADCPins();
    ADCinit();
    ADCON1bits.ADON = 1; // Ukljucuje ADC tek na kraju, kad su svi pinovi i registri podeseni (pokrece ASAM skeniranje)


    LDR_Init();
    MQ3_Init();
    touchInit();
    servoInit();
    PIR_Init();
}

int main(int argc, char** argv)
{
    initAll();

    
    
    while (1)
    {
        Touch_Panel();
    
        buzz();
        
    }

    return (EXIT_SUCCESS);
}
