# Telegram Setup Guide

How to create the Telegram bot and connect it to the Safe Steps firmware.

---

## 1. Create the Bot (BotFather)

1. Open Telegram and search for **@BotFather** (the official bot).
2. Start a chat and send:
   ```
   /newbot
   ```
3. Follow the prompts:
   - Choose a **name** for the bot (e.g. `Safe Steps`)
   - Choose a **username** ending in `bot` (e.g. `SafeSteps_Bot`)
4. BotFather replies with a **HTTP API token**, for example:
   ```
   1234567890:AAHf...your_token...
   ```
   Copy this token — it goes into `firmware/config.h` as `BOT_TOKEN`.

> Never share your token publicly. It allows anyone to control your bot.

---

## 2. Get Your Chat ID

The firmware sends messages to a specific chat. To find your chat ID:

1. In Telegram, search for **your bot** by username and press **Start**
   (send any message, e.g. `hi`).
2. Open this URL in a browser, replacing `<TOKEN>` with your token:
   ```
   https://api.telegram.org/bot<TOKEN>/getUpdates
   ```
3. You should see JSON output. Look for the `"chat"` object:
   ```json
   {"update_id":..., "message":{"chat":{"id": 123456789, ...}}}
   ```
   The `"id"` value is your **chat ID**. It goes into `firmware/config.h` as
   `CHAT_ID`.

> If the result is empty, send another message to the bot and refresh.

---

## 3. Configure the Firmware

In `firmware/config.h`:

```cpp
#define BOT_TOKEN "1234567890:AAHf...your_token..."
#define CHAT_ID "123456789"
```

Also set your Wi-Fi credentials:

```cpp
const char* WIFI_SSID = "YourWiFiName";
const char* WIFI_PASSWORD = "YourWiFiPassword";
```

---

## 4. Test the Bot

1. Flash the firmware (see `../firmware/README.md`).
2. Open the Serial Monitor — it should show `Wi-Fi connected!` and
   `Safe Steps ready.`
3. Move an obstacle to within 80 cm of the sensor.
4. Your Telegram chat should receive a message:
   - `WARNING: Obstacle detected nearby` (50–80 cm)
   - `DANGER: Obstacle very close` (< 50 cm)
5. Messages are limited to one per **5 seconds** (the cooldown in `config.h`).

---

## 5. Changing the Alert Language

- In `firmware/config.h`, set `ALERT_LANGUAGE`:
  - `1` = English
  - `2` = Malayalam
- Add new languages in `config.h` and extend `getAlertMessage()` in
  `SafeSteps.ino`.
- The **spoken** language of the alerts is set on the phone (Android TTS /
  MacroDroid) — see `macrodroid-setup.md`.

---

## Notes

- Telegram requires an internet connection on the ESP32; the sensor/vibration
  system still works while Wi-Fi is down.
- The bot must have received a `/start` from your chat once, or Telegram will
  reject messages to that chat.
- The firmware uses `client.setInsecure()` (HTTPS without certificate
  validation) to keep the prototype simple.