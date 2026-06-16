/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 04.2 - WS2812 WiFi Colour & Brightness Control
 *
 * Description:
 *   Hosts a web server on the ESP32 that lets any browser on the same
 *   WiFi network pick an RGB colour and adjust brightness for a single
 *   WS2812 NeoPixel LED — all in real time.
 *
 * Hardware:
 *   - ESP32 development board
 *   - WS2812 RGB LED connected to GPIO 26
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>

// ---------------------------------------------------------------------------
// Hardware configuration
// ---------------------------------------------------------------------------
static constexpr uint8_t kLedPin     = 26;
static constexpr uint8_t kNumLeds    = 1;
static constexpr uint16_t kServerPort = 80;

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static Adafruit_NeoPixel gStrip(kNumLeds, kLedPin, NEO_GRB + NEO_KHZ800);
static WebServer         gServer(kServerPort);

static uint8_t  gBrightness = 255;         // 0–255
static uint32_t gColorHex   = 0x00FF00;    // default: green

// ---------------------------------------------------------------------------
// Apply the current colour and brightness to the LED
// ---------------------------------------------------------------------------
static void applyLedColour() {
  uint8_t r = (gColorHex >> 16) & 0xFF;
  uint8_t g = (gColorHex >> 8) & 0xFF;
  uint8_t b = gColorHex & 0xFF;

  // Scale each channel by the brightness factor
  r = map(r * gBrightness, 0, 255 * 255, 0, 255);
  g = map(g * gBrightness, 0, 255 * 255, 0, 255);
  b = map(b * gBrightness, 0, 255 * 255, 0, 255);

  gStrip.setPixelColor(0, gStrip.Color(r, g, b));
  gStrip.show();
}

// ---------------------------------------------------------------------------
// Web request handlers
// ---------------------------------------------------------------------------
static void handleRoot() {
  const char html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz RGB Controller</title>
  <style>
    body {
      margin: 0;
      min-height: 100vh;
      background: #1a1a2e;
      color: #eee;
      font-family: Arial, sans-serif;
      display: flex;
      justify-content: center;
      align-items: center;
    }
    .card {
      background: #16213e;
      padding: 32px 24px;
      border-radius: 16px;
      box-shadow: 0 12px 30px rgba(0,0,0,0.5);
      text-align: center;
      width: 320px;
    }
    .brand {
      color: #0f6cbf;
      font-size: 13px;
      font-weight: bold;
      letter-spacing: 0.08em;
      text-transform: uppercase;
    }
    h1 { font-size: 22px; margin: 6px 0 18px; }
    input[type=color] {
      width: 140px;
      height: 140px;
      border: 2px solid #333;
      border-radius: 12px;
      cursor: pointer;
      background: none;
    }
    label { display: block; margin: 16px 0 8px; font-size: 15px; }
    input[type=range] { width: 100%; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>NeoPixel Controller</h1>
    <input type="color" id="picker" value="#00ff00">
    <label for="brightness">Brightness</label>
    <input type="range" id="brightness" min="0" max="100" value="100">
  </div>
  <script>
    const picker = document.getElementById('picker');
    const bright = document.getElementById('brightness');
    function update() {
      fetch('/set?color=' + picker.value.substring(1) + '&brightness=' + bright.value);
    }
    picker.addEventListener('input', update);
    bright.addEventListener('input', update);
  </script>
</body>
</html>
  )rawliteral";

  gServer.send(200, "text/html", html);
}

static void handleSet() {
  if (gServer.hasArg("color")) {
    gColorHex = strtol(gServer.arg("color").c_str(), nullptr, 16);
  }
  if (gServer.hasArg("brightness")) {
    uint8_t percent = constrain(gServer.arg("brightness").toInt(), 0, 100);
    gBrightness = map(percent, 0, 100, 0, 255);
  }
  applyLedColour();
  gServer.send(200, "text/plain", "OK");
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  gStrip.begin();
  gStrip.show();

  // Connect to WiFi
  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/", handleRoot);
  gServer.on("/set", handleSet);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();
}
