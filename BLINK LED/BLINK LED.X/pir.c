#include <p30fxxxx.h>
#include "pir.h"
 
void PIR_Init(void)
{
    //ADPCFGbits.PCFG0 = 1;  // RB0 digitalni pin
    TRISDbits.TRISD2 = 1;  // RB0 ulaz
}
 
unsigned int getPirRaw(void)
{
    return PORTDbits.RD2;
}
 
int PIR_Motion(void)
{
    return PORTDbits.RD2;
}
 
int PIR_MotionStarted(void)
{
    static int previous = 0;
    int current;
 
    current = PIR_Motion();
 
    if (current == 1 && previous == 0)
    {
        previous = current;
        return 1;
    }
 
    previous = current;
    return 0;
}
