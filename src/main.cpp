#include "main.h"

ServoController servoController;
FingerController fingerController(servoController);
StateManager stateManager;
EEPROMManager eepromManager;
CalibrationManager calibrationManager(servoController, fingerController, eepromManager);
CommandHandler commandHandler(fingerController, stateManager, calibrationManager);
WebServerManager webServerManager(commandHandler, stateManager);

void setup() {
    Serial.begin(Config::SERIAL_BAUD_RATE);
    vTaskDelay(100);
    Serial.println("\n\n=== ESP32 Hand Controller Starting ===");

    if (!eepromManager.begin()) {
        Serial.println("WARNING: EEPROM initialization failed - calibration will not persist");
    }

    if (!servoController.begin()) {
        Serial.println("ERROR: Failed to initialize servo controller!");
    }

    Serial.println("Servo controller initialized");

    uint16_t loadedPositions[Config::NUM_SERVOS];
    if (eepromManager.loadCalibration(loadedPositions)) {
        servoController.loadMiddlePositions(loadedPositions);
        Serial.println("Using saved calibration from EEPROM");
    } else {
        Serial.println("Using default calibration values");
    }

    vTaskDelay(1000);

    Serial.println("=== System Ready ===");
    Serial.println("ESP32 Hand Controller - 4 Fingers, 8 Servos");
    Serial.println("Type 'help' for available commands\n");

    if (!webServerManager.begin()) {
        Serial.println("WARNING: Web server failed to start - continuing without web interface");
    }
    Serial.println();

    stateManager.resetIdleTimer();
}

void loop() {
    webServerManager.loop();

    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        commandHandler.processCommand(command);
        stateManager.updateActivity();
    }

    switch (stateManager.getCurrentMode()) {
        case StateManager::MODE_NORMAL:
            if (stateManager.isIdleTimeout()) {
                Serial.println("\nIdle timeout - starting demo mode");
                Serial.println("Send any command or 'stop' to exit demo mode\n");
                stateManager.setMode(StateManager::MODE_DEMO);
                fingerController.startWaveGesture();
            }
            break;

        case StateManager::MODE_CALIBRATION:
            calibrationManager.update();
            if (!calibrationManager.isCalibrating()) {
                stateManager.setMode(StateManager::MODE_NORMAL);
            }
            break;

        case StateManager::MODE_DEMO:
            if (fingerController.updateWaveGesture()) {
                vTaskDelay(Config::MOVEMENT_DELAY);
                fingerController.startWaveGesture();
            }
            break;
    }

    vTaskDelay(10);
}
