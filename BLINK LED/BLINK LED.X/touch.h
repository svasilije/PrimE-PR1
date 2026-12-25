// draiver za touch panel
#ifndef TOUCH_H
#define TOUCH_H

#include <p30fxxxx.h>

extern unsigned int X, Y, x_vrednost, y_vrednost;

void touchInit(void);
void ConfigureTSPins(void);
void Touch_ADC_Update(unsigned int ch0, unsigned int ch1);
void Touch_Panel(void);

#endif