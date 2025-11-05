#ifndef STATE_MANAGER_H
#define STATE_MANAGER_H

#include <Arduino.h>
#include "../config/Config.h"

class StateManager {
public:
    enum OperatingMode {
        MODE_NORMAL,        // Normal command processing
        MODE_CALIBRATION,   // Calibration mode
        MODE_DEMO          // Continuous demo/play mode
    };

    StateManager();

    OperatingMode getCurrentMode() const { return currentMode; }

    void setMode(OperatingMode mode);
    void updateActivity();
    bool isIdleTimeout() const;
    unsigned long getTimeSinceActivity() const;
    void resetIdleTimer();
    bool isNormalMode() const { return currentMode == MODE_NORMAL; }
    bool isCalibrationMode() const { return currentMode == MODE_CALIBRATION; }
    bool isDemoMode() const { return currentMode == MODE_DEMO; }

private:
    OperatingMode currentMode;
    unsigned long lastActivityTime;
};

#endif
