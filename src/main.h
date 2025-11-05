#ifndef MAIN_H
#define MAIN_H

#include <Adafruit_PWMServoDriver.h>

extern const int SDA_PIN;
extern const int SCL_PIN;

extern const int FINGER1_SERVO1;
extern const int FINGER1_SERVO2;
extern const int FINGER2_SERVO1;
extern const int FINGER2_SERVO2;
extern const int FINGER3_SERVO1;
extern const int FINGER3_SERVO2;
extern const int FINGER4_SERVO1;
extern const int FINGER4_SERVO2;

extern int servo_middle[8];

extern Adafruit_PWMServoDriver pwm;

void CloseFinger(int fingerIndex);
void OpenFinger(int fingerIndex);
void CloseAllFingers();
void OpenAllFingers();
void Side();
void SerialCalibration();
void SetServoPosition(int channel, int position);

#endif