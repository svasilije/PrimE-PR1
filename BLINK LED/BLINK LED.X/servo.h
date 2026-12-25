// drajver za sg90 servo na rb11
#ifndef SERVO_H
#define SERVO_H

#include <stdint.h>

void servoInit(void);
void servoSetAngle(uint8_t angle);

#endif