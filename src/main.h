#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>
#include "config/Config.h"
#include "controllers/ServoController.h"
#include "controllers/FingerController.h"
#include "managers/StateManager.h"
#include "managers/EEPROMManager.h"
#include "managers/CalibrationManager.h"
#include "managers/CommandHandler.h"
#include "managers/WebServerManager.h"

void setup();
void loop();

#endif