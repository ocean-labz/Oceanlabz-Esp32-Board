/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 08.3 - Ultrasonic Person Counter
 *
 * Description:
 *   Uses an HC-SR04 to detect when a person enters a room.  When the
 *   distance stays within a configured zone for several consecutive
 *   readings, the count increments.  A simple web page shows the current
 *   count, polling the ESP32 every second.
 *
 * Hardware:
 *   - ESP32 development board
 *   - HC-SR04 ultrasonic module
 *     TRIG -> GPIO 5
 *     ECHO -> GPIO 18
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------------------------------------------------------------------------
// Pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kTrigPin = 5;
static constexpr uint8_t kEchoPin = 18;

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Detection parameters
// ---------------------------------------------------------------------------
static constexpr float kTriggerMinCm  = 3.0f;
static constexpr float kTriggerMaxCm  = 80.0f;
static constexpr uint8_t kRequiredHits = 5;

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static WebServer gServer(80);
static int       gPersonCount = 0;
static uint8_t   gConsecutiveHits = 0;
static bool      gDetectionActive = false;

// ---------------------------------------------------------------------------
// Measure distance in centimetres (returns -1 on timeout)
// ---------------------------------------------------------------------------
static float measureCm() {
  digitalWrite(kTrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(kTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(kTrigPin, LOW);

  const uint32_t duration = pulseIn(kEchoPin, HIGH, 30000);
  if (duration == 0) return -1.0f;

  return duration * 0.0343f / 2.0f;
}

// ---------------------------------------------------------------------------
// Detect a person crossing the sensor beam
// ---------------------------------------------------------------------------
static void checkPersonCrossing() {
  const float distance = measureCm();
  if (distance <= 0.0f) return;

  if (distance > kTriggerMinCm && distance < kTriggerMaxCm) {
    ++gConsecutiveHits;
    if (gConsecutiveHits >= kRequiredHits && !gDetectionActive) {
      gDetectionActive = true;
      ++gPersonCount;
      Serial.print("Person detected. Total count: ");
      Serial.println(gPersonCount);
    }
  } else {
    gConsecutiveHits = 0;
    gDetectionActive = false;
  }
}

// ---------------------------------------------------------------------------
// Web handlers
// ---------------------------------------------------------------------------
static void handleRoot() {
  const char html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz Person Counter</title>
  <style>
    body { font-family: Arial, sans-serif; background: #f4f7fb; padding: 30px 16px; }
    .card { max-width: 320px; margin: auto; background: #fff; border-radius: 14px; padding: 28px; box-shadow: 0 12px 30px rgba(0,0,0,0.08); text-align: center; }
    .brand { color: #2196f3; font-size: 13px; font-weight: bold; text-transform: uppercase; letter-spacing: 0.08em; }
    h1 { margin: 6px 0 10px; font-size: 20px; }
    .count { font-size: 56px; color: #2196f3; margin: 10px 0; }
    .note { font-size: 13px; color: #52606d; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>People in Room</h1>
    <div class="count" id="count">0</div>
    <div class="note">Auto-updates every second</div>
  </div>
  <script>
    setInterval(async () => {
      const res = await fetch('/count');
      document.getElementById('count').textContent = await res.text();
    }, 1000);
  </script>
</body>
</html>
  )rawliteral";
  gServer.send(200, "text/html", html);
}

static void handleCount() {
  gServer.send(200, "text/plain", String(gPersonCount));
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kTrigPin, OUTPUT);
  pinMode(kEchoPin, INPUT);

  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/", handleRoot);
  gServer.on("/count", handleCount);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();
  checkPersonCrossing();
  delay(100);
}
