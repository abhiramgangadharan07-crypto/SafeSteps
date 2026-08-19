# Safe Steps

**Smart Assistive Navigation System for Visually Impaired Individuals**

[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)
[![Platform: ESP32 | Arduino](https://img.shields.io/badge/Platform-ESP32%20%7C%20Arduino-00979D?logo=arduino&logoColor=white)](firmware/)
[![Sensor: HC-SR04](https://img.shields.io/badge/Sensor-HC--SR04-16a34a)](docs/wiring.md)
[![Telegram Notifications](https://img.shields.io/badge/Telegram-Notifications-26A5E4?logo=telegram&logoColor=white)](docs/telegram-setup.md)
[![Firmware Compile](https://github.com/abhiramgangadharan07-crypto/SafeSteps/actions/workflows/compile.yml/badge.svg)](https://github.com/abhiramgangadharan07-crypto/SafeSteps/actions/workflows/compile.yml)

Safe Steps is a low-cost wearable assistive device that helps visually impaired
individuals detect obstacles and move more safely and independently. It uses an
ESP32 and an HC-SR04 ultrasonic sensor to continuously measure the distance to
objects in front of the user, and communicates that distance through
heartbeat-inspired **vibration pulses** and **voice alerts** sent to a
smartphone via Telegram.

> **Disclaimer:** Safe Steps is a prototype and an experimental assistive
> device. It is **NOT** a replacement for a white cane, guide dog, or any other
> established mobility aid.

---

## Table of Contents

- [Features](#features)
- [How It Works](#how-it-works)
- [Heartbeat Vibration System](#heartbeat-vibration-system)
- [Voice Alert System](#voice-alert-system)
- [Hardware Components](#hardware-components)
- [Tools & Software](#tools--software)
- [Physical Arrangement](#physical-arrangement)
- [Repository Structure](#repository-structure)
- [Getting Started](#getting-started)
- [Innovation](#innovation)
- [Limitations](#limitations-current-prototype)
- [Future Improvements](#future-improvements)
- [License](#license)

---

## Features

- Continuous obstacle detection up to 180 cm in front of the user
- Heartbeat-inspired vibration feedback — the closer the obstacle, the faster the pulse
- Voice alerts (WARNING / DANGER) via Telegram when an obstacle is critically close
- Telegram message cooldown to prevent notification spam
- Multilingual voice support (English / Malayalam, easily extended)
- Wi-Fi communication with automatic reconnection
- Powered by a portable USB power bank — fully wearable

---

## How It Works

```mermaid
flowchart TD
    A["Obstacle"] --> B["HC-SR04<br/>Ultrasonic Sensor"]
    B --> C["ESP32<br/>Distance Calculation"]
    C --> D["Vibration Motor<br/>Heartbeat Pulses"]
    C --> E["Wi-Fi<br/>Telegram Alert"]
    E --> F["Smartphone<br/>Telegram Notification"]
    F --> G["MacroDroid<br/>Trigger + TTS"]
    G --> H["Text-to-Speech<br/>Voice Alert"]
    H --> I["TWS Earbuds"]
    D --> J["User"]
    I --> J
```

### Heartbeat Vibration System

Instead of a display showing "65 cm", the distance is converted into an
intuitive physical rhythm:

| Distance | Pulse interval | Rhythm |
|---|---|---|
| 150–180 cm | 900 ms | `2...2...2...2...` |
| 100–150 cm | 600 ms | `2..2..2..2..` |
| 80–100 cm | 400 ms | `2.2.2.2.2.` |
| 50–80 cm | 250 ms | rapid pulses |
| < 50 cm | 120 ms | very rapid pulses |

The motor toggles ON/OFF every interval, creating a heartbeat-like pulse. The
system intentionally avoids continuous vibration — the changing **rhythm**
itself tells the user the obstacle is getting closer.

### Voice Alert System

When an obstacle enters the critical range (≤ 80 cm), the ESP32 sends a
Telegram message:

- `WARNING: Obstacle detected nearby` (50–80 cm)
- `DANGER: Obstacle very close` (< 50 cm)

Messages are limited by a 5-second cooldown. MacroDroid on the Android phone
detects the Telegram notification and converts it into speech through the
device's Text-to-Speech engine, which can be set to any language.

---

## Hardware Components

| Component | Purpose |
|---|---|
| ESP32 dev board | Main controller (sensing, vibration, Wi-Fi/Telegram) |
| HC-SR04 ultrasonic sensor | Detects obstacles, measures distance |
| Coin vibration motor | Heartbeat tactile feedback |
| BC548B transistor | Switches the vibration motor safely |
| Resistors | ECHO voltage divider + transistor base control |
| Power bank (5 V USB) | Portable power supply |
| Breadboard + jumper wires | Prototype wiring |
| Android smartphone | Telegram notifications + voice alerts |
| TWS earbuds | Audio output to the user |

Full parts list: [`hardware/bill-of-materials.md`](hardware/bill-of-materials.md)

---

## Tools & Software

| Tool | Role |
|---|---|
| Arduino IDE | Flashing the ESP32 + Serial Monitor debugging |
| Telegram | Messaging channel (bot + phone app) |
| MacroDroid | Android automation: notification → text-to-speech |
| Android Text-to-Speech | Voice output (language adjustable) |
| GitHub Actions | Automatic firmware compile check (CI) |

---

## Physical Arrangement

```
Chest:     Safe Steps circuit (ESP32 + sensor + motor)
Pocket:    Power bank
Ear:       TWS earbuds
Pocket:    Smartphone (notifications + voice)
```

The ultrasonic sensor faces forward, in the walking direction.

See [`docs/usage-guide.md`](docs/usage-guide.md) for wearing and daily-use
instructions.

---

## Repository Structure

```
SafeSteps/
├── README.md                     # This file
├── LICENSE                       # MIT license
├── .github/
│   └── workflows/
│       └── compile.yml           # CI: compiles firmware on push/PR
├── firmware/
│   ├── SafeSteps.ino             # ESP32 main program
│   ├── config.h                  # All settings (Wi-Fi, Telegram, thresholds)
│   └── README.md                 # Flashing guide + threshold reference
├── docs/
│   ├── wiring.md                 # Circuit connections + diagram
│   ├── telegram-setup.md         # Bot creation + chat ID
│   ├── macrodroid-setup.md       # Voice alert automation
│   ├── sensor-calibration.md     # Tuning thresholds and filtering readings
│   ├── usage-guide.md            # Wearing, daily use, charging
│   ├── faq.md                    # Frequently asked questions
│   └── troubleshooting.md        # Common issues + fixes
└── hardware/
    └── bill-of-materials.md      # Parts list
```

---

## Getting Started

1. **Build the circuit** — see [`docs/wiring.md`](docs/wiring.md)
2. **Set up Telegram** — see [`docs/telegram-setup.md`](docs/telegram-setup.md)
3. **Flash the firmware** — see [`firmware/README.md`](firmware/README.md)
4. **Set up voice alerts** — see [`docs/macrodroid-setup.md`](docs/macrodroid-setup.md)
5. **Tune the system** — see [`docs/sensor-calibration.md`](docs/sensor-calibration.md)

---

## Innovation

The main idea behind Safe Steps is not simply obstacle detection — it is the
way obstacle distance is **communicated**. Instead of numbers, the system
converts distance into an intuitive heartbeat rhythm (`slow → faster → very
fast`) that the user understands naturally through touch. Combined with voice
assistance, this creates a multimodal navigation system:

**Touch + Sound + Distance Sensing + Wireless Communication**

---

## Limitations (Current Prototype)

- HC-SR04 can give inaccurate readings on angled surfaces, soft materials, or
  in noisy environments
- False obstacle detection, delayed responses, and inconsistent readings were
  observed during development
- Continuous Telegram notifications had to be limited by a cooldown
- Wi-Fi communication can occasionally drop
- Breadboard wiring is bulky and exposed

See [`docs/troubleshooting.md`](docs/troubleshooting.md) for details and fixes.

---

## Future Improvements

- ToF / LiDAR sensors for accuracy
- Multiple sensors (left / center / right)
- AI-based object recognition
- GPS navigation
- Custom PCB, waterproof enclosure, integrated rechargeable battery
- Bluetooth Low Energy communication
- Offline voice alerts
- Detection of stairs, drop-offs, and overhead obstacles
- Dedicated smartphone application
- Improved vibration patterns for different obstacle types

---

## License

MIT — see [`LICENSE`](LICENSE)