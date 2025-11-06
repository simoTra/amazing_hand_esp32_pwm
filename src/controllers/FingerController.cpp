#include "FingerController.h"

FingerController::FingerController(ServoController& servoController)
    : servoController(servoController),
      waveState(WAVE_IDLE),
      waveInProgress(false),
      waveCount(0),
      waveTimer(0),
      waveDirection(true) {
}

bool FingerController::openFinger(uint8_t fingerIndex) {
    if (!Config::isValidFingerIndex(fingerIndex)) {
        Serial.print("ERROR: Invalid finger index: ");
        Serial.println(fingerIndex);
        return false;
    }

    uint8_t servo1Channel = Config::getServo1Channel(fingerIndex);
    uint8_t servo2Channel = Config::getServo2Channel(fingerIndex);

    uint16_t middle1 = servoController.getMiddlePosition(servo1Channel);
    uint16_t middle2 = servoController.getMiddlePosition(servo2Channel);

    servoController.setPosition(servo1Channel, middle1 + Config::FINGER_OPEN_OFFSET);
    servoController.setPosition(servo2Channel, middle2 - Config::FINGER_OPEN_OFFSET);

    Serial.print("Opening finger ");
    Serial.println(fingerIndex + 1);

    return true;
}

bool FingerController::closeFinger(uint8_t fingerIndex) {
    if (!Config::isValidFingerIndex(fingerIndex)) {
        Serial.print("ERROR: Invalid finger index: ");
        Serial.println(fingerIndex);
        return false;
    }

    uint8_t servo1Channel = Config::getServo1Channel(fingerIndex);
    uint8_t servo2Channel = Config::getServo2Channel(fingerIndex);

    uint16_t middle1 = servoController.getMiddlePosition(servo1Channel);
    uint16_t middle2 = servoController.getMiddlePosition(servo2Channel);

    servoController.setPosition(servo1Channel, middle1 - Config::FINGER_OPEN_OFFSET);
    servoController.setPosition(servo2Channel, middle2 + Config::FINGER_OPEN_OFFSET);

    Serial.print("Closing finger ");
    Serial.println(fingerIndex + 1);

    return true;
}

void FingerController::openAllFingers() {
    Serial.println("Opening all fingers");
    for (uint8_t i = 0; i < Config::NUM_FINGERS; i++) {
        openFinger(i);
    }
}

void FingerController::closeAllFingers() {
    Serial.println("Closing all fingers");
    for (uint8_t i = 0; i < Config::NUM_FINGERS; i++) {
        closeFinger(i);
    }
}

void FingerController::centerAllFingers() {
    Serial.println("Centering all fingers");
    servoController.centerAllServos();
}

void FingerController::startWaveGesture() {
    Serial.println("Starting hand wave gesture");
    waveState = WAVE_OPENING;
    waveInProgress = true;
    waveCount = 0;
    waveTimer = millis();
    waveDirection = true;
}

bool FingerController::updateWaveGesture() {
    if (!waveInProgress) {
        return true; // Already complete
    }

    unsigned long currentTime = millis();

    switch (waveState) {
        case WAVE_OPENING:
            openAllFingers();
            waveTimer = currentTime;
            waveState = WAVE_WAVING;
            break;

        case WAVE_WAVING:
            if (currentTime - waveTimer >= Config::WAVE_DELAY) {
                if (waveDirection) {
                    // Wave up
                    setWavePosition(Config::WAVE_OFFSET);
                    waveDirection = false;
                } else {
                    // Wave down
                    setWavePosition(-Config::WAVE_OFFSET);
                    waveDirection = true;
                    waveCount++;

                    // Check if we've completed 3 waves
                    if (waveCount >= 3) {
                        waveState = WAVE_CENTERING;
                    }
                }
                waveTimer = currentTime;
            }
            break;

        case WAVE_CENTERING:
            if (currentTime - waveTimer >= Config::WAVE_DELAY) {
                centerAllFingers();
                waveTimer = currentTime;
                waveState = WAVE_IDLE;
                waveInProgress = false;
                Serial.println("Wave gesture complete");
                return true; // Complete
            }
            break;

        case WAVE_IDLE:
        default:
            waveInProgress = false;
            return true;
    }

    return false; // Still in progress
}

void FingerController::setWavePosition(int16_t offset) {
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i += 2) {
        uint16_t middle1 = servoController.getMiddlePosition(i);
        uint16_t middle2 = servoController.getMiddlePosition(i + 1);

        servoController.setPosition(i, middle1 + offset);
        servoController.setPosition(i + 1, middle2 + offset);
    }
}

void FingerController::middleFinger(){
    closeAllFingers();
    openFinger(1);
}

void FingerController::rockAndRoll(){
    openAllFingers();
    closeFinger(1);
}