//photoresistor driver

#ifndef LDR_H
#define LDR_H

#include <stdint.h>

void ldrInit(void);
uint16_t ldrRead(void);

#endif
