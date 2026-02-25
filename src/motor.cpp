#include "motor.h"
#include "config.h"
#include "encoder.h"

void motorInit() {
    pinMode(R_EN_PIN, OUTPUT);
    pinMode(L_EN_PIN, OUTPUT);
    digitalWrite(R_EN_PIN, HIGH);
    digitalWrite(L_EN_PIN, HIGH);

    ledcSetup(RPWM_CH, PWM_FREQ, PWM_BITS);
    ledcSetup(LPWM_CH, PWM_FREQ, PWM_BITS);
    ledcAttachPin(RPWM_PIN, RPWM_CH);
    ledcAttachPin(LPWM_PIN, LPWM_CH);

    motorStop();
}

void motorSetSpeed(int speed) {
    speed = constrain(speed, MOTOR_MIN_SPEED, MOTOR_MAX_SPEED);

    if (speed > 0) {              // CUỘN DÂY
        encoderSetDirection(-1);
        ledcWrite(RPWM_CH, speed);
        ledcWrite(LPWM_CH, 0);
    }
    else if (speed < 0) {         // THẢ DÂY
        encoderSetDirection(+1);
        ledcWrite(RPWM_CH, 0);
        ledcWrite(LPWM_CH, -speed);
    }
    else {
        motorStop();
    }
}

void motorStop() {
    encoderSetDirection(0);
    ledcWrite(RPWM_CH, 0);
    ledcWrite(LPWM_CH, 0);
}