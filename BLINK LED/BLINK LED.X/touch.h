//glcd touch screen driver

#ifndef TOUCH_H
#define TOUCH_H

#include <stdint.h>

void touchInit(void);
uint8_t touchRead(uint16_t *x, uint16_t *y);

#endif
