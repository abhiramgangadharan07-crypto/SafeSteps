// =====================================================
// SAFE STEPS - CONFIGURATION FILE
// Edit this file with YOUR network, Telegram and
// distance settings before flashing the ESP32.
// =====================================================

// =========================
// WI-FI SETTINGS
// =========================

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// =========================
// TELEGRAM SETTINGS
// =========================

#define BOT_TOKEN "YOUR_BOT_TOKEN"
#define CHAT_ID "YOUR_CHAT_ID"

// =========================
// ESP32 PIN CONNECTIONS
// =========================

// HC-SR04
const int TRIG_PIN = 4;
const int ECHO_PIN = 5;

// Vibration motor transistor base
const int MOTOR_PIN = 2;

// =========================
// DISTANCE SETTINGS (cm)
// =========================

const float MAX_DETECTION_DISTANCE = 180.0; // object farther than this: no vibration
const float VOICE_ALERT_DISTANCE = 80.0;    // object at/below this: Telegram voice alert
const float VIBRATION_LEVEL_1 = 150.0;      // threshold 1 (slow heartbeat)
const float VIBRATION_LEVEL_2 = 100.0;      // threshold 2
const float VIBRATION_LEVEL_3 = 80.0;       // threshold 3
const float VIBRATION_LEVEL_4 = 50.0;       // threshold 4 (very close)

// =========================
// HEARTBEAT PULSE INTERVALS (ms)
// A pulse toggles the motor on/off every interval.
// =========================

const unsigned long INTERVAL_VERY_FAR = 900;  // distance > VIBRATION_LEVEL_1
const unsigned long INTERVAL_FAR = 600;       // VIBRATION_LEVEL_2 .. VIBRATION_LEVEL_1
const unsigned long INTERVAL_MEDIUM = 400;    // VIBRATION_LEVEL_3 .. VIBRATION_LEVEL_2
const unsigned long INTERVAL_NEAR = 250;      // VIBRATION_LEVEL_4 .. VIBRATION_LEVEL_3
const unsigned long INTERVAL_VERY_NEAR = 120; // distance <= VIBRATION_LEVEL_4

// =========================
// TIMING (ms)
// =========================

const unsigned long SENSOR_INTERVAL = 50;    // fast sensor reading
const unsigned long MESSAGE_COOLDOWN = 5000; // minimum time between Telegram messages

// =========================
// ALERT LANGUAGE
// 1 = English
// 2 = Malayalam
// =========================

const int ALERT_LANGUAGE = 1;

// English alerts
const String MSG_DANGER_EN = "DANGER: Obstacle very close";
const String MSG_WARNING_EN = "WARNING: Obstacle detected nearby";

// Malayalam alerts
const String MSG_DANGER_ML = "\u0D05\u0D2A\u0D15\u0D1F\u0D02: \u0D24\u0D1F\u0D38\u0D4D\u0D38\u0D02 \u0D35\u0D33\u0D30\u0D46 \u0D05\u0D1F\u0D41\u0D24\u0D4D\u0D24\u0D3E\u0D23\u0D4D";
const String MSG_WARNING_ML = "\u0D2E\u0D41\u0D28\u0D4D\u0D28\u0D31\u0D3F\u0D2F\u0D3F\u0D2A\u0D4D\u0D2A\u0D4D: \u0D38\u0D2E\u0D40\u0D2A\u0D24\u0D4D\u0D24\u0D4D \u0D24\u0D1F\u0D38\u0D4D\u0D38\u0D02 \u0D15\u0D23\u0D4D\u0D1F\u0D46\u0D31\u0D4D\u0D31\u0D3F";