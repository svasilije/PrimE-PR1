//pir motion sensor driver

#ifndef PIR_H
#define PIR_H

#include <stdint.h>

void pirInit(void);
uint8_t pirMotionDetected(void);

#endif
