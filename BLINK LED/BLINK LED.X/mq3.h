//mq3 gas sensor driver

#ifndef MQ3_H
#define MQ3_H

#include <stdint.h>

void mq3_init(void);
uint16_t mq3_read(void);

#endif
