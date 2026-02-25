#include "config.h"
#include "encoder.h"
#include "motor.h"
#include "pid.h"
#include "limit_switch.h"
#include "rain_sensor.h"
#include "fsm.h"
#include <Arduino.h>

void setup() {
    Serial.begin(115200);
    Serial.println("=== START SYSTEM ===");

    initEncoder();
    motorInit();
    pidInit();
    initLimitSwitch();
    initRainSensor();
    fsmInit();
}

void loop() {
    pidUpdate();
    fsmUpdate();

    static unsigned long lastPrint = 0;
    if (millis() - lastPrint > 1000) {
        Serial.print("ENC=");
        Serial.print(getEncoderCount());
        Serial.print(" | LEN(cm)=");
        Serial.print(getWireLengthCm(), 2);
        Serial.print(" | SLACK=");
        Serial.print(isWireSlack());
        Serial.print(" | PID=");
        Serial.println(pidGetTarget());
        lastPrint = millis();
    }
}