#ifndef ENCODER_H
#define ENCODER_H

#include <Arduino.h>

void initEncoder(); //khởi tạo encoder
void encoderSetDirection(int dir);   // +1: thả | -1: cuộn | 0: dừng

long getEncoderCount(); //lấy số xung hiện tại
void resetEncoder(); //reset encoder về 0

float getWireLengthCm(); //đỔi xung sang chiều dài (cm)
float getWireLengthMeter(); //đổi xung sang chiều dài (mét)

#endif