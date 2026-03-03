#include "CommandHandler.h"

CommandHandler::CommandHandler(FingerController &fingerController,
                               StateManager &stateManager,
                               CalibrationManager &calibrationManager)
    : fingerController(fingerController),
      stateManager(stateManager),
      calibrationManager(calibrationManager)
{
}

bool CommandHandler::processCommand(const String &command)
{
    String cmd = command;
    cmd.trim();

    if (cmd.isEmpty())
    {
        return false;
    }

    if (stateManager.isCalibrationMode())
    {
        return calibrationManager.processCommand(cmd);
    }
    else
    {
        return processNormalCommand(cmd);
    }
}

bool CommandHandler::processNormalCommand(const String &command)
{
    String cmd = command;
    cmd.toLowerCase();

    if (cmd == "cal" || cmd == "calibrate")
    {
        stateManager.setMode(StateManager::MODE_CALIBRATION);
        calibrationManager.enterCalibrationMode();
        return true;
    }
    else if (cmd == "play")
    {
        stateManager.setMode(StateManager::MODE_DEMO);
        fingerController.startDemo();
        Serial.println("Entering continuous demo mode");
        Serial.println("Send 'stop' command to exit");
        return true;
    }
    else if (cmd == "stop")
    {
        if (stateManager.isDemoMode())
        {
            stateManager.setMode(StateManager::MODE_NORMAL);
            fingerController.centerAllFingers();
            Serial.println("Demo mode stopped");
            return true;
        }
        else
        {
            Serial.println("Not in demo mode");
            return false;
        }
    }
    else if (cmd == "open")
    {
        fingerController.openAllFingers();
        return true;
    }
    else if (cmd == "close")
    {
        fingerController.closeAllFingers();
        return true;
    }
    else if (cmd == "center" || cmd == "middle")
    {
        fingerController.centerAllFingers();
        return true;
    }
    else if (cmd == "wave")
    {
        fingerController.startWaveGesture();
        return true;
    }
    else if (cmd == "middlefinger")
    {
        fingerController.middleFinger();
        return true;
    }
    else if (cmd == "rockandroll")
    {
        fingerController.rockAndRoll();
        return true;
    }
    else if (cmd == "help" || cmd == "?")
    {
        showHelp();
        return true;
    }
    else if (cmd.startsWith("finger"))
    {
        return processFingerCommand(cmd);
    }
    else
    {
        Serial.print("Unknown command: ");
        Serial.println(command);
        Serial.println("Type 'help' for available commands");
        return false;
    }
}

bool CommandHandler::processFingerCommand(const String &command)
{
    if (command.length() < 7)
    {
        Serial.println("ERROR: Invalid finger command format");
        Serial.println("Usage: finger1-4 open/close");
        return false;
    }

    char fingerChar = command.charAt(6);
    if (fingerChar < '1' || fingerChar > '4')
    {
        Serial.println("ERROR: Invalid finger number (use 1-4)");
        return false;
    }

    uint8_t fingerIndex = fingerChar - '1'; // Gli indici sono da 0-3 per il controller

    if (command.endsWith("open"))
    {
        fingerController.openFinger(fingerIndex);
        return true;
    }
    else if (command.endsWith("close"))
    {
        fingerController.closeFinger(fingerIndex);
        return true;
    }
    else
    {
        Serial.println("ERROR: Invalid finger action (use 'open' or 'close')");
        return false;
    }
}

void CommandHandler::showHelp() const
{
    Serial.println("\n=== ESP32 Hand Controller Commands ===");
    Serial.println("\nFinger Control:");
    Serial.println("  finger1-4 open   - Open specific finger");
    Serial.println("  finger1-4 close  - Close specific finger");
    Serial.println("  open             - Open all fingers");
    Serial.println("  close            - Close all fingers");
    Serial.println("  center           - Move all fingers to middle position");
    Serial.println("\nGestures:");
    Serial.println("  wave             - Perform one wave cycle");
    Serial.println("  middlefinger     - Middle finger gesture");
    Serial.println("  rockandroll      - Rock and roll gesture");
    Serial.println("  play             - Start demo mode (5x wave, middle finger, rock and roll)");
    Serial.println("  stop             - Stop demo mode");
    Serial.println("\nCalibration:");
    Serial.println("  cal / calibrate  - Enter calibration mode");
    Serial.println("\nOther:");
    Serial.println("  help / ?         - Show this help message");
    Serial.println();
}
