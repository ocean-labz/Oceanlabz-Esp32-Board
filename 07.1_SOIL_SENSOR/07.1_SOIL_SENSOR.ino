/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 07.1 - Soil Moisture Web Monitor
 *
 * Description:
 *   Reads an analogue soil moisture sensor and serves a simple web page
 *   with an emoji-based status (Moist / Medium / Dry).  The page
 *   auto-refreshes every 5 seconds.
 *
 * Hardware:
 *   - ESP32 development board
 *   - Capacitive soil moisture sensor connected to GPIO 34 (ADC)
 *
 * Calibration:
 *   The thresholds below work for a typical capacitive sensor.
 *   Adjust kDryThreshold and kWetThreshold after testing in your own soil.
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------------------------------------------------------------------------
// Hardware configuration
// ---------------------------------------------------------------------------
static constexpr uint8_t kSoilPin       = 34;          // ADC input
static constexpr uint16_t kDryThreshold = 2800;        // Above this = dry
static constexpr uint16_t kWetThreshold = 1800;        // Below this = wet

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static WebServer gServer(80);

// ---------------------------------------------------------------------------
// Return a human-friendly status string based on the raw ADC value
// ---------------------------------------------------------------------------
static const char* classifyMoisture(int value) {
  if (value < kWetThreshold) return "Moist";
  if (value > kDryThreshold) return "Dry";
  return "Medium";
}

// ---------------------------------------------------------------------------
// Web handlers
// ---------------------------------------------------------------------------
static void handleRoot() {
  const int rawValue = analogRead(kSoilPin);

  const char html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta http-equiv="refresh" content="5">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz Soil Moisture</title>
  <style>
    body { background: #1a1a2e; color: #eee; font-family: Arial, sans-serif; text-align: center; padding: 40px 16px; }
    .card { max-width: 400px; margin: auto; background: #16213e; border-radius: 14px; padding: 28px; }
    .brand { color: #0f6cbf; font-size: 13px; text-transform: uppercase; letter-spacing: 0.08em; font-weight: bold; }
    h1 { font-size: 22px; margin: 6px 0 10px; }
    .status { font-size: 64px; }
    .value { margin-top: 14px; font-size: 18px; }
    .note { margin-top: 18px; font-size: 13px; color: #8899aa; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>Soil Moisture</h1>
    <div class="status">%STATUS%</div>
    <div class="value">Raw ADC: %VALUE%</div>
    <div class="note">Auto-refreshes every 5 s</div>
  </div>
</body>
</html>
  )rawliteral";

  String page = html;
  page.replace("%STATUS%", classifyMoisture(rawValue));
  page.replace("%VALUE%", String(rawValue));
  gServer.send(200, "text/html", page);
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kSoilPin, INPUT);

  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/", handleRoot);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();
}
