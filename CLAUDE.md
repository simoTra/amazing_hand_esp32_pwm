# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an ESP32-based robotic hand controller that controls 4 fingers using 8 servo motors (2 servos per finger) via an Adafruit PCA9685 PWM servo driver board. The system accepts serial commands over USB at 115200 baud and includes an interactive calibration mode.

## Build and Development Commands

### Build and Upload
```bash
# Build the project
pio run

# Upload to ESP32
pio run --target upload

# Build and upload in one command
pio run -t upload

# Clean build files
pio run --target clean
```

### Serial Monitor
```bash
# Open serial monitor (115200 baud)
pio device monitor

# Or combined upload and monitor
pio run -t upload && pio device monitor
```

### Environment Info
```bash
# List connected devices
pio device list

# Show project info
pio project metadata
```

## Hardware Architecture

### Servo Configuration
- **PWM Driver**: Adafruit PCA9685 (I2C address default 0x40)
- **I2C Pins**: SDA=GPIO21, SCL=GPIO22
- **PWM Frequency**: 50Hz (standard servo frequency)
- **Oscillator**: 27MHz
- **Servo Channels**: 0-7 mapped as:
  - Finger 1: channels 0, 1
  - Finger 2: channels 2, 3
  - Finger 3: channels 4, 5
  - Finger 4: channels 6, 7

### Servo Control
- PWM values range: 100-500 (constrained in `SetServoPosition()`)
- Default middle position: 307 for all servos
- Open gesture: servo1 +100, servo2 -100 from middle
- Close gesture: servo1 -100, servo2 +100 from middle

## Code Structure

The codebase follows a modular, IoT-best-practices architecture with organized folders:

```
src/
├── config/
│   └── Config.h              # Hardware constants and configuration
├── controllers/
│   ├── ServoController.*     # Low-level PWM servo control
│   └── FingerController.*    # High-level finger operations
├── managers/
│   ├── StateManager.*        # Operating mode state machine
│   ├── CalibrationManager.*  # Non-blocking calibration system
│   └── CommandHandler.*      # Serial command parsing
├── main.h                     # Main application header
└── main.cpp                   # Application entry point
```

**Key Components**:
- **Config**: Centralized hardware configuration and constants
- **ServoController**: Low-level PWM control with safety constraints (src/controllers/ServoController.h)
- **FingerController**: High-level finger operations with non-blocking gestures (src/controllers/FingerController.h)
- **StateManager**: Operating mode state machine (Normal/Calibration/Demo) (src/managers/StateManager.h)
- **CalibrationManager**: Non-blocking calibration with temporary values (src/managers/CalibrationManager.h)
- **CommandHandler**: Command parsing and routing (src/managers/CommandHandler.h)
- **main.cpp**: Application setup and main loop with state-based execution (src/main.cpp)

## Serial Command Protocol

The controller accepts newline-terminated ASCII commands:

```
# Finger Control
finger1-4 open     - Open specific finger (e.g., "finger1 open")
finger1-4 close    - Close specific finger (e.g., "finger3 close")
open               - Open all fingers
close              - Close all fingers
center / middle    - Move all fingers to middle position

# Gestures
wave               - Perform wave gesture once
play               - Continuous demo mode (wave repeatedly)
stop               - Stop demo mode

# Calibration
cal / calibrate    - Enter calibration mode

# Help
help / ?           - Show available commands
```

### Calibration Mode Commands
```
0-7+    - Increase servo PWM by 5 (e.g., "0+")
0-7-    - Decrease servo PWM by 5 (e.g., "3-")
test    - Test all finger movements
save    - Save calibration and exit
exit    - Discard changes and exit
help    - Show calibration help
```

## Key Implementation Details

### Non-Blocking Architecture
The system uses a state machine design with three operating modes (Normal, Calibration, Demo). All operations are non-blocking, allowing the system to remain responsive to commands. The main loop continuously checks for serial input and updates the current mode's state.

### Idle Timeout Behavior
After 10 seconds of no serial commands in normal mode, the system auto-enters demo mode (continuous wave gesture). **NEW**: Unlike the original blocking implementation, demo mode can now be exited by sending the `stop` command or any other command.

### Calibration Flow
CalibrationManager (src/managers/CalibrationManager.h) handles calibration with temporary values that can be tested without affecting runtime. Only "save" commits changes to ServoController's middle positions. **NEW**: Calibration is now non-blocking and can be interrupted.

### State Management
StateManager (src/managers/StateManager.h) tracks the current operating mode and manages transitions. It also handles idle timeout detection and activity tracking.

### Finger Indexing
User-facing commands use 1-4 (finger1, finger2, etc.), but internal functions use 0-3 indexing. The conversion happens in CommandHandler (src/managers/CommandHandler.cpp): `fingerNum - 1`.

## Dependencies

Managed via PlatformIO (platformio.ini):
- **ESP32Servo** v3.0.9 (madhephaestus)
- **Adafruit PWM Servo Driver Library** v3.0.2
- **Adafruit BusIO** (transitive dependency)

Note: ESP32Servo library is included but not currently used - the code directly uses the Adafruit PWM driver.
