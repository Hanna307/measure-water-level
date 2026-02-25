#include "pid.h"
#include "config.h"
#include "encoder.h"
#include "motor.h"

static bool pidEnabled = false;
static long targetCount = 0;

static double Kp = 1.5;
static double Ki = 0.0001;
static double Kd = 0.05;

static double lastError = 0;
static double integral = 0;
static unsigned long lastTime = 0;

void pidInit() {
    pidEnabled = false;
    lastTime = millis();
}

void pidEnable(bool en) {
    pidEnabled = en;
    if (!en) {
        integral = 0;
        lastError = 0;
    }
}

void pidSetTarget(long target) {
    targetCount = target;
}

long pidGetTarget() {
    return targetCount;
}

void pidUpdate() {
    if (!pidEnabled) return;

    unsigned long now = millis();
    double dt = (now - lastTime) / 1000.0;
    if (dt <= 0) return;

    long current = getEncoderCount();
    double error = targetCount - current;

    integral += error * dt;
    integral = constrain(integral, -1000, 1000);

    double derivative = (error - lastError) / dt;
    double output = Kp * error + Ki * integral + Kd * derivative;

    output = constrain(output, MOTOR_MIN_SPEED, MOTOR_MAX_SPEED);
    motorSetSpeed((int)output);

    lastError = error;
    lastTime = now;
}