#ifndef TOUCH_H
#define TOUCH_H

#include <p30fxxxx.h>

#define DRIVE_A PORTCbits.RC13
#define DRIVE_B PORTCbits.RC14

#define AD_Xmin 220U
#define AD_Xmax 3642U
#define AD_Ymin 520U
#define AD_Ymax 3450U

extern unsigned int X, Y, x_vrednost, y_vrednost;
extern volatile unsigned int sirovi0, sirovi1;
extern volatile unsigned int temp0, temp1;

void ConfigureTSPins(void);
void touchInit(void);
void Touch_Delay(unsigned int N);
void Touch_ADC_Update(unsigned int ch0, unsigned int ch1);
void Touch_Panel(void);

#endif /* TOUCH_H */
