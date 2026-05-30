# Water-Depth-Detection
IoT-Based Water Depth Monitoring & Automatic Control System

![Release](https://img.shields.io/github/v/release/itzdineshx/Water-Depth-Detection?style=flat-square)
![License](https://img.shields.io/github/license/itzdineshx/Water-Depth-Detection?style=flat-square)
![Issues](https://img.shields.io/github/issues/itzdineshx/Water-Depth-Detection?style=flat-square)
![Repo size](https://img.shields.io/github/repo-size/itzdineshx/Water-Depth-Detection?style=flat-square)
![Last commit](https://img.shields.io/github/last-commit/itzdineshx/Water-Depth-Detection?style=flat-square)

**Project:** An Arduino-based system that measures water depth using an ultrasonic sensor, logs/communicates readings, and controls a pump or valve automatically when thresholds are crossed.

**Table of Contents**
- **Overview**
- **Features**
- **Hardware**
- **Wiring & Photos**
- **Software**
- **Architecture**
- **Getting Started**
- **Usage**
- **Contributing & Images**

**Overview**

This project demonstrates a compact water-level monitoring and control system using an ultrasonic distance sensor (e.g., HC-SR04) and an Arduino-compatible microcontroller. It can drive a relay for a pump or provide readings to a connected display, logger, or cloud service.

**Features**
- Real-time water depth measurement using ultrasonic sensing
- Threshold-based automatic pump/valve control
- Simple Arduino sketch ([water-depth.ino](water-depth.ino)) that is easy to adapt
- Optional telemetry to MQTT/cloud or serial logging

**Hardware**
- Microcontroller: Arduino Uno / Nano / ESP8266 / ESP32 (adjust code for ESP boards)
- Sensor: HC-SR04 ultrasonic distance sensor (or similar)
- Relay module to control pump or valve (or MOSFET for low-voltage pumps)
- Power supply appropriate for pump and controller
- Wires, protoboard or PCB, enclosure

**Wiring & Photos**

Included project images (photo and the wiring/connection diagram) are shown below.

![Project Overview](assets/overview.png)

![Connection Diagram / Wiring](assets/wiring.png)

**Software**

The Arduino sketch is in [water-depth.ino](water-depth.ino). Key configuration points:
- Define the trigger/echo pins for the ultrasonic sensor
- Set the relay control pin and active state
- Configure depth thresholds (e.g., 'low' and 'high' water levels)
- (Optional) Enable serial output or MQTT publishing for telemetry

**Architecture**

High-level flow (Mermaid):

```mermaid
flowchart LR
	Sensor[Ultrasonic Sensor\n(HC-SR04)]
	MCU[MCU\n(Arduino)]
	Relay[Relay / Pump Control]
	Logger[Serial / SD / MQTT]
	UI[Mobile / Web App (optional)]

	Sensor --> MCU
	MCU --> Relay
	MCU --> Logger
	Logger --> UI
```

Notes:
- The MCU reads distance from the sensor, calculates depth, and compares it to configured thresholds. When limits are exceeded, it toggles the relay to run/stop a pump.
- Replace `Logger` with an MQTT broker or cloud endpoint for remote monitoring.

**Getting Started**

1. Install the Arduino IDE or PlatformIO.
2. Open the sketch: [water-depth.ino](water-depth.ino).
3. Edit pins and thresholds near the top of the sketch to match your wiring and tank geometry.
4. Select the correct board and port in the IDE and upload the sketch.

Example: basic serial output to verify sensor readings

1. Open the Serial Monitor at the baud rate defined in the sketch.
2. Observe distance/depth readings and test relay activation by simulating depth values.

**Usage Tips**
- Secure the ultrasonic sensor so it's orthogonal to the water surface to avoid false readings.
- Add filtering (median or moving average) if readings fluctuate.
- Add hysteresis to the pump control logic to avoid rapid on/off cycling.

**Contributing**

- Contributions welcome — open issues or PRs.
- To add or replace images, include them at the repository root or in an `assets/` folder and update the README image paths accordingly.
