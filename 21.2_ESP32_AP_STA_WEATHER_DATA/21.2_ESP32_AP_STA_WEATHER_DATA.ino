#include <WiFi.h>
#include <HTTPClient.h>
#include <ESPAsyncWebServer.h>
#include <ArduinoJson.h>

namespace OceanLabzWeatherStation {

constexpr char kStaSsid[] = "YOUR_WIFI_SSID";
constexpr char kStaPassword[] = "YOUR_WIFI_PASSWORD";
constexpr char kApSsid[] = "OceanLabz-Weather";
constexpr char kApPassword[] = "12345678";
constexpr char kOpenWeatherApiKey[] = "YOUR_OPENWEATHER_API_KEY";
constexpr char kCity[] = "Delhi";
constexpr uint16_t kHttpPort = 80;
constexpr unsigned long kWeatherUpdateIntervalMs = 60000;

AsyncWebServer server(kHttpPort);
String weatherSummary = "Fetching weather data...";
unsigned long lastWeatherUpdateMs = 0;

const char kDashboardPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz Weather Dashboard</title>
  <style>
    body {
      margin: 0;
      font-family: Arial, sans-serif;
      background: #f4f7fb;
      color: #1f2933;
      padding: 24px 16px;
    }

    .card {
      max-width: 520px;
      margin: 0 auto;
      background: #ffffff;
      border-radius: 14px;
      padding: 24px;
      box-shadow: 0 12px 30px rgba(15, 23, 42, 0.08);
    }

    .brand {
      display: inline-block;
      margin-bottom: 8px;
      color: #2196f3;
      font-size: 13px;
      font-weight: bold;
      letter-spacing: 0.08em;
      text-transform: uppercase;
    }

    h1 {
      margin: 0 0 8px;
      color: #2196f3;
    }

    p {
      line-height: 1.6;
      color: #52606d;
    }

    .weather-box {
      margin-top: 18px;
      padding: 16px;
      border-radius: 10px;
      background: #eef6ff;
      border: 1px solid #d6e9ff;
    }
  </style>
</head>
<body>
  <main class="card">
    <span class="brand">OceanLabz</span>
    <h1>ESP32 Weather Dashboard</h1>
    <p>This page is served from the ESP32 while it works in AP + STA mode.</p>
    <div class="weather-box">%WEATHER%</div>
  </main>
</body>
</html>
)rawliteral";

String buildDashboardPage() {
  String page = kDashboardPage;
  page.replace("%WEATHER%", weatherSummary);
  return page;
}

void fetchWeather() {
  if (WiFi.status() != WL_CONNECTED) {
    weatherSummary = "Weather update skipped because the ESP32 is not connected to the internet.";
    return;
  }

  if (String(kOpenWeatherApiKey) == "YOUR_OPENWEATHER_API_KEY") {
    weatherSummary = "Add your OpenWeather API key in the sketch before using live weather updates.";
    return;
  }

  HTTPClient http;
  const String requestUrl =
      "http://api.openweathermap.org/data/2.5/weather?q=" + String(kCity) +
      "&appid=" + String(kOpenWeatherApiKey) +
      "&units=metric";

  http.begin(requestUrl);
  const int httpCode = http.GET();

  if (httpCode <= 0) {
    weatherSummary = "Weather request failed. Check internet access and API settings.";
    http.end();
    return;
  }

  DynamicJsonDocument doc(4096);
  const DeserializationError error = deserializeJson(doc, http.getString());
  http.end();

  if (error) {
    weatherSummary = "Weather response could not be parsed.";
    return;
  }

  const float temperatureC = doc["main"]["temp"] | 0.0f;
  const String condition = doc["weather"][0]["main"] | "Unknown";

  weatherSummary = "City: " + String(kCity);
  weatherSummary += "<br>Temperature: " + String(temperatureC, 1) + " &deg;C";
  weatherSummary += "<br>Condition: " + condition;
  lastWeatherUpdateMs = millis();
}

void connectToWiFi() {
  WiFi.begin(kStaSsid, kStaPassword);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }

  Serial.println();
  Serial.println("Connected to the internet.");
  Serial.println("STA IP: " + WiFi.localIP().toString());
}

void configureAccessPoint() {
  WiFi.softAP(kApSsid, kApPassword);
  Serial.println("OceanLabz AP started.");
  Serial.println("AP IP: " + WiFi.softAPIP().toString());
}

void configureRoutes() {
  server.on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
    request->send(200, "text/html", buildDashboardPage());
  });
}

}  // namespace OceanLabzWeatherStation

using namespace OceanLabzWeatherStation;

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_AP_STA);

  configureAccessPoint();
  connectToWiFi();
  fetchWeather();
  configureRoutes();
  server.begin();
}

void loop() {
  if (millis() - lastWeatherUpdateMs >= kWeatherUpdateIntervalMs) {
    fetchWeather();
  }
}
