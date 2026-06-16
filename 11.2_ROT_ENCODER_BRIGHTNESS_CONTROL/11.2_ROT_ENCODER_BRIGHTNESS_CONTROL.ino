/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 11.2 - Rotary Encoder LED Brightness Control (Web)
 *
 * Description:
 *   Combines a rotary encoder with a web-based light-bulb visualisation.
 *   Turning the encoder adjusts the brightness of an LED, while a browser
 *   page polls the ESP32 to reflect the current value in real time.
 *
 * Hardware:
 *   - ESP32 development board
 *   - Rotary encoder module
 *     CLK -> GPIO 26
 *     DT  -> GPIO 27
 *   - LED + 220 Ω resistor -> GPIO 2
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------------------------------------------------------------------------
// Pin and PWM configuration
// ---------------------------------------------------------------------------
static constexpr uint8_t kEncoderClkPin = 26;
static constexpr uint8_t kEncoderDtPin  = 27;
static constexpr uint8_t kLedPin        = 2;
static constexpr uint8_t kPwmResolution = 8;            // 0–255

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Encoder brightness step
// ---------------------------------------------------------------------------
static constexpr int8_t kBrightnessStep = 5;

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static WebServer gServer(80);
static int       gBrightness   = 128;
static int       gLastClkState = HIGH;

// ---------------------------------------------------------------------------
// Clamp brightness to 0…255
// ---------------------------------------------------------------------------
static int clampBrightness(int value) {
  if (value < 0)   return 0;
  if (value > 255) return 255;
  return value;
}

// ---------------------------------------------------------------------------
// Web handlers
// ---------------------------------------------------------------------------
static void handleRoot() {
  const float opacity = static_cast<float>(gBrightness) / 255.0f;

  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz Rotary Light</title>
  <style>
    body { background: #111; color: #eee; font-family: Arial, sans-serif; text-align: center; padding: 40px 16px; }
    .card { max-width: 360px; margin: auto; background: #1a1a1a; border-radius: 14px; padding: 28px; }
    .brand { color: #0f6cbf; font-size: 13px; text-transform: uppercase; letter-spacing: 0.08em; font-weight: bold; }
    h1 { font-size: 20px; margin: 6px 0 14px; }
    svg { width: 140px; height: 140px; filter: drop-shadow(0 0 12px rgba(255,255,100,0.25)); }
    .brightness { margin-top: 14px; font-size: 18px; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>Rotary Light Bulb</h1>
    <svg viewBox="0 0 64 64">
      <path id="bulb" d="M32,2C20.3,2,11,11.3,11,23c0,6.6,3.2,12.4,8.2,16.2c1.5,1.1,2.8,3.1,2.8,5.2V49h20v-4.6c0-2.1,1.3-4.1,2.8-5.2C49.8,35.4,53,29.6,53,23C53,11.3,43.7,2,32,2z"
            fill="rgba(255,255,100,OPACITY)"/>
      <rect x="26" y="49" width="12" height="3" fill="#aaa"/>
      <rect x="24" y="52" width="16" height="4" fill="#888"/>
    </svg>
    <div class="brightness">Brightness: <b id="val">BRIGHTNESS</b> / 255</div>
    <input type="range" id="dummy" min="0" max="255" value="BRIGHTNESS" disabled style="width:100%;margin-top:10px;">
  </div>
  <script>
    function poll() {
      fetch('/brightness')
        .then(r => r.text())
        .then(b => {
          const o = (parseInt(b) / 255).toFixed(3);
          document.getElementById('val').textContent = b;
          document.getElementById('dummy').value = b;
          document.getElementById('bulb').setAttribute('fill', 'rgba(255,255,100,' + o + ')');
        });
    }
    setInterval(poll, 300);
  </script>
</body>
</html>
  )rawliteral";

  html.replace("OPACITY", String(opacity, 3));
  html.replace("BRIGHTNESS", String(gBrightness));
  gServer.send(200, "text/html", html);
}

static void handleBrightness() {
  gServer.send(200, "text/plain", String(gBrightness));
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kEncoderClkPin, INPUT);
  pinMode(kEncoderDtPin,  INPUT);
  gLastClkState = digitalRead(kEncoderClkPin);

  ledcAttachChannel(kLedPin, 5000, kPwmResolution, 0);
  ledcWrite(0, gBrightness);

  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/", handleRoot);
  gServer.on("/brightness", handleBrightness);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();

  const int currentClk = digitalRead(kEncoderClkPin);
  if (currentClk != gLastClkState) {
    if (digitalRead(kEncoderDtPin) != currentClk) {
      gBrightness += kBrightnessStep;
    } else {
      gBrightness -= kBrightnessStep;
    }
    gBrightness = clampBrightness(gBrightness);
    ledcWrite(0, gBrightness);
    delay(2);
  }
  gLastClkState = currentClk;
}
