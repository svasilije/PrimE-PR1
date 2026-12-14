//pir motion sensor driver

#ifndef PIR_H
#define PIR_H

#include <stdint.h>

void pir_init(void);
uint8_t pir_motion_detected(void);

#endif
