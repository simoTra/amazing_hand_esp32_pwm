#ifndef MAIN_H
#define MAIN_H

#include <ESP32Servo.h>

extern const int SERVO1_PIN;
extern const int SERVO2_PIN;

extern int servo1_middle;
extern int servo2_middle;

extern Servo servo1;
extern Servo servo2;

void CloseFinger();
void OpenFinger();
void Side();
void SerialCalibration();

#endif