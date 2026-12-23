#ifndef LDR_H
#define LDR_H

#include <p30fxxxx.h>

/* Default 12-bit thresholds (0..4095) with hysteresis; calibrate for your resistor */
#define LDR_DARK_THRESHOLD    1800U
#define LDR_BRIGHT_THRESHOLD  2100U

void LDR_Init(void);
unsigned int LDR_ReadRaw(void);


unsigned char LDR_IsDark(void);
void LDR_UpdateFromADC(unsigned int adc_value);

#endif /* LDR_H */
