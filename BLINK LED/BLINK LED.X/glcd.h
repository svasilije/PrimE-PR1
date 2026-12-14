//graphic lcd driver

#ifndef GLCD_H
#define GLCD_H

#include <stdint.h>

void glcd_init(void);
void glcd_clear(void);
void glcd_write_text(uint8_t x, uint8_t y, const char *text);

#endif
