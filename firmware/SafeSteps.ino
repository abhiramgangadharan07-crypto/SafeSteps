// =====================================================
// SAFE STEPS
// Smart Assistive Navigation System for
// Visually Impaired Individuals
//
// Detects obstacles with an HC-SR04 ultrasonic sensor,
// provides heartbeat-inspired vibration feedback and
// sends voice alerts through Telegram when an obstacle
// is dangerously close.
//
// Edit config.h with your Wi-Fi, Telegram and distance
// settings before flashing.
// =====================================================

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include "config.h"

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);

// =========================
// TIMING
// =========================

unsigned long lastSensorRead = 0;
unsigned long lastTelegramMessage = 0;
unsigned long lastVibrationChange = 0;

// =========================
// VIBRATION STATE
// =========================

bool motorState = false;

// =========================
// FUNCTION: READ DISTANCE
// =========================

float readDistance() {

  // Clear trigger
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Send ultrasonic pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo with timeout
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000);

  // No echo
  if (duration == 0) {
    return -1;
  }

  // Calculate distance
  float distance = duration * 0.0343 / 2.0;

  // Ignore impossible readings
  if (distance < 2 || distance > 400) {
    return -1;
  }

  return distance;
}

// =========================
// FUNCTION: ALERT MESSAGE
// (Selects the message text based on
// the configured alert language)
// =========================

String getAlertMessage(bool danger) {

  if (ALERT_LANGUAGE == 2) {

    return danger ? MSG_DANGER_ML : MSG_WARNING_ML;
  }

  return danger ? MSG_DANGER_EN : MSG_WARNING_EN;
}

// =========================
// TELEGRAM MESSAGE
// =========================

void sendAlert(String message) {

  if (millis() - lastTelegramMessage >= MESSAGE_COOLDOWN) {

    bot.sendMessage(CHAT_ID, message, "");

    lastTelegramMessage = millis();

    Serial.print("Telegram: ");
    Serial.println(message);
  }
}

// =========================
// VIBRATION CONTROL
// =========================

void updateVibration(float distance) {

  // No valid distance
  if (distance < 0) {
    digitalWrite(MOTOR_PIN, LOW);
    motorState = false;
    return;
  }

  // Object is far away
  if (distance > MAX_DETECTION_DISTANCE) {
    digitalWrite(MOTOR_PIN, LOW);
    motorState = false;
    return;
  }

  // -------------------------
  // DISTANCE > 150 cm
  // Slow heartbeat
  // -------------------------

  unsigned long interval;

  if (distance > VIBRATION_LEVEL_1) {
    interval = INTERVAL_VERY_FAR;
  }

  // -------------------------
  // 100 - 150 cm
  // -------------------------

  else if (distance > VIBRATION_LEVEL_2) {
    interval = INTERVAL_FAR;
  }

  // -------------------------
  // 80 - 100 cm
  // -------------------------

  else if (distance > VIBRATION_LEVEL_3) {
    interval = INTERVAL_MEDIUM;
  }

  // -------------------------
  // 50 - 80 cm
  // -------------------------

  else if (distance > VIBRATION_LEVEL_4) {
    interval = INTERVAL_NEAR;
  }

  // -------------------------
  // <= 50 cm
  // -------------------------

  else {
    interval = INTERVAL_VERY_NEAR;
  }

  // Create pulse pattern
  if (millis() - lastVibrationChange >= interval) {

    lastVibrationChange = millis();

    motorState = !motorState;

    digitalWrite(MOTOR_PIN, motorState);
  }
}

// =========================
// SETUP
// =========================

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(MOTOR_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(MOTOR_PIN, LOW);

  Serial.println();
  Serial.println("==========================");
  Serial.println("SAFE STEPS");
  Serial.println("Starting system...");
  Serial.println("==========================");

  // -------------------------
  // CONNECT TO WI-FI
  // -------------------------

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {

    delay(300);

    Serial.print(".");
  }

  Serial.println();
  Serial.println("Wi-Fi connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  // Telegram HTTPS
  client.setInsecure();

  Serial.println("Safe Steps ready.");
}

// =========================
// MAIN LOOP
// =========================

void loop() {

  // Keep Wi-Fi connected
  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("Wi-Fi disconnected. Reconnecting...");

    WiFi.disconnect();
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    delay(1000);

    return;
  }

  // Fast sensor reading
  if (millis() - lastSensorRead >= SENSOR_INTERVAL) {

    lastSensorRead = millis();

    float distance = readDistance();

    // -------------------------
    // PRINT DISTANCE
    // -------------------------

    if (distance > 0) {

      Serial.print("Distance: ");
      Serial.print(distance);
      Serial.println(" cm");

      // -------------------------
      // VIBRATION
      // -------------------------

      updateVibration(distance);

      // -------------------------
      // VOICE ALERT
      // -------------------------

      if (distance <= VOICE_ALERT_DISTANCE) {

        if (distance <= VIBRATION_LEVEL_4) {

          sendAlert(getAlertMessage(true));

        } else {

          sendAlert(getAlertMessage(false));
        }
      }
    }

    else {

      Serial.println("No valid obstacle detected.");

      digitalWrite(MOTOR_PIN, LOW);
      motorState = false;
    }
  }
}