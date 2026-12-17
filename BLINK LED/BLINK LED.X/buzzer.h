//piezo buzzer driver

#ifndef BUZZER_H
#define BUZZER_H

#include <stdint.h>

void buzzerInit(void);
void buzzerOn(void);
void buzzerOff(void);
void buzzerBeep(uint16_t ms);

#endif
