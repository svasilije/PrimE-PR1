#ifndef PIR_H
#define PIR_H

void PIR_Init(void);
int PIR_Motion(void);         /* 1 while RB0 is HIGH, 0 otherwise */
int PIR_MotionStarted(void);  /* 1 once on LOW -> HIGH, 0 otherwise */
unsigned int getPirRaw(void); /* 0 or 1 digital state of RB0 */

#endif
