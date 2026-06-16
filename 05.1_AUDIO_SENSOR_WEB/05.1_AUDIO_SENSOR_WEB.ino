/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 05.1 - Audio Sensor Web Waveform
 *
 * Description:
 *   Samples an analog microphone on GPIO 34 at ~3.3 kHz and streams the
 *   waveform as JSON to a browser-based canvas.  The web page auto-refreshes
 *   the plot every 500 ms.
 *
 * Hardware:
 *   - ESP32 development board
 *   - Analog microphone module (e.g. MAX4466 / MAX9814) connected to GPIO 34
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
static constexpr uint8_t kMicPin       = 34;     // Analog input
static constexpr uint16_t kSampleCount = 200;    // Samples per frame
static constexpr uint16_t kSampleDelayUs = 300;  // ~3.3 kHz sample rate

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static WebServer gServer(80);
static uint16_t  gSamples[kSampleCount];   // Storage for one waveform frame

// ---------------------------------------------------------------------------
// Capture one frame of audio samples
// ---------------------------------------------------------------------------
static void captureSamples() {
  for (uint16_t i = 0; i < kSampleCount; ++i) {
    gSamples[i] = analogRead(kMicPin);
    delayMicroseconds(kSampleDelayUs);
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
  <title>OceanLabz Audio Waveform</title>
  <style>
    body {
      margin: 0;
      min-height: 100vh;
      background: #111;
      color: #eee;
      font-family: Arial, sans-serif;
      display: flex;
      justify-content: center;
      align-items: center;
    }
    .card {
      background: #1a1a1a;
      padding: 24px;
      border-radius: 14px;
      text-align: center;
    }
    .brand {
      color: #0f6cbf;
      font-size: 13px;
      text-transform: uppercase;
      letter-spacing: 0.08em;
      font-weight: bold;
    }
    h1 { font-size: 20px; margin: 6px 0 14px; }
    canvas { border: 1px solid #333; border-radius: 6px; background: #222; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>Audio Waveform</h1>
    <canvas id="wave" width="400" height="150"></canvas>
  </div>
  <script>
    const canvas = document.getElementById('wave');
    const ctx = canvas.getContext('2d');

    async function fetchWave() {
      const res = await fetch('/data');
      const data = await res.json();
      ctx.clearRect(0, 0, canvas.width, canvas.height);
      ctx.beginPath();
      for (let i = 0; i < data.length; i++) {
        const x = i * (canvas.width / data.length);
        const y = canvas.height - (data[i] / 4095) * canvas.height;
        i === 0 ? ctx.moveTo(x, y) : ctx.lineTo(x, y);
      }
      ctx.strokeStyle = '#00ff88';
      ctx.stroke();
    }
    setInterval(fetchWave, 500);
  </script>
</body>
</html>
  )rawliteral";
  gServer.send(200, "text/html", html);
}

static void handleData() {
  captureSamples();

  // Build JSON array string
  String json = "[";
  for (uint16_t i = 0; i < kSampleCount; ++i) {
    json += String(gSamples[i]);
    if (i < kSampleCount - 1) json += ',';
  }
  json += ']';
  gServer.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kMicPin, INPUT);

  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/", handleRoot);
  gServer.on("/data", handleData);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();
}
