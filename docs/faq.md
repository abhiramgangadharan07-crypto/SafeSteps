# FAQ

Frequently asked questions about Safe Steps.

---

## How far can it detect?

The default detection range is up to **180 cm**, and readings between 2 and
400 cm are accepted by the firmware. Beyond ~180 cm the system simply stays
silent (no vibration, no alerts).

## How accurate is the distance?

The HC-SR04 has roughly ±3 cm accuracy on flat, perpendicular surfaces and is
less reliable on angled, soft, or shiny objects. That is fine for the
heartbeat feedback system — the user reacts to the **rhythm**, not to a
precise number.

## Why heartbeat pulses instead of continuous vibration?

Continuous vibration gives no information about distance — it just says
"something is there". The pulse rhythm encodes the distance: slow pulses mean
far, fast pulses mean close. The system also intentionally never runs the
motor continuously, so every distance level stays distinguishable.

## Why Telegram and MacroDroid instead of a dedicated app?

Telegram is free, already installed on most phones, and its notifications can
be automated with MacroDroid — no app development needed. This keeps the
project low-cost and easy to reproduce.

## How fast are the alerts?

WARNING/DANGER messages are sent at most **once per 5 seconds** (the
`MESSAGE_COOLDOWN` setting). The vibration feedback is immediate; the voice
alert depends on internet latency and notification processing.

## Does it work without internet?

The vibration feedback works offline. Telegram alerts and voice notifications
need an internet connection on both the ESP32 and the phone. Future versions
plan offline voice alerts (see the README roadmap).

## How do I add another language?

Two places:

1. **Message text** — add the translated strings in `firmware/config.h` and
   extend `getAlertMessage()` in `SafeSteps.ino`.
2. **Spoken voice** — install the TTS language on the Android phone and select
   it in MacroDroid / Android TTS settings.

## How long does the battery last?

A typical 10 000 mAh power bank powers the ESP32 for many hours of continuous
use. Power consumption is roughly 150–300 mA depending on motor activity.

## Can it detect stairs or holes?

No. The HC-SR04 detects objects **in front of** the sensor. Stairs, holes,
and drop-offs below the sensor level are not detected — always use a cane or
guide on steps.

## Can I wear it in the rain?

Not yet. The prototype is breadboard-based with an exposed circuit. A
waterproof enclosure and custom PCB are planned for a future version.

## Is this a medical device?

No. Safe Steps is an experimental assistive prototype distributed for
educational purposes. It is not certified as a medical device and must not be
used as a substitute for established mobility aids.

## Where can I get help?

Open an issue on the GitHub repository, or read
[`docs/troubleshooting.md`](troubleshooting.md) for the most common problems.