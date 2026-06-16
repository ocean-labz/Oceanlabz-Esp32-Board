/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 10.2 - PWM LED Brightness Slider (Web)
 *
 * Description:
 *   Hosts a web page with a range slider that lets you adjust the
 *   brightness of an LED on GPIO 2 via pulse-width modulation.
 *
 * Hardware:
 *   - ESP32 development board
 *   - LED + 220 Ω resistor connected to GPIO 2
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
static constexpr uint8_t kLedPin        = 2;
static constexpr uint8_t kPwmResolution = 8;     // 0–255

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static WebServer gServer(80);
static uint8_t   gBrightness = 128;   // Default mid-range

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
  <title>OceanLabz LED Brightness</title>
  <style>
    body { background: #1a1a2e; color: #eee; font-family: Arial, sans-serif; text-align: center; padding: 40px 16px; }
    .card { max-width: 380px; margin: auto; background: #16213e; border-radius: 14px; padding: 28px; }
    .brand { color: #0f6cbf; font-size: 13px; text-transform: uppercase; letter-spacing: 0.08em; font-weight: bold; }
    h1 { font-size: 22px; margin: 6px 0 18px; }
    label { display: block; margin-bottom: 10px; font-size: 18px; }
    input[type=range] { width: 100%; }
    #val { font-weight: bold; color: #0f6cbf; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>LED Brightness</h1>
    <label>Brightness: <span id="val">128</span></label>
    <input type="range" id="slider" min="0" max="255" value="128">
  </div>
  <script>
    const slider = document.getElementById('slider');
    const val = document.getElementById('val');
    slider.oninput = function () {
      val.textContent = this.value;
      fetch('/set?value=' + this.value);
    };
  </script>
</body>
</html>
  )rawliteral";
  gServer.send(200, "text/html", html);
}

static void handleSet() {
  if (!gServer.hasArg("value")) {
    gServer.send(400, "text/plain", "Missing 'value' parameter.");
    return;
  }

  gBrightness = constrain(gServer.arg("value").toInt(), 0, 255);
  analogWrite(kLedPin, gBrightness);
  gServer.send(200, "text/plain", "OK");
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  analogWrite(kLedPin, gBrightness);

  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/",   handleRoot);
  gServer.on("/set", handleSet);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();
}
