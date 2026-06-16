/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 19.1 - Water Level Web Monitor                               *
 *  Hardware  : ESP32 + Water level sensor (analog GPIO 34)                 *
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
//  Sensor & calibration
// ---------------------------------------------------------------------------
static constexpr uint8_t kSensorPin   = 34;
static constexpr uint16_t kMinRaw     = 1000;   /* dry value              */
static constexpr uint16_t kMaxRaw     = 3000;   /* fully submerged value  */

WebServer server(80);

// ---------------------------------------------------------------------------
//  Helpers
// ---------------------------------------------------------------------------
static int getWaterLevelRaw() {
  return analogRead(kSensorPin);
}

static int getWaterLevelPercent(int raw) {
  return constrain(map(raw, kMinRaw, kMaxRaw, 0, 100), 0, 100);
}

// ---------------------------------------------------------------------------
//  Root HTML  –  water tank visualisation
// ---------------------------------------------------------------------------
String getHtmlPage() {
  return R"====(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <title>OceanLabz Water Level Monitor</title>
  <style>
    body { font-family: Arial; background: #e0f7fa; text-align: center; padding: 50px; }
    h1 { color: #00796b; }
    .tank { width: 100px; height: 300px; border: 5px solid #004d40; margin: auto; position: relative; background: linear-gradient(to top, #b2dfdb 0%, white 100%); border-radius: 10px; }
    .water { position: absolute; bottom: 0; width: 100%; background: #26a69a; border-radius: 0 0 5px 5px; transition: height 0.5s; }
    .level-text { margin-top: 20px; font-size: 20px; color: #004d40; }
  </style>
</head>
<body>
  <h1>🌊 OceanLabz Water Level Monitor</h1>
  <div class="tank">
    <div class="water" id="water" style="height:0%;"></div>
  </div>
  <div class="level-text" id="levelText">Loading...</div>

  <script>
    function updateLevel() {
      fetch("/data")
        .then(r => r.json())
        .then(data => {
          document.getElementById("water").style.height = data.percent + "%";
          document.getElementById("levelText").innerText = "Water Level: " + data.percent + "% (Raw: " + data.raw + ")";
        });
    }
    setInterval(updateLevel, 1000);
    updateLevel();
  </script>
</body>
</html>
  )====";
}

void handleRoot() {
  server.send(200, "text/html", getHtmlPage());
}

// ---------------------------------------------------------------------------
//  JSON data endpoint
// ---------------------------------------------------------------------------
void handleData() {
  int raw     = getWaterLevelRaw();
  int percent = getWaterLevelPercent(raw);

  Serial.printf("Raw: %d | Percent: %d\n", raw, percent);

  String json = "{\"raw\":" + String(raw) + ",\"percent\":" + String(percent) + "}";
  server.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kSensorPin, INPUT);

  WiFi.begin(kWiFiSsid, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  server.on("/",     handleRoot);
  server.on("/data", handleData);
  server.begin();
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();
}