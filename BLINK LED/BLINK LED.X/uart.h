//rs232 serial communication driver

#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(uint32_t baud);
void uart_write_char(char c);
void uart_write_string(const char *s);
char uart_read_char(void);

#endif
