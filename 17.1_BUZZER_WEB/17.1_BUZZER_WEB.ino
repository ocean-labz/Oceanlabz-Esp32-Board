/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 17.1 - Buzzer Web Tone Control                               *
 *  Hardware  : ESP32 + Piezo Buzzer (GPIO 4)                               *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------------------------------------------------------------------------
//  Wi-Fi credentials  –  replace with your own
// ---------------------------------------------------------------------------
static const char* kWiFiSsid     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
//  Pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kBuzzerPin = 4;

WebServer server(80);

// ---------------------------------------------------------------------------
//  Root HTML  –  AJAX tone control buttons
// ---------------------------------------------------------------------------
void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title>OceanLabz Buzzer Control</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      body { text-align: center; font-family: sans-serif; padding-top: 40px; background: #1a1a2e; color: white; }
      button { background: #0f3460; border: none; color: white; padding: 15px 30px; margin: 10px; font-size: 18px; border-radius: 10px; cursor: pointer; }
      button:hover { background: #16213e; }
      h2 { color: #e94560; }
    </style>
    <script>
      function playTone(freq) { var xhr = new XMLHttpRequest(); xhr.open("GET", "/tone?freq=" + freq, true); xhr.send(); }
      function stopTone() { var xhr = new XMLHttpRequest(); xhr.open("GET", "/stop", true); xhr.send(); }
    </script>
  </head>
  <body>
    <h2>🔊 OceanLabz Buzzer Control</h2>
    <button onclick="playTone(1000)">1000 Hz</button>
    <button onclick="playTone(1500)">1500 Hz</button>
    <button onclick="playTone(2000)">2000 Hz</button>
    <br><br>
    <button onclick="stopTone()" style="background:#e94560;">Stop</button>
  </body>
  </html>
  )rawliteral";

  server.send(200, "text/html", html);
}

// ---------------------------------------------------------------------------
//  Tone handler
// ---------------------------------------------------------------------------
void handleTone() {
  if (server.hasArg("freq")) {
    int freq = server.arg("freq").toInt();
    Serial.printf("Playing tone: %d Hz\n", freq);
    tone(kBuzzerPin, freq);
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Missing freq");
  }
}

// ---------------------------------------------------------------------------
//  Stop handler
// ---------------------------------------------------------------------------
void handleStop() {
  noTone(kBuzzerPin);
  Serial.println("Tone stopped");
  server.send(200, "text/plain", "Stopped");
}

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  WiFi.begin(kWiFiSsid, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected! IP: " + WiFi.localIP().toString());

  server.on("/",     handleRoot);
  server.on("/tone", handleTone);
  server.on("/stop", handleStop);
  server.begin();
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();
}
