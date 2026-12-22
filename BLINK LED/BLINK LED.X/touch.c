#include "touch.h"

unsigned int X = 0, Y = 0, x_vrednost = 0, y_vrednost = 0;
volatile unsigned int sirovi0 = 0, sirovi1 = 0;
volatile unsigned int temp0 = 0, temp1 = 0;

void touchInit(void)
{
    ConfigureTSPins();
}


void ConfigureTSPins(void)
{
    TRISCbits.TRISC13 = 0;
    TRISCbits.TRISC14 = 0;
}

void Touch_Delay(unsigned int N)
{
    unsigned int i;
    for (i = 0; i < N; i++);
}

void Touch_ADC_Update(unsigned int ch0, unsigned int ch1)
{
    sirovi0 = ch0;
    sirovi1 = ch1;
    temp0 = sirovi0;
    temp1 = sirovi1;
}

void Touch_Panel(void)
{
    /* Vode horizontalni tranzistori */
    DRIVE_A = 1;
    DRIVE_B = 0;
    LATCbits.LATC13 = 1;
    LATCbits.LATC14 = 0;

    Touch_Delay(500);
    x_vrednost = temp0;

    /* Vode vertikalni tranzistori */
    LATCbits.LATC13 = 0;
    LATCbits.LATC14 = 1;
    DRIVE_A = 0;
    DRIVE_B = 1;

    Touch_Delay(500);
    y_vrednost = temp1;

    /* Skaliranje X i Y koordinata na rezoluciju ekrana 128x64 */
    X = (x_vrednost - 161) * 0.03629;
    Y = (y_vrednost - 500) * 0.020725;
}
