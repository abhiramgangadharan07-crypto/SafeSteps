# Usage Guide

How to wear and use Safe Steps day to day.

---

## 1. Wearing the Device

```
Chest:     Safe Steps circuit (ESP32 + sensor + motor)
Pocket:    Power bank
Ear:       TWS earbuds
Pocket:    Smartphone (notifications + voice)
```

- **Sensor direction:** the ultrasonic sensor must face **forward**, in the
  walking direction. Nothing (clothing, straps, bags) should cover the sensor
  face — it will produce false or no readings.
- **Chest mount:** a lanyard or a strap-mounted pouch works well. Keep the
  circuit stable — swinging changes the sensing direction.
- **Power bank:** inside the pocket; the USB cable should be routed so it does
  not pull on the circuit.
- **Earbuds:** keep them connected to the phone so voice alerts are heard
  clearly.

---

## 2. Daily Use

1. Charge the power bank (and earbuds) overnight.
2. Start the phone hotspot (or be near the home Wi-Fi) — Telegram alerts need
   internet.
3. Connect the power bank to the ESP32; the motor does a power-up silence —
   the device is ready when the Serial Monitor shows `Safe Steps ready.`
   (or simply when vibration responds to an obstacle).
4. Walk normally. The heartbeat rhythm tells you how close the nearest
   obstacle is.
5. On a warning/danger alert, stop and use your cane or look around — the
   device detects what is **in front**, not everything around you.

---

## 3. Interpreting the Feedback

| You feel | Meaning |
|---|---|
| No vibration | Clear path (> 180 cm) or no valid reading |
| Slow, relaxed pulses | Obstacle 100–180 cm ahead |
| Medium pulses | Obstacle 80–100 cm ahead |
| Fast pulses | Obstacle 50–80 cm ahead |
| Very fast pulses + voice | Obstacle < 50 cm — STOP |

The rhythm, not the exact number, is the information.

---

## 4. Charging and Battery Life

- The ESP32 + sensor draw roughly 150–300 mA depending on the motor activity.
  A typical 10 000 mAh power bank lasts many hours of continuous use.
- When the phone shows no notifications for a long time, check the power bank
  battery level and the Wi-Fi connection.
- Do not charge and wear the device in heavy rain — the prototype enclosure is
  not waterproof.

---

## 5. Caring for the Sensor

- Wipe dust from the two sensor transducers (the round "eyes") with a soft,
  dry cloth.
- Avoid letting the sensor face a wall/floor directly when idle — it may read
  the surface and keep vibrating.
- Re-check calibration (`sensor-calibration.md`) after mounting changes — a
  tilted sensor reads shorter distances.

---

## 6. Safety Notes

- Safe Steps is an **assistive prototype**, not a substitute for a white cane,
  guide dog, or other established mobility aid.
- The HC-SR04 may miss soft, angled, or low-contrast objects (e.g. clothing
  racks, glass doors, descending stairs).
- Do not rely on it on stairs or drop-offs — it detects obstacles in front,
  not holes or steps below.
- If the device behaves strangely (constant vibration, no alerts), stop and
  check the Serial Monitor before continuing.