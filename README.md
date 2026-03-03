<div align="center">

# 🤖 Amazing Hand ESP32 PWM Controller

**Custom PWM-based firmware for the [Amazing Hand](https://github.com/pollen-robotics/AmazingHand) by Pollen Robotics**

[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32-orange.svg)](https://platformio.org/)
[![License](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)
[![Build](https://img.shields.io/badge/build-passing-brightgreen.svg)]()

</div>

---

<div align="center">

### 📽️ Demo

![Amazing Hand Demo](docs/images/demo.gif)

*Watch the Amazing Hand perform wave, rock & roll, and custom gestures*

</div>

---

## 📖 Overview

This is a **custom test firmware** for the [Amazing Hand](https://github.com/pollen-robotics/AmazingHand) from Pollen Robotics, reimagined to work with **PDI-1109MG PWM servos** instead of the original Feetech SCS0009 serial bus servos.

> [!NOTE]
> This project is an experimental firmware adaptation that uses standard PWM servos with the Adafruit PCA9685 driver board. It maintains compatibility with the Amazing Hand's mechanical design while offering a different control approach.

### ✨ Key Features

- 🎯 **4-Finger Independent Control** - Control each finger individually or all together
- 🎭 **Custom Gestures** - Wave, middle finger, rock & roll, and more
- 🌐 **Web Interface** - Beautiful browser-based control panel
- 💻 **Serial Commands** - Full CLI control via USB (115200 baud)
- 🔒​ **Persistent Calibration** - Non-volatile servo position storage
- 🎪 **Demo Mode** - Auto-demonstration with idle timeout
- ⚡ **Non-Blocking Architecture** - Responsive state machine design
- 🧩 **Modular Codebase** - Clean, maintainable structure

---

## 🔧 Hardware Differences

This firmware replaces the original serial bus servos with standard PWM servos:

| Component | Original Amazing Hand | This Project |
|-----------|----------------------|--------------|
| **Servos** | Feetech SCS0009 (Serial Bus) | **PDI-1109MG (PWM)** |
| **Controller** | Varies | **ESP32 boards** |
| **Servo Driver** | Serial bus driver | **Adafruit PCA9685 (I2C PWM)** |

> [!TIP]
> Using PWM servos makes this project more accessible and cost-effective, as PWM servos are widely available and typically cheaper than specialized serial bus servos.

---

## 📸 Gallery

### 🎬 Gesture Demonstrations

<table>
  <tr>
    <td><img src="docs/images/wave.gif" alt="Wave Demo" width="270"/></td>
    <td><img src="docs/images/rock.gif" alt="Rock Demo" width="270"/></td>
    <td><img src="docs/images/middle.gif" alt="Middle Finger Demo" width="270"/></td>
  </tr>
  <tr>
    <td align="center"><em>👋 Wave gesture in action</em></td>
    <td align="center"><em>🤘 Rock & roll gesture</em></td>
    <td align="center"><em>🖕 Middle finger gesture</em></td>
  </tr>
  <tr>
    <td><img src="docs/images/wave.png" alt="Wave Gesture Pose" width="270"/></td>
    <td><img src="docs/images/rock.png" alt="Rock Gesture Pose" width="270"/></td>
    <td><img src="docs/images/middle.png" alt="Middle Finger Pose" width="270"/></td>
    <td></td>
  </tr>
  <tr>
    <td align="center"><em>👋 Wave gesture pose</em></td>
    <td align="center"><em>🤘 Rock gesture pose</em></td>
    <td align="center"><em>🖕 Middle finger pose</em></td>
    <td></td>
  </tr>
</table>

</div>

---
## 🌐 Web Interface

The firmware includes a beautiful, responsive web interface for browser-based control.

<div align="center">

### 📱 Main Control Panel

<img src="docs/images/web_all.JPG" alt="Web Interface Main" width="700"/>

*Clean, intuitive interface for controlling all hand functions*

</div>

### ✨ Web Interface Features

- 🎯 **Individual Finger Control** - Dedicated open/close buttons for each finger
- 🎭 **Gesture Buttons** - One-click access to wave, middle finger, and rock & roll
- 🎚️ **Calibration Panel** - Visual servo adjustment interface
- 📊 **Real-time Status** - Live mode, uptime, and connection monitoring
- 🎪 **Demo Controls** - Start/stop automatic demonstration
- 📱 **Responsive Design** - Works on desktop, tablet, and mobile

<div align="center">
<table>
  <tr>
    <td><img src="docs/images/web_controls.jpg" alt="Gesture Controls" width="350"/></td>
    <td><img src="docs/images/web_fingers_control.jpg" alt="Finger Controls" width="350"/></td>
  </tr>
  <tr>
    <td align="center"><em>Gesture & demo controls</em></td>
    <td align="center"><em>Individual finger controls</em></td>
  </tr>
</table>
</div>

<div align="center">

### 🎚️ Calibration Interface

<img src="docs/images/web_calibration.jpg" alt="Calibration Interface" width="700"/>

*Interactive servo calibration with real-time adjustment*

</div>

### 🚀 Usage

1. Connect ESP32 to your computer via USB
2. Open serial monitor to get the web server URL
3. Navigate to the URL in your browser
4. Use the interface to control the hand

> [!TIP]
> Bookmark the web interface URL for quick access. The IP address will remain the same as long as the ESP32 stays on the same network.

---

## 🛠️ Hardware Setup

<div align="center">
<table>
  <tr>
    <td><img src="docs/images/openHand.png" alt="Amazing Hand" width="400"/></td>
    <td><img src="docs/images/esp.png" alt="ESP32 Controller" width="400"/></td>
  </tr>
  <tr>
    <td align="center"><em>Amazing Hand with PWM servos</em></td>
    <td align="center"><em>ESP32 + PCA9685 controller setup</em></td>
  </tr>
</table>
</div>

### 📦 Components Required

| Component | Specification | Quantity |
|-----------|---------------|----------|
| ESP32 Development Board | Any ESP32 dev board with USB | 1 |
| Adafruit PCA9685 | 16-channel I2C PWM driver | 1 |
| PDI-1109MG Servos | Standard PWM servos | 8 |
| Power Supply | 5V, 3-5A minimum | 1 |
| Amazing Hand Parts | 3D printed from [Pollen Robotics](https://github.com/pollen-robotics/AmazingHand) | 1 set |

### 🔌 Wiring Diagram

```
┌─────────────────────────────────────────────────────────────┐
│  ESP32 CONNECTION TO PCA9685                                │
├─────────────────────────────────────────────────────────────┤
│  GPIO 21 (SDA)      →   SDA                                 │
│  GPIO 22 (SCL)      →   SCL                                 │
│  3.3V               →   VCC                                 │
│  GND                →   GND                                 │
└─────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────┐
│  SERVO CHANNEL MAPPING                                      │
├─────────────────────────────────────────────────────────────┤
│  Finger 1 (Index)   →   Channels 0, 1                       │
│  Finger 2 (Middle)  →   Channels 2, 3                       │
│  Finger 3 (Ring)    →   Channels 4, 5                       │
│  Finger 4 (Pinky)   →   Channels 6, 7                       │
└─────────────────────────────────────────────────────────────┘

┌─────────────────────────────────────────────────────────────┐
│  POWER CONNECTIONS                                          │
├─────────────────────────────────────────────────────────────┤
│  PCA9685 V+         →   5V Power Supply (+)                 │
│  PCA9685 GND        →   Power Supply (-) + ESP32 GND        │
└─────────────────────────────────────────────────────────────┘
```

> [!WARNING]
> **Power Supply Critical**: The PCA9685 board MUST be powered separately from the ESP32. Attempting to power 8 servos through the ESP32 USB port will cause brownouts and damage. Always use an external 5V power supply rated for at least 3A.

### 🖼️ Wiring Photos

<div align="center">
<table>
  <tr>
    <td><img src="docs/images/wiring1.png" alt="Wiring Overview" width="270"/></td>
    <td><img src="docs/images/wiring2.png" alt="Wiring Closeup" width="270"/></td>
    <td><img src="docs/images/wiring3.png" alt="Wiring Detail" width="270"/></td>
  </tr>
  <tr>
    <td align="center"><em>Complete wiring setup</em></td>
    <td align="center"><em>I2C connections closeup</em></td>
    <td align="center"><em>Power connections detail</em></td>
  </tr>
</table>

</div>

---

## 💾 Software Installation

### 📋 Prerequisites

- [PlatformIO](https://platformio.org/) (recommended) or Arduino IDE
- USB cable for ESP32
- Git (for cloning)

### ⚡ Quick Start with PlatformIO

```bash
# Clone the repository
git clone https://github.com/simoTra/amazing_hand_esp32_pwm.git
cd amazing_hand_esp32_pwm

# Build the project
pio run

# Upload to ESP32
pio run -t upload

# Open serial monitor (115200 baud)
pio device monitor
```

> [!TIP]
> You can combine upload and monitor in one command:
> ```bash
> pio run -t upload && pio device monitor
> ```

### 📚 Dependencies

All dependencies are automatically managed by PlatformIO:

- **ESP32Servo** v3.0.9 (madhephaestus)
- **Adafruit PWM Servo Driver Library** v3.0.2
- **Adafruit BusIO** (transitive dependency)

---

## 🖥️ Serial Command Interface

Connect via USB serial at **115200 baud**. Commands are newline-terminated ASCII strings.

### 🎮 Basic Commands

| Command | Description | Example |
|---------|-------------|---------|
| `finger1-4 open` | Open specific finger | `finger1 open` |
| `finger1-4 close` | Close specific finger | `finger3 close` |
| `open` | Open all fingers | `open` |
| `close` | Close all fingers | `close` |
| `center` / `middle` | Move all to center | `center` |
| `help` / `?` | Show available commands | `help` |

### 🎭 Gesture Commands

| Command | Gesture | Description |
|---------|---------|-------------|
| `wave` | 👋 Wave | Friendly waving motion |
| `middleFinger` | 🖕 Middle Finger | Extends middle finger only |
| `rockAndRoll` | 🤘 Rock & Roll | Index and pinky extended |
| `play` | 🎪 Demo Mode | Continuous gesture loop |
| `stop` | ⏹️ Stop Demo | Exit demo mode |

### 🎚️ Calibration Commands

```bash
cal / calibrate       # Enter calibration mode

# In calibration mode:
0-7+                  # Increase servo PWM by 5 (e.g., "0+", "3+")
0-7-                  # Decrease servo PWM by 5 (e.g., "2-", "5-")
test                  # Test all finger movements
save                  # Save calibration and exit
exit                  # Discard changes and exit
help                  # Show calibration help
```

> [!NOTE]
> Calibration values are stored persistently and will survive power cycles after saving.

---

## 🎭 Custom Gestures

The firmware includes several pre-programmed gestures with smooth, non-blocking animations.

<div align="center">

### 👋 Wave Gesture

<img src="docs/images/wave.gif" alt="Wave Gesture" width="600"/>

</div>

A friendly waving motion using all fingers.

```bash
wave                  # Perform wave gesture once
```

**Sequence**:
1. ✋ Opens all fingers
2. ← Tilts fingers left
3. → Tilts fingers right
4. ⚖️ Returns to center

---

<div align="center">

### 🖕 Middle Finger Gesture

<img src="docs/images/middle.gif" alt="Middle Finger Gesture" width="600"/>

</div>

Extends only the middle finger (finger 3) while keeping others closed.

```bash
middleFinger          # Extend middle finger
```

**Configuration**:
- Finger 1 (Index): ✊ Closed
- Finger 2 (Middle): 🖕 **Open**
- Finger 3 (Ring): ✊ Closed
- Finger 4 (Pinky): ✊ Closed

---

<div align="center">

### 🤘 Rock & Roll Gesture

<img src="docs/images/rock.gif" alt="Rock Gesture" width="600"/>

</div>

Classic rock hand gesture - extends index and pinky fingers while closing middle fingers.

```bash
rockAndRoll           # Rock hand gesture
```

**Configuration**:
- Finger 1 (Index): ☝️ **Open**
- Finger 2 (Middle): ✊ Closed
- Finger 3 (Ring): ✊ Closed
- Finger 4 (Pinky): 🤙 **Open**

---

### 🎪 Demo Mode

Automatically cycles through all gestures for demonstration:

```bash
play                  # Start demo mode (continuous)
stop                  # Stop demo mode
```

**Demo Sequence**:
1. 👋 Wave gesture (3 cycles)
2. 🖕 Middle finger (hold 2s)
3. 🤘 Rock & roll (hold 2s)
4. ⚖️ Center position
5. 🔁 Repeat

---

## 📁 Code Structure

The firmware follows a clean, modular architecture organized into logical components:

```
amazing_hand_esp32_pwm/
│
├── src/
│   ├── config/
│   │   └── Config.h                 # 🔧 Hardware constants & pin definitions
│   │
│   ├── controllers/
│   │   ├── ServoController.h/cpp    # ⚙️ Low-level PWM servo control
│   │   └── FingerController.h/cpp   # 🤚 High-level finger ops & gestures
│   │
│   ├── managers/
│   │   ├── StateManager.h/cpp       # 🎛️ Operating mode state machine
│   │   ├── CalibrationManager.h/cpp # 📏 Non-blocking calibration system
│   │   └── CommandHandler.h/cpp     # 🎯 Serial command parsing & routing
│   │
│   ├── web/
│   │   └── test_html.html           # 🌐 Web interface (HTML/CSS/JS)
│   │
│   ├── main.h                       # 📋 Main application header
│   └── main.cpp                     # 🚀 Application entry & main loop
│
├── platformio.ini                   # ⚙️ PlatformIO configuration
└── README.md                        # 📖 This file
```

### 🏗️ Architecture Overview

> [!NOTE]
> The system uses a **state machine design** with three operating modes (Normal, Calibration, Demo) and clean state transitions for predictable behavior.

### 🔑 Key Components

| Component | Responsibility |
|-----------|----------------|
| **Config.h** | Centralized hardware configuration (I2C pins, PWM settings, servo limits) |
| **ServoController** | Direct PWM control with safety constraints (100-500 range) |
| **FingerController** | High-level API for finger movements and gesture sequences |
| **StateManager** | Mode tracking, idle timeout detection, state transitions |
| **CalibrationManager** | Temporary calibration values with save/discard functionality |
| **CommandHandler** | Command parsing, validation, and routing to handlers |

> [!IMPORTANT]
> **Non-Blocking Design**: All operations (gestures, demo mode, calibration) are non-blocking, allowing the system to remain responsive to commands at all times. This is critical for real-time control.

### 🎨 Adding Custom Gestures

Want to create your own gesture? It's easy!

```cpp
// 1️⃣ In FingerController.h - Add your method declaration
void myCustomGesture();

// 2️⃣ In FingerController.cpp - Implement the gesture logic
void FingerController::myCustomGesture() {
    openFinger(0);   // Open finger 1 (index)
    closeFinger(1);  // Close finger 2 (middle)
    openFinger(2);   // Open finger 3 (ring)
    closeFinger(3);  // Close finger 4 (pinky)
}

// 3️⃣ In CommandHandler.cpp - Add command routing
if (command == "mygesture") {
    fingerController.myCustomGesture();
    Serial.println("Performing my custom gesture!");
    return;
}
```

> [!TIP]
> For animated gestures (like wave), use the state machine pattern with timers for smooth, non-blocking motion. Check `FingerController::updateWaveGesture()` for reference.

---

## 🔨 Development

### 🏗️ Building

```bash
# Clean build files
pio run --target clean

# Build only (no upload)
pio run

# Build and upload
pio run -t upload

# Upload and monitor in one command
pio run -t upload && pio device monitor
```

### 🐛 Serial Debugging

The firmware outputs detailed status messages via Serial (115200 baud):

```
Amazing Hand Controller v1.0
Initializing PCA9685...
PCA9685 initialized successfully
Serial commands ready. Type 'help' for commands.

> finger1 open
Finger 1: Open

> wave
Wave gesture started

> cal
Entering calibration mode...
Type 'help' for calibration commands
```

### 📊 Project Information

```bash
# List connected devices and ports
pio device list

# Show detailed project metadata
pio project metadata

# Show library dependencies
pio pkg list
```

---

## 🔒​ Calibration Guide

Each servo may have slightly different mechanical characteristics. The calibration system lets you fine-tune center positions.

### 📝 Calibration Process

1. **Enter calibration mode**: Send `cal` or `calibrate`
2. **Adjust servos**: Use `0+`/`0-` through `7+`/`7-` to adjust each servo
   - Each command changes PWM by ±5 units
   - Valid range: 100-500 PWM units
3. **Test movements**: Send `test` to verify all fingers move correctly
4. **Save or exit**:
   - `save` - Commit changes permanently
   - `exit` - Discard changes and return to normal mode

### 🗺️ Servo Mapping

| Servo Channel | Finger | Joint |
|---------------|--------|-------|
| 0 | Finger 1 (Index) | Base |
| 1 | Finger 1 (Index) | Tip |
| 2 | Finger 2 (Middle) | Base |
| 3 | Finger 2 (Middle) | Tip |
| 4 | Finger 3 (Ring) | Base |
| 5 | Finger 3 (Ring) | Tip |
| 6 | Finger 4 (Pinky) | Base |
| 7 | Finger 4 (Pinky) | Tip |

> [!TIP]
> Start with the base servos (0, 2, 4, 6) first, then fine-tune the tip servos (1, 3, 5, 7) for optimal finger positioning.

---

## 🔧 Troubleshooting

### ❌ Servos Not Moving

**Symptoms**: No servo response to commands

**Solutions**:
- ✅ Check external power supply (must be 5V, 3-5A minimum)
- ✅ Verify servos are NOT powered from ESP32 USB
- ✅ Confirm I2C connections (SDA=GPIO21, SCL=GPIO22)
- ✅ Check PCA9685 address (default: 0x40)
- ✅ Run `pio device list` to confirm ESP32 is connected

> [!WARNING]
> Never attempt to power servos directly from the ESP32's 5V pin. This will cause brownouts and potentially damage the ESP32.

### 🔀 Erratic or Jittery Movement

**Symptoms**: Servos moving unpredictably or shaking

**Solutions**:
- ✅ Insufficient power supply current (upgrade to 5A supply)
- ✅ I2C connection issues (check wiring, add pull-up resistors if needed)
- ✅ Enter calibration mode and adjust problematic servo positions
- ✅ Check for loose servo horn connections
- ✅ Verify all GND connections are solid

### 🌐 Web Interface Not Accessible

**Symptoms**: Cannot reach web interface in browser

**Solutions**:
- ✅ Check serial output for the web server URL/IP address
- ✅ Ensure computer and ESP32 are on the same network (if using WiFi)
- ✅ Verify firewall settings aren't blocking connection
- ✅ Try accessing via direct IP instead of hostname
- ✅ Check if web server is enabled in configuration

### 🔄 Upload Failures

**Symptoms**: Cannot upload firmware to ESP32

**Solutions**:
- ✅ Hold BOOT button during upload initiation
- ✅ Check USB cable (must be data cable, not charge-only)
- ✅ Try different USB port
- ✅ Install/update USB drivers (CP2102 or CH340)
- ✅ Close any other programs using the serial port

> [!TIP]
> If you're experiencing persistent issues, try adding `upload_speed = 115200` to your `platformio.ini` file to slow down the upload process.

---

## 🤝 Contributing

Contributions are welcome! Here's how you can help:

1. 🍴 Fork the repository
2. 🌿 Create a feature branch (`git checkout -b feature/AmazingFeature`)
3. 💾 Commit your changes (`git commit -m 'Add some AmazingFeature'`)
4. 📤 Push to the branch (`git push origin feature/AmazingFeature`)
5. 🔃 Open a Pull Request

### 💡 Ideas for Contributions

- 🎭 New gesture implementations
- 🌐 Web interface improvements
- 📱 Mobile app development
- 🔧 Hardware adaptations
- 📚 Documentation enhancements
- 🐛 Bug fixes

---

## 📜 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## 🙏 Credits

- **Original Amazing Hand Design**: [Pollen Robotics](https://github.com/pollen-robotics/AmazingHand) - Thank you for the incredible open-source design!
- **Firmware Development**: Simone Traversi ([@simoTra](https://github.com/simoTra))
- **Libraries**:
  - [Adafruit PWM Servo Driver Library](https://github.com/adafruit/Adafruit-PWM-Servo-Driver-Library)
  - [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
  - ESP32 Community

---

## 📬 Contact & Support

- 🐛 **Issues**: [GitHub Issues](https://github.com/simoTra/amazing_hand_esp32_pwm/issues)
- 📧 **Email**: [simone.traversi4@gmail.com]

---

<div align="center">

### ⭐ Star this repo if you find it useful!

**Built with ❤️ for the robotics community**

---

> [!NOTE]
> This is experimental firmware for testing PWM servo compatibility with the Amazing Hand design. For production use with the original Feetech servos, please refer to the [official Pollen Robotics repository](https://github.com/pollen-robotics/AmazingHand).

</div>
