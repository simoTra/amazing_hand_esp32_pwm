#include "ServoController.h"
#include <Wire.h>

ServoController::ServoController() : pwm(Adafruit_PWMServoDriver(Config::PWM_I2C_ADDRESS)), initialized(false) {
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        middlePositions[i] = Config::SERVO_DEFAULT_MIDDLE;
        currentPositions[i] = Config::SERVO_DEFAULT_MIDDLE;
    }
}

bool ServoController::begin() {
    // I2C
    Wire.begin(Config::SDA_PIN, Config::SCL_PIN);

    // PWM
    pwm.begin();
    pwm.setOscillatorFrequency(Config::PWM_OSCILLATOR_FREQ);
    pwm.setPWMFreq(Config::PWM_FREQUENCY);

    vTaskDelay(100);

    initialized = true;

    centerAllServos();

    return true;
}

bool ServoController::setPosition(uint8_t channel, uint16_t pwmValue) {
    if (!Config::isValidServoChannel(channel)) {
        Serial.print("ERROR: Invalid servo channel: ");
        Serial.println(channel);
        return false;
    }

    if (!initialized) {
        Serial.println("ERROR: ServoController not initialized");
        return false;
    }

    pwmValue = constrainPWM(pwmValue);
    pwm.setPWM(channel, 0, pwmValue);
    currentPositions[channel] = pwmValue;

    return true;
}

uint16_t ServoController::getPosition(uint8_t channel) const {
    if (!Config::isValidServoChannel(channel)) {
        return 0;
    }
    return currentPositions[channel];
}

void ServoController::centerAllServos() {
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        setPosition(i, middlePositions[i]);
    }
}

uint16_t ServoController::getMiddlePosition(uint8_t channel) const {
    if (!Config::isValidServoChannel(channel)) {
        return Config::SERVO_DEFAULT_MIDDLE;
    }
    return middlePositions[channel];
}

bool ServoController::setMiddlePosition(uint8_t channel, uint16_t pwmValue) {
    if (!Config::isValidServoChannel(channel)) {
        return false;
    }

    middlePositions[channel] = constrainPWM(pwmValue);
    return true;
}

void ServoController::loadMiddlePositions(const uint16_t* positions) {
    for (uint8_t i = 0; i < Config::NUM_SERVOS; i++) {
        middlePositions[i] = constrainPWM(positions[i]);
    }
}

uint16_t ServoController::constrainPWM(uint16_t value) const {
    return constrain(value, Config::SERVO_MIN_PWM, Config::SERVO_MAX_PWM);
}
