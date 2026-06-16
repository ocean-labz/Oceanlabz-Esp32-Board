/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 06.2 - OLED Web Message
 *
 * Description:
 *   Hosts a web server that lets you type a short message (up to 20
 *   characters) and display it live on an I²C OLED screen (SSD1306).
 *
 * Hardware wiring:
 *   OLED -> ESP32
 *   VCC  -> 3.3 V
 *   GND  -> GND
 *   SCL  -> GPIO 22
 *   SDA  -> GPIO 21
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------------------------------------------------------------------------
// OLED dimensions
// ---------------------------------------------------------------------------
static constexpr uint8_t kScreenWidth  = 128;
static constexpr uint8_t kScreenHeight =  64;
static constexpr int8_t  kOledReset    = -1;

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static Adafruit_SSD1306 gDisplay(kScreenWidth, kScreenHeight, &Wire, kOledReset);
static WebServer        gServer(80);
static String           gMessage = "Hello from ESP32";

static constexpr uint8_t kMaxMessageLen = 20;

// ---------------------------------------------------------------------------
// OLED helper — write a string centred vertically
// ---------------------------------------------------------------------------
static void showOnOled(const String& text) {
  gDisplay.clearDisplay();
  gDisplay.setCursor(0, 20);
  gDisplay.setTextSize(1);
  gDisplay.setTextColor(SSD1306_WHITE);
  gDisplay.println(text);
  gDisplay.display();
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
  <title>OceanLabz OLED Writer</title>
  <style>
    body { font-family: Arial, sans-serif; background: #f4f7fb; padding: 30px 16px; }
    .card { max-width: 400px; margin: auto; background: #fff; border-radius: 14px; padding: 24px; box-shadow: 0 12px 30px rgba(0,0,0,0.08); }
    .brand { color: #2196f3; font-size: 13px; font-weight: bold; text-transform: uppercase; letter-spacing: 0.08em; }
    h1 { margin: 6px 0 16px; font-size: 22px; }
    label { display: block; margin-bottom: 6px; font-weight: bold; }
    input[type=text] { width: 100%; padding: 10px; border: 1px solid #d9e2ec; border-radius: 8px; font-size: 16px; box-sizing: border-box; }
    button { margin-top: 14px; width: 100%; padding: 12px; border: 0; border-radius: 8px; background: #2196f3; color: #fff; font-size: 16px; font-weight: bold; cursor: pointer; }
    button:hover { background: #1976d2; }
    .current { margin-top: 18px; padding: 14px; background: #eef6ff; border-radius: 8px; word-break: break-all; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>OLED Message Sender</h1>
    <form action="/send" method="get">
      <label for="text">Message (max 20 chars)</label>
      <input type="text" name="text" id="text" maxlength="20" required>
      <button type="submit">Send to OLED</button>
    </form>
    <div class="current">Currently on screen:<br><strong>%MESSAGE%</strong></div>
  </div>
</body>
</html>
  )rawliteral";

  String page = html;
  page.replace("%MESSAGE%", gMessage);
  gServer.send(200, "text/html", page);
}

static void handleSend() {
  if (!gServer.hasArg("text")) {
    gServer.send(400, "text/plain", "Missing 'text' parameter.");
    return;
  }

  gMessage = gServer.arg("text");
  if (gMessage.length() > kMaxMessageLen) {
    gMessage = gMessage.substring(0, kMaxMessageLen);
  }
  showOnOled(gMessage);

  gServer.sendHeader("Location", "/", true);
  gServer.send(302, "text/plain", "Updated.");
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  // Initialise OLED
  if (!gDisplay.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED init failed."));
    while (true) { delay(10); }
  }
  gDisplay.clearDisplay();
  gDisplay.display();
  showOnOled(gMessage);

  // Connect to WiFi
  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/", handleRoot);
  gServer.on("/send", handleSend);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();
}
