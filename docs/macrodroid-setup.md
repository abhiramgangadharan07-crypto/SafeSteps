# MacroDroid Setup Guide (Voice Alerts)

MacroDroid converts the incoming Telegram notification into a spoken voice
alert on the Android smartphone. The audio plays through the phone's speaker
or your connected TWS earbuds.

```mermaid
flowchart LR
    A["ESP32"] -->|"Telegram API"| B["Telegram Server"]
    B -->|"Notification"| C["Android Smartphone"]
    C --> D["MacroDroid<br/>Trigger: Notification Received"]
    D --> E["Action: Text-to-Speech"]
    E --> F["TWS Earbuds"]
```

---

## 1. Install and Prepare

1. Install **MacroDroid** from the Google Play Store.
2. Install **Telegram** and complete the bot setup from `telegram-setup.md`.
3. Make sure Telegram notifications are **enabled** for your bot chat
   (Telegram settings → Notifications). MacroDroid reacts to the notification,
   so it must appear in the notification shade.
4. Check that **Text-to-Speech** works on your phone:
   - Settings → Accessibility → Text-to-speech output
   - Install and select your preferred TTS engine and language
     (English, Malayalam, or any installed language).

---

## 2. Create the Macro

### Trigger: Notification Received

1. Open MacroDroid → **+ Add Macro**.
2. Name it, e.g. `Safe Steps Voice Alert`.
3. **Trigger → Notifications → Notification Received**.
4. Choose the app: **Telegram**.
5. (Recommended) In the filter settings, only react to notifications whose
   text contains `Obstacle` or `DANGER` — this avoids speaking other Telegram
   messages.

### Action: Text to Speech

1. **Action → Device Settings → Text to Speech**.
2. Options:
   - **Text:** use the notification text, or set a fixed phrase.
   - If you want a fixed phrase, set the **Text to speak** to e.g.
     `Obstacle detected nearby` or `തടസ്സം സമീപത്താണ്`.
   - **Voice/Language:** select the language you want (must match an
     installed TTS language).
   - Queue mode: `ADD` (don't interrupt ongoing speech) is fine.

### (Optional) Constraint

To reduce noise, add a constraint like "between certain times" or "when
headphones connected" if you only want alerts through earbuds.

### Save and Enable

1. Tap the **checkmark** to save the macro.
2. Make sure the macro is **enabled** (toggle ON).
3. Grant MacroDroid any accessibility/notification-access permissions it asks
   for.

---

## 3. Test the Full Chain

1. Flash and start the ESP32 (Wi-Fi connected).
2. Bring an obstacle to within 80 cm of the sensor.
3. Expected result:
   ```
   ESP32 → Telegram message → Android notification
        → MacroDroid trigger → Text-to-Speech → TWS earbuds
   ```
4. You should hear the spoken alert in the configured language.

---

## 4. Changing the Spoken Language

- The **message text** language is set in `firmware/config.h`
  (`ALERT_LANGUAGE`).
- The **spoken voice** language is set in MacroDroid (Text-to-Speech action)
  and/or Android TTS settings.
- For Malayalam, install the Malayalam TTS language pack on the phone
  (Settings → Accessibility → Text-to-speech → Language).

---

## 5. Troubleshooting

| Problem | Fix |
|---|---|
| No voice output | MacroDroid triggers only on visible notifications — check Telegram notification settings and phone notification access |
| Telegram notifications missing | Open the bot chat once; Telegram shows the chat's notifications only after activity |
| Speech plays on speaker instead of earbuds | Pair/connect TWS earbuds; or use a MacroDroid constraint "audio routed to Bluetooth" |
| Alert repeats for every message | Add a text filter on the trigger, or use `MESSAGE_COOLDOWN` in the firmware (default 5 s) |