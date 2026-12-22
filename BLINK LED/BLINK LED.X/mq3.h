#ifndef MQ3_H
#define MQ3_H

#include <p30fxxxx.h>

void MQ3_Init(void);
unsigned int MQ3_ReadRaw(void);
void MQ3_ADC_Update(unsigned int raw);


#endif
