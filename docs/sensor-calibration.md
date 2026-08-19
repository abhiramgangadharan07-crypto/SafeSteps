# Sensor Calibration Guide

How to tune Safe Steps for your environment: distance thresholds, pulse
intervals, and reading reliability.

---

## 1. Where to Tune

Everything lives in `firmware/config.h`:

| Setting | Default | Meaning |
|---|---|---|
| `MAX_DETECTION_DISTANCE` | 180 cm | Above this: no vibration at all |
| `VOICE_ALERT_DISTANCE` | 80 cm | At/below this: Telegram voice alert |
| `VIBRATION_LEVEL_1` | 150 cm | Start of slow heartbeat |
| `VIBRATION_LEVEL_2` | 100 cm | Medium heartbeat |
| `VIBRATION_LEVEL_3` | 80 cm | Fast heartbeat |
| `VIBRATION_LEVEL_4` | 50 cm | Very fast heartbeat (danger) |
| `INTERVAL_VERY_FAR` | 900 ms | Pulse toggle period for level 1 |
| `INTERVAL_FAR` | 600 ms | Pulse toggle period for level 2 |
| `INTERVAL_MEDIUM` | 400 ms | Pulse toggle period for level 3 |
| `INTERVAL_NEAR` | 250 ms | Pulse toggle period for level 4 |
| `INTERVAL_VERY_NEAR` | 120 ms | Pulse toggle period for danger |
| `SENSOR_INTERVAL` | 50 ms | Reading rate (keep ≤ 50 ms) |
| `MESSAGE_COOLDOWN` | 5000 ms | Min. gap between Telegram messages |

---

## 2. Calibration Procedure

1. **Baseline check** — place the device on a table with an open area in
   front. Watch the Serial Monitor (115200 baud):
   - Empty space should read `> 180 cm` or `No valid obstacle detected`.
   - Wave a hand at known distances (25 / 50 / 100 / 150 cm) and verify the
     printed values roughly match.
2. **Thresholds** — adjust `VIBRATION_LEVEL_1..4` to the distances that feel
   right for the user's walking speed and environment:
   - Walking indoors slowly → thresholds can be closer.
   - Walking outdoors faster → start vibrating earlier (raise level 1–3).
3. **Intervals** — each interval is the **full on+off cycle**. If the pulse
   feels too slow, halve the interval (e.g. 600 → 300). If it feels nervous,
   increase it.
4. **Voice alert** — set `VOICE_ALERT_DISTANCE` to the distance where the user
   wants to hear a spoken warning (default 80 cm).
5. **Cooldown** — keep `MESSAGE_COOLDOWN` ≥ 3000 ms; lower values make the
   phone chatter.

---

## 3. Improving Reading Reliability

The HC-SR04 is inexpensive but noisy. A simple **moving average** over the
last few valid readings smooths the output. Add this to
`firmware/SafeSteps.ino`:

```cpp
const int FILTER_SAMPLES = 5;
float filterBuffer[FILTER_SAMPLES] = {0};
int filterIndex = 0;

float filterDistance(float distance) {
  filterBuffer[filterIndex] = distance;
  filterIndex = (filterIndex + 1) % FILTER_SAMPLES;

  float sum = 0;
  int count = 0;
  for (int i = 0; i < FILTER_SAMPLES; i++) {
    if (filterBuffer[i] > 0) { sum += filterBuffer[i]; count++; }
  }
  return (count > 0) ? sum / count : -1;
}
```

Then in `loop()`, replace the raw value before using it:

```cpp
distance = filterDistance(distance);
```

Larger `FILTER_SAMPLES` = smoother but slightly slower response. 3–5 is a
good compromise.

---

## 4. Verification Checklist

Run this before relying on the device during a walk:

- [ ] Serial Monitor shows stable values for a static obstacle
- [ ] No vibration with empty space in front (> 180 cm)
- [ ] Pulse rhythm accelerates clearly as the obstacle approaches
- [ ] No vibration at all when the reading is invalid (`-1`)
- [ ] Telegram WARNING arrives at ~80 cm, DANGER below ~50 cm
- [ ] No more than one Telegram message per 5 s
- [ ] Wi-Fi reconnects automatically after the router is restarted
- [ ] Motor never runs continuously, even at < 50 cm
- [ ] Voice alert is heard through the earbuds within a few seconds