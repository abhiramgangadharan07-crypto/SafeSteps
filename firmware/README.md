# Safe Steps Firmware

ESP32 Arduino firmware for the Safe Steps assistive navigation system.

> The firmware is automatically compiled by GitHub Actions on every push/PR
> (`../.github/workflows/compile.yml`) — a green badge in the main README means
> the code builds.

## Project Structure

```
firmware/
├── SafeSteps.ino   # Main program (no editing required for normal use)
└── config.h        # ALL settings: Wi-Fi, Telegram, pins, distances, language
```

## Requirements

- **Board:** ESP32 dev board (e.g. DOIT ESP32 DEVKIT V1)
- **Arduino IDE:** version 2.x recommended
- **ESP32 board support:** install from the Arduino Boards Manager using URL:
  `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
- **Libraries** (via Library Manager):
  - `UniversalTelegramBot` by Brian Lough
  - `ArduinoJson` by Benoit Blanchon (required by UniversalTelegramBot)
  - `WiFi` and `WiFiClientSecure` are built into the ESP32 core

## Flashing Steps

1. Open `SafeSteps.ino` in Arduino IDE (keep `config.h` in the same folder).
2. Edit `config.h` and fill in:
   - `WIFI_SSID` / `WIFI_PASSWORD`
   - `BOT_TOKEN` and `CHAT_ID` (see `../docs/telegram-setup.md`)
   - Optionally tune distance thresholds / language (`ALERT_LANGUAGE`)
3. Select your ESP32 board under **Tools → Board → ESP32 Arduino** (e.g. `DOIT ESP32 DEVKIT V1`) and the correct COM port.
4. Click **Upload**.
5. Open **Serial Monitor** at `115200` baud. You should see:

```
==========================
SAFE STEPS
Starting system...
==========================
Connecting to Wi-Fi...
Wi-Fi connected!
IP Address: 192.168.x.x
Safe Steps ready.
Distance: 120.43 cm
```

## Configuring the Settings

Everything is tunable in `config.h`:

| Setting | Default | Meaning |
|---|---|---|
| `TRIG_PIN` / `ECHO_PIN` | 4 / 5 | HC-SR04 trigger / echo pins |
| `MOTOR_PIN` | 2 | Vibration motor transistor base |
| `MAX_DETECTION_DISTANCE` | 180 cm | Above this: no vibration |
| `VOICE_ALERT_DISTANCE` | 80 cm | At/below this: Telegram voice alert |
| `VIBRATION_LEVEL_1..4` | 150/100/80/50 cm | Heartbeat stage thresholds |
| `INTERVAL_VERY_FAR..VERY_NEAR` | 900/600/400/250/120 ms | Pulse toggle period per stage |
| `SENSOR_INTERVAL` | 50 ms | How often the sensor is read |
| `MESSAGE_COOLDOWN` | 5000 ms | Minimum gap between Telegram messages |
| `ALERT_LANGUAGE` | 1 | 1 = English, 2 = Malayalam |

## Heartbeat Vibration Stages

| Distance | Pulse interval | Rhythm |
|---|---|---|
| 150–180 cm | 900 ms | 2...2...2...2... |
| 100–150 cm | 600 ms | 2..2..2..2.. |
| 80–100 cm | 400 ms | 2.2.2.2.2. |
| 50–80 cm | 250 ms | 2 2 2 2 |
| < 50 cm | 120 ms | very rapid pulses |

The motor toggles ON/OFF every interval, creating a heartbeat-like pulse. It
never runs continuously, even at very close range — only faster.

## Adding More Languages

1. In `config.h`, add the translated strings (e.g. `MSG_DANGER_HI`, `MSG_WARNING_HI`).
2. Extend `getAlertMessage()` in `SafeSteps.ino` with the new language code.
3. Set `ALERT_LANGUAGE` to the new value.

The smartphone voice output language is configured separately in MacroDroid /
Android TTS (see `../docs/macrodroid-setup.md`).

For tuning thresholds to your environment, see
[`../docs/sensor-calibration.md`](../docs/sensor-calibration.md).