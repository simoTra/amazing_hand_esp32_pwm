#include "main.h"

ServoController servoController;
FingerController fingerController(servoController);
StateManager stateManager;
CalibrationManager calibrationManager(servoController, fingerController);
CommandHandler commandHandler(fingerController, stateManager, calibrationManager);

void setup() {
    Serial.begin(Config::SERIAL_BAUD_RATE);
    vTaskDelay(100);
    Serial.println("\n\n=== ESP32 Hand Controller Starting ===");

    if (!servoController.begin()) {
        Serial.println("ERROR: Failed to initialize servo controller!");
        while (true) {
            vTaskDelay(1000);
        }
    }

    Serial.println("Servo controller initialized");

    vTaskDelay(1000);

    Serial.println("=== System Ready ===");
    Serial.println("ESP32 Hand Controller - 4 Fingers, 8 Servos");
    Serial.println("Type 'help' for available commands\n");

    stateManager.resetIdleTimer();
}

void loop() {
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
