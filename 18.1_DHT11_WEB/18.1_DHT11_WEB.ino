/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 18.1 - DHT11 Temperature Web Monitor                         *
 *  Hardware  : ESP32 + DHT11 sensor (GPIO 4)                               *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>

// ---------------------------------------------------------------------------
//  Wi-Fi credentials  –  replace with your own
// ---------------------------------------------------------------------------
static const char* kWiFiSsid     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
//  DHT sensor configuration
// ---------------------------------------------------------------------------
static constexpr uint8_t kDhtPin  = 4;
static constexpr uint8_t kDhtType = DHT11;

DHT       gDht(kDhtPin, kDhtType);
WebServer server(80);

float     gCurrentTemp = 0.0f;

// ---------------------------------------------------------------------------
//  Root HTML  –  smart mood weather UI
// ---------------------------------------------------------------------------
void handleRoot() {
  String html = R"====(
    <!DOCTYPE html>
    <html>
    <head>
      <meta charset="UTF-8">
      <meta name="viewport" content="width=device-width, initial-scale=1">
      <title>OceanLabz Smart Weather</title>
      <style>
        body {
          margin: 0; font-family: 'Segoe UI', sans-serif;
          background: linear-gradient(135deg, #89f7fe, #66a6ff);
          height: 100vh; display: flex; align-items: center; justify-content: center;
        }
        .card {
          background: rgba(255,255,255,0.1); box-shadow: 0 8px 32px 0 rgba(31,38,135,0.37);
          backdrop-filter: blur(8px); border-radius: 20px; padding: 40px; text-align: center;
          color: black; max-width: 90%;
        }
        #temp { font-size: 64px; font-weight: bold; }
        #message { font-size: 24px; margin-top: 10px; }
        #icon { font-size: 64px; margin-top: 10px; }
        @keyframes shake {
          0%   { transform: translate(1px, 1px) rotate(0deg); }
          10%  { transform: translate(-1px, -2px) rotate(-1deg); }
          20%  { transform: translate(-3px, 0px) rotate(1deg); }
          30%  { transform: translate(3px, 2px) rotate(0deg); }
          40%  { transform: translate(1px, -1px) rotate(1deg); }
          50%  { transform: translate(-1px, 2px) rotate(-1deg); }
          60%  { transform: translate(-3px, 1px) rotate(0deg); }
          70%  { transform: translate(3px, 1px) rotate(-1deg); }
          80%  { transform: translate(-1px, -1px) rotate(1deg); }
          90%  { transform: translate(1px, 2px) rotate(0deg); }
          100% { transform: translate(1px, -2px) rotate(-1deg); }
        }
        .shake { animation: shake 0.5s infinite; }
      </style>
    </head>
    <body>
      <div class="card">
        <div id="icon">⛅</div>
        <div id="temp">-- °C</div>
        <div id="message">Loading...</div>
      </div>
      <script>
        function fetchTemp() {
          fetch("/temp")
            .then(r => r.json())
            .then(data => {
              let t = data.temp;
              document.getElementById("temp").innerHTML = t + " &deg;C";
              document.querySelector(".card").classList.remove("shake");
              if (t > 50) {
                document.body.style.background = "linear-gradient(135deg, #8e0e00, #1f1c18)";
                document.getElementById("message").innerText = "🔥 EMERGENCY! Possible fire detected!";
                document.getElementById("icon").innerText = "🚨";
                document.querySelector(".card").classList.add("shake");
              } else if (t > 30) {
                document.body.style.background = "linear-gradient(135deg, #f77062, #fe5196)";
                document.getElementById("message").innerText = "Hot weather 🔥 — Stay hydrated!";
                document.getElementById("icon").innerText = "🥵";
              } else if (t >= 20) {
                document.body.style.background = "linear-gradient(135deg, #a1ffce, #faffd1)";
                document.getElementById("message").innerText = "Perfect weather 🌤️ — Time for a walk!";
                document.getElementById("icon").innerText = "🚶";
              } else {
                document.body.style.background = "linear-gradient(135deg, #74ebd5, #acb6e5)";
                document.getElementById("message").innerText = "Cool day ❄️ — Stay cozy!";
                document.getElementById("icon").innerText = "🧣";
              }
            })
            .catch(() => { document.getElementById("message").innerText = "Error fetching data."; });
        }
        fetchTemp();
        setInterval(fetchTemp, 5000);
      </script>
    </body>
    </html>
  )====";
  server.send(200, "text/html", html);
}

// ---------------------------------------------------------------------------
//  JSON temperature endpoint
// ---------------------------------------------------------------------------
void handleTemp() {
  float t = gDht.readTemperature();
  if (isnan(t)) {
    server.send(500, "application/json", "{\"error\":\"Sensor read failed\"}");
    return;
  }
  gCurrentTemp = t;
  String json = "{\"temp\":" + String(gCurrentTemp, 1) + "}";
  server.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  gDht.begin();

  WiFi.begin(kWiFiSsid, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  server.on("/",     handleRoot);
  server.on("/temp", handleTemp);
  server.begin();
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();
}
