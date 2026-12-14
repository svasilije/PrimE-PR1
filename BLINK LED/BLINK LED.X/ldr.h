//photoresistor driver

#ifndef LDR_H
#define LDR_H

#include <stdint.h>

void ldr_init(void);
uint16_t ldr_read(void);

#endif
