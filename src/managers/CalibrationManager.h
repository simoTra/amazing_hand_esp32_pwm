#ifndef CALIBRATION_MANAGER_H
#define CALIBRATION_MANAGER_H

#include <Arduino.h>
#include "../controllers/ServoController.h"
#include "../controllers/FingerController.h"
#include "../config/Config.h"
#include "EEPROMManager.h"

class CalibrationManager {
public:
    CalibrationManager(ServoController& servoController, FingerController& fingerController, EEPROMManager& eepromManager);

    void enterCalibrationMode();
    void exitCalibrationMode();
    bool isCalibrating() const { return calibrating; }
    bool processCommand(const String& command);
    void update();

private:
    ServoController& servoController;
    FingerController& fingerController;
    EEPROMManager& eepromManager;

    bool calibrating;
    uint16_t tempMiddlePositions[Config::NUM_SERVOS];
    unsigned long lastUpdateTime;

    void saveCalibration();
    void showHelp() const;
    void showValues() const;
    void runTest();
    void adjustServo(uint8_t servoNum, int16_t increment);
};

#endif
