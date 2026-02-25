#include "rain_sensor.h"
#include "config.h"

static bool firstRainDetected = false;

void initRainSensor() {
    pinMode(RAIN_POWER_PIN, OUTPUT);
    digitalWrite(RAIN_POWER_PIN, LOW);

    analogSetAttenuation(ADC_11db);
}

int readRainSensor() {
    digitalWrite(RAIN_POWER_PIN, HIGH);
    delay(10);

    const int samples = 5;
    long sum = 0;
    for (int i = 0; i < samples; i++) {
        sum += analogRead(RAIN_SENSOR_PIN);
        delay(1);
    }

    digitalWrite(RAIN_POWER_PIN, LOW);
    return sum / samples;
}

bool isRaining() {
    int value = readRainSensor();
    return (value < RAIN_THRESHOLD);
}

bool isFirstRainDetected() {
    if (!firstRainDetected && isRaining()) {
        firstRainDetected = true;
        return true;
    }
    return false;
}