# Troubleshooting Guide

Common issues observed during Safe Steps development, with likely causes and
fixes.

---

## 1. False Obstacle Detection (no object present)

**Symptoms:** Vibration and alerts trigger when nothing is in front of the sensor.

**Likely causes:**

- Angled or soft surfaces (clothing, curtains) reflecting weakly
- Electrical noise from the vibration motor coupling into the ECHO wire
- Multiple reflections (e.g. narrow corridor walls)
- Sensor mounted at an angle or partially blocked

**Fixes:**

- Keep ECHO/TRIG wires short and away from the motor wiring
- Add a 0.1 µF capacitor across the motor terminals (or use the flyback diode
  from `wiring.md`)
- Mount the sensor flat, facing forward, with no clothing in front of it
- Add a small moving-average filter in `readDistance()` (average 3–5 readings)
- The firmware already rejects readings < 2 cm and > 400 cm as invalid

---

## 2. Delayed Sensor Response

**Symptoms:** Distance updates feel slow; the motor rhythm lags behind movement.

**Likely causes:**

- Blocking code: `WiFi.disconnect()/begin()` + `delay(1000)` in `loop()`
- Slow HTTPS calls to Telegram on the main loop
- `pulseIn()` timeout (25 ms) adds latency per failed read

**Fixes:**

- Keep `SENSOR_INTERVAL` at 50 ms or lower
- Reconnect Wi-Fi only when it has been down for a sustained period
- For a cleaner design, move Telegram sending to a separate FreeRTOS task so
  sensing never waits on the network

---

## 3. Inconsistent Ultrasonic Readings

**Symptoms:** Distance jumps between values; motor rhythm changes randomly.

**Likely causes:**

- HC-SR04 accuracy limits (±3 cm typical, worse on soft/angled targets)
- Power supply noise (motor starting/stopping)
- Sensor echoes from the body/ground

**Fixes:**

- Filter readings: average 3–5 consecutive valid samples
- Stabilize power: keep the motor on a separate branch of the 5 V rail and add
  bulk capacitance (100–470 µF) near the motor
- Consider a ToF/LiDAR sensor for the next revision

---

## 4. Vibration Speed Does Not Match Distance

**Symptoms:** Vibration feels wrong for the actual distance.

**Likely causes:**

- Thresholds or intervals not tuned for your environment
- Wrong units (config values are in **cm** for distances, **ms** for intervals)

**Fixes:**

- Tune in `firmware/config.h`:
  - `VIBRATION_LEVEL_1..4` = distance thresholds (cm)
  - `INTERVAL_VERY_FAR..VERY_NEAR` = pulse toggle period (ms)
- The pulse interval is the full on+off cycle; halve the value for a noticeably
  faster rhythm

---

## 5. Continuous / Repeated Telegram Notifications

**Symptoms:** The phone receives many messages per minute.

**Likely causes:**

- `MESSAGE_COOLDOWN` set too low
- The WARNING/DANGER path being evaluated every 50 ms read cycle

**Fixes:**

- `MESSAGE_COOLDOWN` defaults to 5000 ms (one message per 5 s) — increase if
  still too chatty
- Alerts only trigger when `distance <= VOICE_ALERT_DISTANCE` (80 cm) — check
  you didn't raise that value in `config.h`

---

## 6. Wi-Fi Keeps Dropping / Won't Reconnect

**Symptoms:** Serial Monitor loops `Wi-Fi disconnected. Reconnecting...`, or
the device never connects.

**Likely causes:**

- Weak signal / distant router
- Power supply instability while the motor runs
- Wrong SSID/password in `config.h`

**Fixes:**

- Flash the device near the router for the first test
- Use a phone hotspot instead of a distant router
- Confirm `WIFI_SSID` / `WIFI_PASSWORD` in `config.h`
- The reconnect logic in `loop()` already handles drops automatically — it can
  take a few seconds to recover

---

## 7. Telegram Messages Never Arrive

**Symptoms:** Serial shows `Telegram: ...` but the phone gets nothing.

**Likely causes:**

- `BOT_TOKEN` or `CHAT_ID` wrong
- You never pressed **Start** on the bot chat
- No internet on the ESP32 or phone

**Fixes:**

- Re-check both values in `config.h` (see `telegram-setup.md`)
- Open the bot chat and send `/start` once
- Watch the Serial Monitor for `Wi-Fi connected!` before testing

---

## 8. Voice Alerts Don't Play

**Symptoms:** Telegram notification appears, but no sound from the earbuds.

**Likely causes:**

- MacroDroid macro disabled or missing permissions
- Telegram notifications hidden
- TTS language pack not installed

**Fixes:**

- See the troubleshooting table in `macrodroid-setup.md`

---

## 9. Prototype Wiring Is Bulky / Exposed

Breadboard and jumper wires are expected during prototyping. For a wearable
version:

- Move the circuit to a small perfboard or custom PCB
- Use a proper enclosure (3D-printed box) with a cutout for the sensor
- Shorten and strain-relieve all cables