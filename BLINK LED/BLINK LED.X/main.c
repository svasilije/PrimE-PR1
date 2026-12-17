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

void init_all()
{
    uart_init(9600);
    GLCD_LcdInit();
    touch_init();
    buzzer_init();
    servo_init();
    mq3_init();
    pir_init();
    ldr_init();
}

int main(int argc, char** argv)
{
    init_all();

    while (1)
    {
    }

    return (EXIT_SUCCESS);
}