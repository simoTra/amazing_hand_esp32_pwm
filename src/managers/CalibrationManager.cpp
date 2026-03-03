#include "CalibrationManager.h"

CalibrationManager::CalibrationManager(ServoController& servoController,
                                       FingerController& fingerController,
                                       EEPROMManager& eepromManager)
    : servoController(servoController),
      fingerController(fingerController),
      eepromManager(eepromManager),
      calibrating(false),
      lastUpdateTime(0) {
    // Initialize temp positions
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        tempMiddlePositions[i] = Config::SERVO_DEFAULT_MIDDLE;
    }
}

void CalibrationManager::enterCalibrationMode() {
    Serial.println("\n=== SERVO CALIBRATION MODE ===");
    calibrating = true;
    lastUpdateTime = millis();

    // Copy current middle positions to temp array
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        tempMiddlePositions[i] = servoController.getMiddlePosition(i);
    }

    servoController.centerAllServos();

    showHelp();
    showValues();
}

void CalibrationManager::exitCalibrationMode() {
    if (!calibrating) {
        return;
    }

    Serial.println("Exiting calibration mode without saving");
    servoController.centerAllServos();

    calibrating = false;
}

void CalibrationManager::showHelp() const {
    Serial.println("\nCommands:");
    Serial.println("  0+ / 0- : Adjust servo 0 (+/- 5 PWM)");
    Serial.println("  1+ / 1- : Adjust servo 1 (+/- 5 PWM)");
    Serial.println("  ... (0-7 for all 8 servos)");
    Serial.println("  test    : Test all finger movements");
    Serial.println("  save    : Save and exit calibration");
    Serial.println("  exit    : Exit without saving");
}

void CalibrationManager::showValues() const {
    Serial.println("\nCurrent calibration values:");
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        Serial.print("  Servo ");
        Serial.print(i);
        Serial.print(" middle: ");
        Serial.println(tempMiddlePositions[i]);
    }
    Serial.println();
}

bool CalibrationManager::processCommand(const String& command) {
    if (!calibrating) {
        return false;
    }

    String cmd = command;
    cmd.trim();
    cmd.toLowerCase();

    if (cmd.length() == 2 && (cmd.charAt(1) == '+' || cmd.charAt(1) == '-')) {
        uint8_t servoNum = cmd.charAt(0) - '0';
        if (Config::isValidServoChannel(servoNum)) {
            int16_t increment = (cmd.charAt(1) == '+') ? Config::CALIBRATION_STEP : -Config::CALIBRATION_STEP;
            adjustServo(servoNum, increment);
            return true;
        } else {
            Serial.println("ERROR: Invalid servo number");
            return false;
        }
    }
    else if (cmd == "test") {
        runTest();
        return true;
    }
    else if (cmd == "save") {
        saveCalibration();
        calibrating = false;
        return true;
    }
    else if (cmd == "exit") {
        exitCalibrationMode();
        return true;
    }
    else if (cmd == "help") {
        showHelp();
        return true;
    }
    else {
        Serial.print("Unknown calibration command: ");
        Serial.println(cmd);
        return false;
    }
}

void CalibrationManager::update() {
    if (!calibrating) {
        return;
    }

    unsigned long currentTime = millis();
    if (currentTime - lastUpdateTime >= 5000) {  
        lastUpdateTime = currentTime;
    }
}

void CalibrationManager::adjustServo(uint8_t servoNum, int16_t increment) {
    tempMiddlePositions[servoNum] += increment;

    tempMiddlePositions[servoNum] = constrain(
        tempMiddlePositions[servoNum],
        Config::SERVO_MIN_PWM,
        Config::SERVO_MAX_PWM
    );

    servoController.setPosition(servoNum, tempMiddlePositions[servoNum]);

    Serial.print("Servo ");
    Serial.print(servoNum);
    Serial.print(": ");
    Serial.println(tempMiddlePositions[servoNum]);
}

void CalibrationManager::runTest() {
    Serial.println("Testing all finger movements...");

    for (uint8_t finger = 0; finger < Config::NUM_FINGERS; finger++) {
        Serial.print("Testing finger ");
        Serial.println(finger + 1);

        fingerController.openFinger(finger);
        vTaskDelay(300);
        fingerController.closeFinger(finger);
        vTaskDelay(300);
    }

    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        servoController.setPosition(i, tempMiddlePositions[i]);
    }

    Serial.println("Test complete - back to middle positions");
}

void CalibrationManager::saveCalibration() {
    Serial.println("\nSaving calibration...");

    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        servoController.setMiddlePosition(i, tempMiddlePositions[i]);
    }
    showValues();

    if (eepromManager.saveCalibration(tempMiddlePositions)) {
        Serial.println("Calibration persisted to EEPROM - will survive restarts!");
    } else {
        Serial.println("WARNING: Failed to save to EEPROM - calibration will be lost on restart");
    }
}
