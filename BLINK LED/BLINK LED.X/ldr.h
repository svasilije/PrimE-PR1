#ifndef LDR_H
#define LDR_H

#include <p30fxxxx.h>

/*dflt thresholds*/
#define LDR_DARK_THRESHOLD    1800U
#define LDR_BRIGHT_THRESHOLD  2100U

void LDR_Init(void);
unsigned int LDR_ReadRaw(void);


unsigned char LDR_IsDark(void);
void LDR_UpdateFromADC(unsigned int adc_value);

#endif /* LDR_H */
