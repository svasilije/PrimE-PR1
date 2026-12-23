#include <p30fxxxx.h>
#include "timer.h"
#include "touch.h"

#define TMR1_period 3000
//  Fosc = 3.33MHz
// 1/Fosc = 0.33us !!!, 0.33us * 3000 = 1ms

#define TMR2_period 3000 // 1ms kao T1, takt za touch panel

#define TMR3_period 3000


void Init_T1(void)
{
    TMR1 = 0;
    PR1 = TMR1_period;

    T1CONbits.TCS = 0; // 0 = Internal clock (FOSC/4)
    //IPC1bits.T1IP = 3; // T1 interrupt priority (0-7)
    //SRbits.IPL = 3; // CPU interrupt priority is 3(11)
    IFS0bits.T1IF = 0; // clear interrupt flag
    IEC0bits.T1IE = 1; // enable interrupt

    // T1CONbits.TON = 1; // T1 on
}

void Init_T3(void)
{
    TMR3 = 0;
    PR3 = TMR3_period;

    T3CONbits.TCS = 0; // 0 = Internal clock (FOSC/4)
    //IPC1bits.T3IP = 3; // T3 interrupt priority (0-7)
    //SRbits.IPL = 3; // CPU interrupt priority is 3(11)
    IFS0bits.T3IF = 0; // clear interrupt flag
    IEC0bits.T3IE = 1; // enable interrupt

    // T3CONbits.TON = 1; // T3 on
}

// Timer2: takt za touch panel. Ukljucuje se odmah, za razliku od T1 i T3.
void Init_T2(void)
{
    T2CONbits.TON = 0;
    T2CONbits.T32 = 0; // T2 i T3 rade kao dva odvojena 16-bitna tajmera (T3 = buzzer)
    T2CONbits.TCS = 0; // 0 = Internal clock (FOSC/4)
    T2CONbits.TGATE = 0;
    T2CONbits.TCKPS = 0; // preskaler 1:1

    TMR2 = 0;
    PR2 = TMR2_period;

    IFS0bits.T2IF = 0; // clear interrupt flag
    IEC0bits.T2IE = 1; // enable interrupt

    T2CONbits.TON = 1; // T2 on
}

void __attribute__((__interrupt__, no_auto_psv)) _T2Interrupt(void)
{
    IFS0bits.T2IF = 0;
    Touch_Tick();
}