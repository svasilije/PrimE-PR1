#ifndef UART_H
#define UART_H

#include <p30fxxxx.h>

extern volatile unsigned char tempRX;

void initUART1(void);
void WriteUART1(unsigned int data);
void RS232_putst(register const char *str);

#endif /* UART_H */
