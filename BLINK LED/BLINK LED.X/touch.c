#include "touch.h"

#define DRIVE_A LATCbits.LATC13
#define DRIVE_B LATCbits.LATC14
//rc13/rc14 napajaju panel a an8/an9 citaju

unsigned int X = 0, Y = 0, x_vrednost = 0, y_vrednost = 0;
static volatile unsigned int temp0 = 0, temp1 = 0;

static void Touch_Delay(unsigned int n)
{
    volatile unsigned int i;
    for (i = 0; i < n; i++);
}

void ConfigureTSPins(void)
{
    TRISCbits.TRISC13 = 0;
    TRISCbits.TRISC14 = 0;
}

void touchInit(void)
{
    ConfigureTSPins();
}

void Touch_ADC_Update(unsigned int ch0, unsigned int ch1)
{
    temp0 = ch0;
    temp1 = ch1;
}

void Touch_Panel(void)
{
    DRIVE_A = 1;
    DRIVE_B = 0;
    Touch_Delay(500);
    x_vrednost = temp0;

    DRIVE_A = 0;
    DRIVE_B = 1;
    Touch_Delay(500);
    y_vrednost = temp1;

    // skaliranje na 128x64, bez negativnih vrijednosti
    X = (x_vrednost > 161) ? (unsigned int)((x_vrednost - 161) * 0.03629) : 0;
    Y = (y_vrednost > 500) ? (unsigned int)((y_vrednost - 500) * 0.020725) : 0;
}