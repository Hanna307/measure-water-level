#include "fsm.h"
#include "encoder.h"
#include "limit_switch.h"
#include "rain_sensor.h"
#include "pid.h"
#include "motor.h"
#include "config.h"
#include <Arduino.h>

enum FSMState {
    FSM_WAIT_RAIN,
    FSM_RELEASE_UNTIL_SLACK,
    FSM_COIL_TO_TIGHT,
    FSM_CHECK_LENGTH,
    FSM_WAIT_10_MIN,
    FSM_WAIT_120_MIN,
    FSM_PULL_ALL
};

static FSMState state;
static FSMState lastState = (FSMState)-1;
static unsigned long stateStartTime;

void fsmInit() {
    state = FSM_WAIT_RAIN;
}

// Hàm debug tên state
static void printState(FSMState s) {
    const char* names[] = {
        "WAIT_RAIN",
        "RELEASE_UNTIL_SLACK",
        "COIL_TO_TIGHT",
        "CHECK_LENGTH",
        "WAIT_10_MIN",
        "WAIT_120_MIN",
        "PULL_ALL"
    };
    Serial.print("[FSM] STATE=");
    Serial.println(names[(int)s]);
}

void fsmUpdate() {
    if (state != lastState) {
        printState(state);
        lastState = state;
    }

    switch (state) {

        case FSM_WAIT_RAIN:
            motorStop();
            if (isFirstRainDetected()) {
                state = FSM_RELEASE_UNTIL_SLACK;
            }
            break;

        case FSM_RELEASE_UNTIL_SLACK:
            motorSetSpeed(-80);  // Tha dây -> len tang
            if (isWireSlack()) {
                motorStop();
                pidSetTarget(getEncoderCount() + PULSES_PER_CM * 20);
                pidEnable(true);
                state = FSM_COIL_TO_TIGHT;
            }
            break;

        case FSM_COIL_TO_TIGHT:
            // Cuon cho den khi dây cang
            if (!isWireSlack()) {
                pidEnable(false);
                motorStop();
        
                state = FSM_CHECK_LENGTH;
            }
            break;

        case FSM_CHECK_LENGTH:
            stateStartTime = millis();
            if (getWireLengthCm() > WIRE_LONG_THRESHOLD) {
                state = FSM_WAIT_120_MIN;
            } else {
                state = FSM_WAIT_10_MIN;
            }
            break;

        case FSM_WAIT_10_MIN:
            if (isWireSlack()) {
                pidSetTarget(getEncoderCount() + PULSES_PER_CM * 20);
                pidEnable(true);
                state = FSM_COIL_TO_TIGHT;
            } else if (millis() - stateStartTime >= TEN_MINUTES_MS) {
                state = FSM_RELEASE_UNTIL_SLACK;
            }
            break;

        case FSM_WAIT_120_MIN:
            if (isWireSlack()) {
                pidSetTarget(getEncoderCount() + PULSES_PER_CM * 20);
                pidEnable(true);
                state = FSM_COIL_TO_TIGHT;
            } else if (millis() - stateStartTime >= TWO_HOURS_MS) {
                state = FSM_PULL_ALL;
            }
            break;

        case FSM_PULL_ALL:
    // Cuon toàn bo dây ve 0
    if (getEncoderCount() <= 0) {
        motorStop();          // Dung motor
        resetEncoder();       // Ðam bao encoder = 0
        pidEnable(false);    
        state = FSM_WAIT_RAIN; 
    } else {
        motorSetSpeed(120);  
    }
    break;

    }
}
