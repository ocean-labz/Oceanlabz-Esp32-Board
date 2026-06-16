/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 12.1 - WiFi Auto-Reconnect
 *
 * Description:
 *   Attempts an initial connection to a Wi-Fi network and then
 *   automatically retries (every 5 seconds) if the connection drops.
 *   Useful for projects that need a persistent link without manual reset.
 *
 * Hardware:
 *   - ESP32 development board (onboard Wi-Fi)
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <WiFi.h>

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Reconnect timing
// ---------------------------------------------------------------------------
static constexpr unsigned long kReconnectIntervalMs = 5000;

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------
static unsigned long gLastReconnectMs = 0;

// ---------------------------------------------------------------------------
// Connect (or reconnect) to Wi-Fi with a short blocking retry loop
// ---------------------------------------------------------------------------
static void connectWiFi() {
  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");

  for (int attempt = 0; attempt < 10; ++attempt) {
    if (WiFi.status() == WL_CONNECTED) break;
    delay(500);
    Serial.print('.');
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected. IP: " + WiFi.localIP().toString());
  } else {
    Serial.println("\nFailed to connect.");
  }
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  connectWiFi();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    const unsigned long now = millis();
    if (now - gLastReconnectMs >= kReconnectIntervalMs) {
      gLastReconnectMs = now;
      Serial.println("WiFi dropped — reconnecting...");
      connectWiFi();
    }
  }

  // Your normal application logic goes here.

  delay(100);
}
