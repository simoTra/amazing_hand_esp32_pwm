#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#include <Arduino.h>
#include "../controllers/FingerController.h"
#include "StateManager.h"
#include "CalibrationManager.h"

class CommandHandler {
public:
    CommandHandler(FingerController& fingerController,
                   StateManager& stateManager,
                   CalibrationManager& calibrationManager);

    bool processCommand(const String& command);
    void showHelp() const;

private:
    FingerController& fingerController;
    StateManager& stateManager;
    CalibrationManager& calibrationManager;

    bool processNormalCommand(const String& command);
    bool processFingerCommand(const String& command);
};

#endif
