#ifndef FINGER_CONTROLLER_H
#define FINGER_CONTROLLER_H

#include <Arduino.h>
#include "ServoController.h"
#include "../config/Config.h"

class FingerController
{
public:
    explicit FingerController(ServoController &servoController);

    bool openFinger(uint8_t fingerIndex);
    bool closeFinger(uint8_t fingerIndex);
    void openAllFingers();
    void closeAllFingers();
    void centerAllFingers();
    bool updateWaveGesture();
    void startWaveGesture();
    bool isWaveInProgress() const { return waveInProgress; }

    void middleFinger();
    void rockAndRoll();

    void startDemo();
    bool updateDemo();
    bool isDemoInProgress() const { return demoInProgress; }

private:
    ServoController &servoController;

    enum WaveState
    {
        WAVE_IDLE,
        WAVE_OPENING,
        WAVE_WAVING,
        WAVE_CENTERING
    };

    WaveState waveState;
    bool waveInProgress;
    uint8_t waveCount;
    unsigned long waveTimer;
    bool waveDirection; // true = up, false = down

    void setWavePosition(int16_t offset);

    // Demo state machine
    enum DemoState
    {
        DEMO_IDLE,
        DEMO_WAVING,
        DEMO_MIDDLE_FINGER,
        DEMO_ROCK_AND_ROLL,
        DEMO_CENTERING
    };

    DemoState demoState;
    bool demoInProgress;
    uint8_t demoWaveCount;
    unsigned long demoTimer;
};

#endif
