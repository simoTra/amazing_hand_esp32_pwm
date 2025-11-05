#include "StateManager.h"

StateManager::StateManager()
    : currentMode(MODE_NORMAL),
      lastActivityTime(0) {
}

void StateManager::setMode(OperatingMode mode) {
    if (currentMode != mode) {
        currentMode = mode;
        Serial.println(mode);
        resetIdleTimer();
    }
}

void StateManager::updateActivity() {
    lastActivityTime = millis();
}

bool StateManager::isIdleTimeout() const {
    if (currentMode != MODE_NORMAL) {
        return false;
    }

    return (millis() - lastActivityTime) >= Config::IDLE_TIMEOUT;
}

unsigned long StateManager::getTimeSinceActivity() const {
    return millis() - lastActivityTime;
}

void StateManager::resetIdleTimer() {
    lastActivityTime = millis();
}
