#include "limit_switch.h"
#include "config.h"

void initLimitSwitch() {
    pinMode(LIMIT_SWITCH_PIN, INPUT_PULLUP);
}

bool isWireSlack() {
    static bool stable = false;
    static unsigned long lastChange = 0;

    bool current = (digitalRead(LIMIT_SWITCH_PIN) == LOW);

    if (current != stable) {
        lastChange = millis();
        stable = current;
    }

    if (millis() - lastChange > 20) {
        return current;
    }
    return stable;
}