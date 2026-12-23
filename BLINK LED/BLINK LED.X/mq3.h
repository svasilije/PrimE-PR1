#ifndef MQ3_H
#define MQ3_H

/* MQ3 senzor alkohola na RB10 (AN10).
 * Upisati svoje izmjerene vrijednosti (procitati ih sa MQ3_GetRaw): */
#define MQ3_VAZDUH  850L    /* sirova vrijednost na cistom vazduhu */
#define MQ3_MARKER  2300L   /* sirova vrijednost uz marker */

/* RB10 kao analogni ulaz. Pozvati prije ukljucenja ADON */
void MQ3_Init(void);

/* Poziva se iz _ADCInterrupt u adc.c */
void MQ3_ADC_Update(unsigned int vrijednost);

/* Sirova vrijednost AD konverzije (0-4095) */
unsigned int MQ3_GetRaw(void);

/* Preracunata vrijednost: vazduh oko 2000, marker oko 4000 */
unsigned int MQ3_GetValue(void);

#endif