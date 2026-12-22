#ifndef ADC_H
#define ADC_H

void ConfigureADCPins(void);
void ADCinit(void);

extern volatile unsigned int adc_ldr_raw;

#endif /* ADC_H */
