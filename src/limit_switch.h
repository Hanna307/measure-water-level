#ifndef LIMIT_SWITCH_H
#define LIMIT_SWITCH_H

#include <Arduino.h>

void initLimitSwitch();
bool isWireSlack();   // true = dây trùng

#endif