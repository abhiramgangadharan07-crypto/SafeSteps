# Wiring Guide

Complete circuit connections for the Safe Steps prototype. All values match the
pins defined in `firmware/config.h`.

---

## 1. HC-SR04 Ultrasonic Sensor → ESP32

| HC-SR04 pin | Connect to | Notes |
|---|---|---|
| VCC | 5 V | Powered from the ESP32 5 V rail (power bank) |
| TRIG | ESP32 **GPIO 4** | Trigger input of the sensor |
| ECHO | ESP32 **GPIO 5** (via voltage divider) | See below |
| GND | GND (common ground) | |

### ECHO Voltage Divider (Important)

The HC-SR04 ECHO output is 5 V logic, but the ESP32 GPIO inputs tolerate only
3.3 V. The ECHO signal **must** be reduced with a two-resistor voltage divider:

```
HC-SR04 ECHO ──┬── R1 ──┬── ESP32 GPIO 5
               │        │
              GND     R2 ─┘ (to GND)
```

Typical values (select per your measurements, aim for ~3.3 V on GPIO 5):

| Divider | R1 (between ECHO and GPIO) | R2 (GPIO to GND) | Output ≈ |
|---|---|---|---|
| 1:2 | 1 kΩ | 2 kΩ | 3.33 V |
| 1:2 | 10 kΩ | 20 kΩ | 3.33 V |

`V_out = 5 V × R2 / (R1 + R2)`

---

## 2. Vibration Motor Driver (BC548B)

The ESP32 GPIO cannot supply the motor's operating current directly. A BC548B
NPN transistor switches the motor instead.

| Component | Connect to |
|---|---|
| ESP32 **GPIO 2** | BC548B **base** via a base resistor (1 kΩ typical) |
| BC548B **collector** | One motor terminal |
| Motor other terminal | 5 V |
| BC548B **emitter** | GND |
| Motor terminals | Optional 1N4007 flyback diode across them (cathode to 5 V) to suppress voltage spikes from the motor |

```
     5V ──┬──────────────┐
          │             ┌┴┐  (flyback diode,
        MOTOR +         └┬┘   cathode toward 5V)
          │
      MOTOR − ──── BC548B collector
                  │
        GPIO 2 ──[1kΩ]── BC548B base
                  │
          BC548B emitter ── GND
```

The firmware toggles GPIO 2 to produce the heartbeat pulse pattern. The
resistor value between GPIO and base can be adjusted; 1 kΩ is a safe starting
point for a small coin motor.

---

## 3. Power

- The ESP32 is powered from a **5 V USB power bank** via its USB port (or VIN).
- The HC-SR04 VCC and the motor (through the transistor) use the 5 V rail.
- **All grounds must be common** — ESP32 GND, HC-SR04 GND, and transistor
  emitter all connect to the same GND rail.

---

## 4. Complete Pin Summary

| Signal | ESP32 pin | Goes to |
|---|---|---|
| TRIG | GPIO 4 | HC-SR04 TRIG |
| ECHO | GPIO 5 | HC-SR04 ECHO (via voltage divider) |
| MOTOR | GPIO 2 | BC548B base (via 1 kΩ resistor) |
| VCC | 5 V | HC-SR04 VCC, motor supply |
| GND | GND | HC-SR04 GND, transistor emitter |

---

## 5. Build Notes

- Prototype uses a breadboard and jumper wires; a compact PCB is recommended
  for a wearable version.
- Keep the sensor wires short and away from the motor to reduce electrical
  noise (noise causes false readings).
- Mount the sensor so it faces forward, in the walking direction, with nothing
  (clothing, straps) in front of it.
- Double-check polarity of the vibration motor and flyback diode before
  powering on.