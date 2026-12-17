#include "uart.h"

volatile unsigned char tempRX;

void initUART1(void)
{
    U1BRG = 0x0040;             // Baudrate 9600 za Fosc=10MHz, PLL4
    U1MODEbits.ALTIO = 1;       // Alternativni pinovi za komunikaciju
    IEC0bits.U1RXIE = 1;        // Omogucavamo RX1 interrupt
    U1STA &= 0xfffc;
    U1MODEbits.UARTEN = 1;      // Ukljucujemo UART1 modul
    U1STAbits.UTXEN = 1;        // Ukljucujemo predaju (TX)
}

void __attribute__((__interrupt__, no_auto_psv)) _U1RXInterrupt(void) 
{
    IFS0bits.U1RXIF = 0;        // Brisanje flega prekida
    tempRX = U1RXREG;           // Citanje primljenog podatka
}

void WriteUART1(unsigned int data)
{
    while(!U1STAbits.TRMT);     // Cekaj dok se prenos ne zavrsi

    if(U1MODEbits.PDSEL == 3)
        U1TXREG = data;
    else
        U1TXREG = data & 0xFF;
}

void RS232_putst(register const char *str)
{
    while((*str) != 0)
    {
        WriteUART1(*str);
        if(*str == 13) WriteUART1(10);
        if(*str == 10) WriteUART1(13);
        str++;
    }
}
