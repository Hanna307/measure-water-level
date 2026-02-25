#include "encoder.h"
#include "config.h"

volatile long encoderCount = 0;
volatile int encoderDir = 0; //Hướng đếm (+1 / -1 / 0)

void IRAM_ATTR encoderISR() {
    encoderCount += encoderDir;
}

void initEncoder() {
    pinMode(ENC_A_PIN, INPUT);
    attachInterrupt(digitalPinToInterrupt(ENC_A_PIN),
                    encoderISR,
                    RISING);
}

void encoderSetDirection(int dir) {
    encoderDir = dir;
}

long getEncoderCount() {
    return encoderCount;
}

void resetEncoder() {
    encoderCount = 0;
}

float getWireLengthCm() {
    return encoderCount / PULSES_PER_CM;
}

float getWireLengthMeter() {
    return encoderCount / PULSES_PER_METER;
}