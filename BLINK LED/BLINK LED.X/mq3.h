//mq3 gas sensor driver

#ifndef MQ3_H
#define MQ3_H

#include <stdint.h>

void mq3Init(void);
uint16_t mq3Read(void);

#endif
