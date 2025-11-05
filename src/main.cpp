#include "main.h"
#include <Wire.h>

const int SDA_PIN = 21;
const int SCL_PIN = 22;

const int FINGER1_SERVO1 = 0;
const int FINGER1_SERVO2 = 1;
const int FINGER2_SERVO1 = 2;
const int FINGER2_SERVO2 = 3;
const int FINGER3_SERVO1 = 4;
const int FINGER3_SERVO2 = 5;
const int FINGER4_SERVO1 = 6;
const int FINGER4_SERVO2 = 7;

int servo_middle[8] = {307, 307, 307, 307, 307, 307, 307, 307};

Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

unsigned long lastCommandTime = 0;
const unsigned long IDLE_TIMEOUT = 10000;

void setup()
{
  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);

  pwm.begin();
  pwm.setOscillatorFrequency(27000000);
  pwm.setPWMFreq(50);

  for (int i = 0; i < 8; i++) {
    SetServoPosition(i, servo_middle[i]);
  }

  delay(1000);
  Serial.println("ESP32 Hand Controller Ready - 4 Fingers, 8 Servos");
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
        delay(1000);
      }
    }
    else if (command.startsWith("finger"))
    {
      int fingerNum = command.charAt(6) - '0';
      if (fingerNum >= 1 && fingerNum <= 4)
      {
        if (command.endsWith("close"))
        {
          CloseFinger(fingerNum - 1);
        }
        else if (command.endsWith("open"))
        {
          OpenFinger(fingerNum - 1);
        }
      }
    }
    else if (command == "close")
    {
      CloseAllFingers();
    }
    else if (command == "open")
    {
      OpenAllFingers();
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
      delay(1000);
    }
  }
}

void SetServoPosition(int channel, int position)
{
  position = constrain(position, 100, 500);
  pwm.setPWM(channel, 0, position);
}

void OpenFinger(int fingerIndex)
{
  int servo1_channel = fingerIndex * 2;
  int servo2_channel = fingerIndex * 2 + 1;

  SetServoPosition(servo1_channel, servo_middle[servo1_channel] + 100);
  SetServoPosition(servo2_channel, servo_middle[servo2_channel] - 100);
  Serial.println("Opening finger " + String(fingerIndex + 1));
}

void CloseFinger(int fingerIndex)
{
  int servo1_channel = fingerIndex * 2;
  int servo2_channel = fingerIndex * 2 + 1;

  SetServoPosition(servo1_channel, servo_middle[servo1_channel] - 100);
  SetServoPosition(servo2_channel, servo_middle[servo2_channel] + 100);
  Serial.println("Closing finger " + String(fingerIndex + 1));
}

void OpenAllFingers()
{
  Serial.println("Opening all fingers");
  for (int i = 0; i < 4; i++)
  {
    OpenFinger(i);
  }
}

void CloseAllFingers()
{
  Serial.println("Closing all fingers");
  for (int i = 0; i < 4; i++)
  {
    CloseFinger(i);
  }
}

void Side()
{
  Serial.println("Hand wave gesture");
  OpenAllFingers();
  delay(500);

  for (int wave = 0; wave < 3; wave++)
  {
    for (int i = 0; i < 8; i += 2)
    {
      SetServoPosition(i, servo_middle[i] + 50);
      SetServoPosition(i + 1, servo_middle[i + 1] + 50);
    }
    delay(300);
    for (int i = 0; i < 8; i += 2)
    {
      SetServoPosition(i, servo_middle[i] - 50);
      SetServoPosition(i + 1, servo_middle[i + 1] - 50);
    }
    delay(300);
  }
  for (int i = 0; i < 8; i++)
  {
    SetServoPosition(i, servo_middle[i]);
  }
  delay(500);
}

void SerialCalibration()
{
  Serial.println("\n=== SERVO CALIBRATION MODE ===");
  Serial.println("Commands:");
  Serial.println("0+ / 0- : Adjust servo 0 (+/- 5 PWM)");
  Serial.println("1+ / 1- : Adjust servo 1 (+/- 5 PWM)");
  Serial.println("... (0-7 for all 8 servos)");
  Serial.println("test    : Test current positions");
  Serial.println("save    : Save and exit calibration");
  Serial.println("exit    : Exit without saving");
  Serial.println("Current values:");
  for (int i = 0; i < 8; i++)
  {
    Serial.println("Servo" + String(i) + " middle: " + String(servo_middle[i]));
  }

  for (int i = 0; i < 8; i++)
  {
    SetServoPosition(i, servo_middle[i]);
  }

  int temp_servo_middle[8];
  for (int i = 0; i < 8; i++)
  {
    temp_servo_middle[i] = servo_middle[i];
  }

  while (true)
  {
    if (Serial.available())
    {
      String cmd = Serial.readStringUntil('\n');
      cmd.trim();
      cmd.toLowerCase();
      if (cmd.length() == 2 && (cmd.charAt(1) == '+' || cmd.charAt(1) == '-'))
      {
        int servoNum = cmd.charAt(0) - '0';
        if (servoNum >= 0 && servoNum <= 7)
        {
          if (cmd.charAt(1) == '+')
          {
            temp_servo_middle[servoNum] += 5;
          }
          else
          {
            temp_servo_middle[servoNum] -= 5;
          }
          SetServoPosition(servoNum, temp_servo_middle[servoNum]);
          Serial.println("Servo" + String(servoNum) + ": " + String(temp_servo_middle[servoNum]));
        }
      }
      else if (cmd == "test")
      {
        Serial.println("Testing all finger movements...");
        for (int finger = 0; finger < 4; finger++)
        {
          OpenFinger(finger);
          delay(300);
          CloseFinger(finger);
          delay(300);
        }
        for (int i = 0; i < 8; i++)
        {
          SetServoPosition(i, temp_servo_middle[i]);
        }
        Serial.println("Test complete - back to middle");
      }
      else if (cmd == "save")
      {
        for (int i = 0; i < 8; i++)
        {
          servo_middle[i] = temp_servo_middle[i];
        }
        Serial.println("Calibration saved!");
        for (int i = 0; i < 8; i++)
        {
          Serial.println("New servo" + String(i) + " middle: " + String(servo_middle[i]));
        }
        break;
      }
      else if (cmd == "exit")
      {
        Serial.println("Calibration cancelled - restoring original values");
        for (int i = 0; i < 8; i++)
        {
          SetServoPosition(i, servo_middle[i]);
        }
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