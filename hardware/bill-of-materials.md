# Bill of Materials (BOM)

Parts needed to build the Safe Steps prototype. Quantities are per unit.

| # | Component | Qty | Notes |
|---|---|---|---|
| 1 | ESP32 development board | 1 | e.g. DOIT ESP32 DEVKIT V1; any ESP32 with Wi-Fi works |
| 2 | HC-SR04 ultrasonic sensor | 1 | 5 V supply, ECHO needs voltage divider |
| 3 | Coin vibration motor | 1 | Small 3–5 V motor |
| 4 | BC548B NPN transistor | 1 | Switches the motor from GPIO 2 |
| 5 | Resistor (base) | 1 | 1 kΩ typical, GPIO 2 → BC548B base |
| 6 | Resistor (voltage divider R1) | 1 | 1 kΩ or 10 kΩ, HC-SR04 ECHO → GPIO 5 |
| 7 | Resistor (voltage divider R2) | 1 | 2 kΩ or 20 kΩ, GPIO 5 → GND |
| 8 | Diode 1N4007 (recommended) | 1 | Flyback protection across the motor |
| 9 | Capacitor 0.1 µF (optional) | 1 | Noise suppression across the motor |
| 10 | Breadboard | 1 | Prototype wiring |
| 11 | Jumper wires | ~15 | Male–male, various lengths |
| 12 | Power bank (5 V USB) | 1 | Rechargeable, powers the ESP32 |
| 13 | Micro-USB / USB-C cable | 1 | Power bank → ESP32 |
| 14 | Android smartphone | 1 | Telegram + MacroDroid voice alerts |
| 15 | TWS wireless earbuds | 1 pair | Voice alert output |

## Pin Summary (matches `firmware/config.h`)

| Signal | ESP32 pin | Destination |
|---|---|---|
| TRIG | GPIO 4 | HC-SR04 TRIG |
| ECHO | GPIO 5 | HC-SR04 ECHO via voltage divider (R1/R2) |
| MOTOR | GPIO 2 | BC548B base via 1 kΩ |
| 5 V | VIN/5V | HC-SR04 VCC, motor supply |
| GND | GND | Common ground for all |

See `../docs/wiring.md` for the full circuit.

## Future Revision Notes

For a wearable final version, consider replacing the breadboard with a custom
PCB, an integrated rechargeable battery, a ToF/LiDAR sensor, and a waterproof
enclosure.