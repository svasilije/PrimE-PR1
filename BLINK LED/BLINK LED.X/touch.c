#include "touch.h"

unsigned int X = 0, Y = 0, x_vrednost = 0, y_vrednost = 0;
volatile unsigned int sirovi0 = 0, sirovi1 = 0;
volatile unsigned int temp0 = 0, temp1 = 0;

void ConfigureTSPins(void)
{
    /* ADPCFGbits.PCFG10 = 1; */
    /* ADPCFGbits.PCFG7 = digital; */
    /* TRISBbits.TRISB10 = 0; */
    TRISCbits.TRISC13 = 0;
    TRISCbits.TRISC14 = 0;
    /* LATCbits.LATC14 = 0; */
    /* LATCbits.LATC13 = 0; */
}

void Touch_Delay(unsigned int N)
{
    unsigned int i;
    for (i = 0; i < N; i++);
}

void Touch_Panel(void)
{
    /* Vode horizontalni tranzistori */
    DRIVE_A = 1;
    DRIVE_B = 0;
    LATCbits.LATC13 = 1;
    LATCbits.LATC14 = 0;

    Touch_Delay(500); /* Cekamo jedno vreme da se odradi AD konverzija */

    /* Ocitavamo X (temp0 je vrednost AD konvertora na BOTTOM pinu) */
    x_vrednost = temp0;

    /* Vode vertikalni tranzistori */
    LATCbits.LATC13 = 0;
    LATCbits.LATC14 = 1;
    DRIVE_A = 0;
    DRIVE_B = 1;

    Touch_Delay(500); /* Cekamo jedno vreme da se odradi AD konverzija */

    /* Ocitavamo Y (temp1 je vrednost AD konvertora na LEFT pinu) */
    y_vrednost = temp1;

    /* Skaliranje X i Y koordinata na rezoluciju ekrana 128x64 */
    X = (x_vrednost - 161) * 0.03629;
    Y = (y_vrednost - 500) * 0.020725;
}

void __attribute__((__interrupt__, no_auto_psv)) _ADCInterrupt(void)
{
    sirovi0 = ADCBUF0;
    sirovi1 = ADCBUF1;
    temp0 = sirovi0;
    temp1 = sirovi1;

    IFS0bits.ADIF = 0;
}
