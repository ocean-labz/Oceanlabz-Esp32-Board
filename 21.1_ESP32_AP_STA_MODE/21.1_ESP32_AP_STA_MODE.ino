/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 21.1 - ESP32 AP + STA Dual Mode (AsyncWebServer)             *
 *  Hardware  : ESP32                                                        *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 *  Note      : Works with ESP32 Arduino Core 2.0.17                         *
 * ========================================================================== */

#include <Arduino.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h>

// ---------------------------------------------------------------------------
//  Wi-Fi credentials  –  replace with your own
// ---------------------------------------------------------------------------
static const char* kWiFiSsid        = "YOUR_SSID";
static const char* kWiFiPassword    = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
//  Access Point credentials
// ---------------------------------------------------------------------------
static const char* kApSsid          = "ESP32-Hotspot";
static const char* kApPassword      = "12345678";

AsyncWebServer server(80);

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  // Start Wi-Fi in AP + STA dual mode
  WiFi.mode(WIFI_AP_STA);

  // Access Point
  WiFi.softAP(kApSsid, kApPassword);
  Serial.println("AP IP: " + WiFi.softAPIP().toString());

  // Station (home / local Wi-Fi)
  WiFi.begin(kWiFiSsid, kWiFiPassword);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");
  Serial.println("STA IP: " + WiFi.localIP().toString());

  // Respond differently based on which interface the client connected through
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    IPAddress clientIP = request->client()->remoteIP();
    // AP subnet usually 192.168.4.x  —  adjust if your AP uses a different range
    if (clientIP[0] == 192 && clientIP[1] == 168 && clientIP[2] == 4) {
      request->send(200, "text/html", "Hello from AP interface!");
    } else {
      request->send(200, "text/html", "Hello from STA interface!");
    }
  });

  server.begin();
}

// ---------------------------------------------------------------------------
//  loop()  –  not needed; AsyncWebServer runs in the background
// ---------------------------------------------------------------------------
void loop() {}
