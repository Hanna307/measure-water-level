#ifndef RAIN_SENSOR_H
#define RAIN_SENSOR_H

#include <Arduino.h>

void initRainSensor();
int readRainSensor();
bool isRaining();
bool isFirstRainDetected();
#endif