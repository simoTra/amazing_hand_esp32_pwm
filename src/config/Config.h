#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

class Config {
public:
    // I2C
    static const int SDA_PIN = 21;
    static const int SCL_PIN = 22;
    static const uint8_t PWM_I2C_ADDRESS = 0x40;

    // PWM
    static const uint32_t PWM_OSCILLATOR_FREQ = 27000000;
    static const uint16_t PWM_FREQUENCY = 50;

    // Serial
    static const uint32_t SERIAL_BAUD_RATE = 115200;

    // WiFi Access Point Configuration
    static const uint8_t WIFI_AP_CHANNEL = 6;
    static const uint8_t WIFI_MAX_CONNECTIONS = 1;
    // Default AP IP will be 192.168.4.1

    // Servo
    static const uint8_t NUM_SERVOS = 8;
    static const uint8_t NUM_FINGERS = 4;
    static const uint8_t SERVOS_PER_FINGER = 2;

    // Servo Position Limits (PWM values)
    static const uint16_t SERVO_MIN_PWM = 100;
    static const uint16_t SERVO_MAX_PWM = 500;
    static const uint16_t SERVO_DEFAULT_MIDDLE = 307;

    // Movement Parameters
    static const int16_t FINGER_OPEN_OFFSET = 100;
    static const int16_t FINGER_CLOSE_OFFSET = -600;
    static const int16_t WAVE_OFFSET = 75;

    // Timing (milliseconds)
    static const unsigned long IDLE_TIMEOUT = 30000;
    static const unsigned long MOVEMENT_DELAY = 500;
    static const unsigned long WAVE_DELAY = 300;
    static const unsigned long CALIBRATION_POLL_DELAY = 50;

    // Calibration
    static const int16_t CALIBRATION_STEP = 5;

    // Finger to Servo Channel Mapping
    static uint8_t getServo1Channel(uint8_t fingerIndex) {
        return fingerIndex * SERVOS_PER_FINGER;
    }

    static uint8_t getServo2Channel(uint8_t fingerIndex) {
        return fingerIndex * SERVOS_PER_FINGER + 1;
    }

    // Validate finger index
    static bool isValidFingerIndex(uint8_t fingerIndex) {
        return fingerIndex < NUM_FINGERS;
    }

    // Validate servo channel
    static bool isValidServoChannel(uint8_t channel) {
        return channel < NUM_SERVOS;
    }
};

#endif
