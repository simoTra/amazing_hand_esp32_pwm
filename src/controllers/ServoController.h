#ifndef SERVO_CONTROLLER_H
#define SERVO_CONTROLLER_H

#include <Arduino.h>
#include <Adafruit_PWMServoDriver.h>
#include "../config/Config.h"

class ServoController {
public:
    ServoController();

    bool begin();
    bool setPosition(uint8_t channel, uint16_t pwmValue);
    uint16_t getPosition(uint8_t channel) const;
    void centerAllServos();
    bool isInitialized() const { return initialized; }
    uint16_t getMiddlePosition(uint8_t channel) const;
    bool setMiddlePosition(uint8_t channel, uint16_t pwmValue);
    void loadMiddlePositions(const uint16_t* positions);
    uint16_t* getMiddlePositions() { return middlePositions; }

private:
    Adafruit_PWMServoDriver pwm;
    uint16_t currentPositions[Config::NUM_SERVOS];
    uint16_t middlePositions[Config::NUM_SERVOS];
    bool initialized;

    uint16_t constrainPWM(uint16_t value) const;
};

#endif
