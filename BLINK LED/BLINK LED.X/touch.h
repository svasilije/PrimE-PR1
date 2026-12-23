#ifndef TOUCH_H
#define TOUCH_H

#include <p30fxxxx.h>

/* Touch panel preko GLCD-a: DRIVE A = RC13, DRIVE B = RC14, citanje AN8 (X) i AN9 (Y).
   Ne zavisi od glcd.c i ne koristi nijedan pin displeja. */

/*------------------------------ touch: podesavanje ----------------------------*/
#define TOUCH_DRIVE_A		LATCbits.LATC13
#define TOUCH_DRIVE_B		LATCbits.LATC14
#define TOUCH_DRIVE_A_TRIS	TRISCbits.TRISC13
#define TOUCH_DRIVE_B_TRIS	TRISCbits.TRISC14

/* Kalibracija: sirove ADC vrednosti (0-4095) na ivicama ekrana.
   Procitati ih sa Touch_GetRaw() i upisati ovde. */
#define TOUCH_X_MIN	161
#define TOUCH_X_MAX	3688
#define TOUCH_Y_MIN	500
#define TOUCH_Y_MAX	3588
#define TOUCH_OKRENI_X	0	/* 1 = zameni levo i desno */
#define TOUCH_OKRENI_Y	1	/* 1 = zameni gore i dole (0 je gornja ivica) */

#define TOUCH_PRAG	100	/* ispod ovoga nema dodira */
#define TOUCH_RAZLIKA	150	/* najveca razlika dva uzastopna merenja */
#define TOUCH_SMIRENJE	5	/* broj T2 prekida posle promene ose */

/*------------------------------ touch -----------------------------------------*/
void Touch_Init(void);
void Touch_ADC_Update(unsigned int an8, unsigned int an9);	/* iz ADC prekida */
void Touch_Tick(void);						/* iz T2 prekida  */
/* 1 dok je ekran pritisnut; x 0-127, y 0-63 */
unsigned char Touch_Read(unsigned char *x, unsigned char *y);
/* 1 samo jednom po dodiru (za dugmad) */
unsigned char Touch_Click(unsigned char *x, unsigned char *y);
unsigned char Touch_InRect(unsigned char x, unsigned char y,
	unsigned char x1, unsigned char y1, unsigned char x2, unsigned char y2);
void Touch_GetRaw(unsigned int *x, unsigned int *y);		/* za kalibraciju */

#endif /* TOUCH_H */