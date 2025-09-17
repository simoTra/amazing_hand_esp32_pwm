#include "main.h"

Servo servo1;
Servo servo2;

const int SERVO1_PIN = 18;
const int SERVO2_PIN = 19;

int servo1_middle = 1500;
int servo2_middle = 1500;

unsigned long lastCommandTime = 0;
const unsigned long IDLE_TIMEOUT = 10000;

void setup()
{
  Serial.begin(115200);

  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  servo1.attach(SERVO1_PIN, 500, 2500);
  servo2.attach(SERVO2_PIN, 500, 2500);

  servo1.writeMicroseconds(servo1_middle);
  servo2.writeMicroseconds(servo2_middle);

  delay(1000);
  Serial.println("ESP32 Finger Controller Ready");
  lastCommandTime = millis();
}

void loop()
{
  if (Serial.available())
  {
    String command = Serial.readStringUntil('\n');
    command.trim();
    lastCommandTime = millis();

    if (command == "cal" || command == "calibrate")
    {
      SerialCalibration();
      lastCommandTime = millis();
      return;
    }
    else if (command == "play")
    {
      while (true)
      {
        Side();
        delay(500);
      }
    }
    else
    {
      Serial.println("Unknown command: " + command);
    }
  }

  if (millis() - lastCommandTime >= IDLE_TIMEOUT)
  {
    Serial.println("Auto-starting play mode after 10 seconds of inactivity");
    while (true)
    {
      Side();
      delay(500);
    }
  }
}

void OpenFinger()
{
  servo1.writeMicroseconds(servo1_middle + 600);
  servo2.writeMicroseconds(servo2_middle - 600);
  Serial.println("Opening finger");
}

void CloseFinger()
{
  servo1.writeMicroseconds(servo1_middle - 2000);
  servo2.writeMicroseconds(servo2_middle + 2000);
  Serial.println("Closing finger");
}

void Side()
{
  Serial.println("Side");
  OpenFinger();
  for (int i = 0; i < 3; i++)
  {
    delay(300);

    servo1.writeMicroseconds(servo1_middle);
    servo2.writeMicroseconds(servo2_middle + 600);

    delay(300);

    servo1.writeMicroseconds(servo1_middle - 600);
    servo2.writeMicroseconds(servo2_middle);
  }
  CloseFinger();
  delay(400);
}

void SerialCalibration()
{
  Serial.println("\n=== SERVO CALIBRATION MODE ===");
  Serial.println("Commands:");
  Serial.println("1+ / 1- : Adjust servo1 middle point (+/- 10us)");
  Serial.println("2+ / 2- : Adjust servo2 middle point (+/- 10us)");
  Serial.println("test    : Test current positions");
  Serial.println("save    : Save and exit calibration");
  Serial.println("exit    : Exit without saving");
  Serial.println("Current values:");
  Serial.println("Servo1 middle: " + String(servo1_middle) + "us");
  Serial.println("Servo2 middle: " + String(servo2_middle) + "us");

  servo1.writeMicroseconds(servo1_middle);
  servo2.writeMicroseconds(servo2_middle);

  int temp_servo1_middle = servo1_middle;
  int temp_servo2_middle = servo2_middle;

  while (true)
  {
    if (Serial.available())
    {
      String cmd = Serial.readStringUntil('\n');
      cmd.trim();
      cmd.toLowerCase();

      if (cmd == "1+")
      {
        temp_servo1_middle += 10;
        servo1.writeMicroseconds(temp_servo1_middle);
        Serial.println("Servo1: " + String(temp_servo1_middle) + "us");
      }
      else if (cmd == "1-")
      {
        temp_servo1_middle -= 10;
        servo1.writeMicroseconds(temp_servo1_middle);
        Serial.println("Servo1: " + String(temp_servo1_middle) + "us");
      }
      else if (cmd == "2+")
      {
        temp_servo2_middle += 10;
        servo2.writeMicroseconds(temp_servo2_middle);
        Serial.println("Servo2: " + String(temp_servo2_middle) + "us");
      }
      else if (cmd == "2-")
      {
        temp_servo2_middle -= 10;
        servo2.writeMicroseconds(temp_servo2_middle);
        Serial.println("Servo2: " + String(temp_servo2_middle) + "us");
      }
      else if (cmd == "test")
      {
        Serial.println("Testing positions...");
        servo1.writeMicroseconds(temp_servo1_middle + 200);
        servo2.writeMicroseconds(temp_servo2_middle - 200);
        delay(500);
        servo1.writeMicroseconds(temp_servo1_middle - 200);
        servo2.writeMicroseconds(temp_servo2_middle + 200);
        delay(500);
        servo1.writeMicroseconds(temp_servo1_middle);
        servo2.writeMicroseconds(temp_servo2_middle);
        Serial.println("Test complete - back to middle");
      }
      else if (cmd == "save")
      {
        servo1_middle = temp_servo1_middle;
        servo2_middle = temp_servo2_middle;
        Serial.println("Calibration saved!");
        Serial.println("New servo1 middle: " + String(servo1_middle) + "us");
        Serial.println("New servo2 middle: " + String(servo2_middle) + "us");
        break;
      }
      else if (cmd == "exit")
      {
        Serial.println("Calibration cancelled - restoring original values");
        servo1.writeMicroseconds(servo1_middle);
        servo2.writeMicroseconds(servo2_middle);
        break;
      }
      else
      {
        Serial.println("Unknown command: " + cmd);
      }
    }
    delay(50);
  }

  Serial.println("Exiting calibration mode");
}