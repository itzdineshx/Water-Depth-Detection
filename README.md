# Water-Depth-Detection
IoT Water Depth Monitoring & Automatic Pump Control

![Release](https://img.shields.io/github/v/release/itzdineshx/Water-Depth-Detection?style=flat-square)
![License](https://img.shields.io/github/license/itzdineshx/Water-Depth-Detection?style=flat-square)
![Issues](https://img.shields.io/github/issues/itzdineshx/Water-Depth-Detection?style=flat-square)

An easy-to-adapt Arduino/ESP project that measures water level using an ultrasonic sensor (HC-SR04 or similar), logs telemetry, and automatically controls a pump or valve via a relay or MOSFET.

**Contents**
- Overview
- Features
- Quick Start
- Hardware & Wiring
- Configuration
- Telemetry (Serial / MQTT)
- Tips, Filtering & Hysteresis
- Troubleshooting
- Contributing

## Overview

The microcontroller reads distance from the ultrasonic sensor, converts it to a water depth (based on tank geometry), and compares it to configured thresholds. When thresholds are crossed the controller activates or deactivates a relay to control a pump or valve. The sketch also supports serial logging and optional MQTT telemetry for remote monitoring.

## Features
- Real-time depth measurement using HC-SR04 or compatible sensors
- Threshold-based automatic pump/valve control with hysteresis
- Configurable pins, tank geometry, and thresholds
- Serial logging and optional MQTT publishing
- Minimal dependencies — single-file Arduino sketch (`water-depth.ino`)

## Quick Start

Requirements:
- Arduino Uno/Nano or ESP8266/ESP32
- HC-SR04 (or similar)
- Relay module or MOSFET rated for your pump
- Arduino IDE or PlatformIO

Steps:
1. Open `water-depth.ino` in the Arduino IDE.
2. Edit pin definitions and thresholds at the top of the sketch to match your wiring and tank dimensions.
3. Select the appropriate board and upload.
4. Open the Serial Monitor (baud configured in the sketch) to see live readings.

## Hardware & Wiring

Recommended components:
- MCU: Arduino Uno / Nano / ESP8266 / ESP32
- Sensor: HC-SR04 ultrasonic module
- Switch: Relay module or logic-level MOSFET + flyback protection for pumps

Typical wiring (Arduino Uno example):
- Vcc (HC-SR04) -> 5V
- GND (HC-SR04) -> GND
- Trig -> `TRIG_PIN` (e.g. D7)
- Echo -> `ECHO_PIN` (e.g. D6) (use voltage divider if running 3.3V MCU)
- Relay IN -> `RELAY_PIN` (e.g. D8)

Photos and wiring diagram are in the `assets/` folder:
- Project overview: [assets/overview.png](assets/overview.png)
- Wiring diagram: [assets/wiring.png](assets/wiring.png)

## Pinout (example)
- `TRIG_PIN` : digital output to trigger HC-SR04
- `ECHO_PIN` : digital input to read echo pulse
- `RELAY_PIN`: digital output driving relay (active HIGH/LOW configurable)

## Configuration

Edit the top of `water-depth.ino` to set:
- `TRIG_PIN`, `ECHO_PIN`, `RELAY_PIN`
- Tank geometry: sensor height from top and distance-to-bottom to compute depth
- `LOW_THRESHOLD` and `HIGH_THRESHOLD` (in cm) for control logic
- `RELAY_ACTIVE_HIGH` boolean if your relay is active high
- Optional: MQTT broker credentials and publish topics

Example configuration snippet in the sketch:

```cpp
// Pins
const int TRIG_PIN = 7;
const int ECHO_PIN = 6;
const int RELAY_PIN = 8;

// Tank geometry (cm)
const float SENSOR_HEIGHT_CM = 50.0; // distance from sensor to bottom

// Control thresholds (cm)
const float HIGH_THRESHOLD = 45.0; // start pump when depth >= this
const float LOW_THRESHOLD  = 20.0; // stop pump when depth <= this

// Relay polarity
const bool RELAY_ACTIVE_HIGH = true;
```

## Telemetry

Serial: The sketch logs periodic depth measurements and relay state to Serial for debugging.

MQTT (optional): On ESP boards you can enable MQTT publishing. Set broker, topic, and credentials inside the sketch, then enable the `#define USE_MQTT` block.

## Filtering & Hysteresis
- Filtering: apply a small moving average or median filter to reduce spurious readings caused by splashes or noise.
- Hysteresis: use separate `HIGH_THRESHOLD` and `LOW_THRESHOLD` so the pump doesn't rapidly toggle when depth hovers around a boundary.

## Troubleshooting
- Incorrect readings: ensure the sensor is mounted perpendicular to water surface and clear of obstructions.
- Echo pin floating on 3.3V boards: use a voltage divider or a logic-level shifter between HC-SR04 echo (5V) and MCU input.
- Relay chatter: add a short delay after switching and verify power supply stability for the relay and pump.

## Example Behavior
- At boot the sketch samples the sensor and reports depth to Serial.
- If depth >= `HIGH_THRESHOLD` the relay is activated to start the pump.
- Pump runs until depth <= `LOW_THRESHOLD`, then the relay is deactivated.

## Files
- `water-depth.ino` — main Arduino sketch (open and edit the configuration section first)
- `assets/` — wiring diagram and photos

## Contributing
Contributions welcome. Open an issue or PR. For documentation or wiring updates, add images into the `assets/` folder and reference them from this README.

## License & Credits
This project is provided under the MIT License. See [LICENSE](LICENSE) if present.

---
If you'd like, I can also:
- add a short annotated excerpt from `water-depth.ino` showing the configuration block
- create a minimal MQTT example
- add a diagram legend for the wiring image

If any of those sound good, tell me which and I'll proceed.
