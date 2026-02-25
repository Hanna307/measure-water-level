#ifndef PID_H
#define PID_H

void pidInit();
void pidUpdate();

void pidSetTarget(long target);
void pidEnable(bool en);
long pidGetTarget();

#endif
