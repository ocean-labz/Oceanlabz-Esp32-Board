#include <WiFi.h>
#include <WebServer.h>
#include <SPIFFS.h>

namespace OceanLabzWiFiConfigurator {

constexpr uint16_t kServerPort = 80;
constexpr unsigned long kConnectionTimeoutMs = 10000;
constexpr unsigned long kRestartDelayMs = 2000;
constexpr char kCredentialFile[] = "/wifi.txt";
constexpr char kApSsid[] = "OL-ESP32-WIFI-CONFIGURATOR";
constexpr char kApPassword[] = "12345678";

WebServer server(kServerPort);

const char kSetupPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz ESP32 WiFi Configurator</title>
  <style>
    :root {
      color-scheme: light;
      --ol-primary: #2196f3;
      --ol-primary-dark: #1976d2;
      --ol-bg: #f4f7fb;
      --ol-card: #ffffff;
      --ol-text: #1f2933;
      --ol-muted: #52606d;
      --ol-border: #d9e2ec;
    }

    * {
      box-sizing: border-box;
    }

    body {
      margin: 0;
      font-family: Arial, sans-serif;
      background: var(--ol-bg);
      color: var(--ol-text);
      padding: 24px 16px;
    }

    .card {
      max-width: 560px;
      margin: 0 auto;
      background: var(--ol-card);
      border-radius: 14px;
      padding: 24px;
      box-shadow: 0 12px 30px rgba(15, 23, 42, 0.08);
    }

    .brand {
      display: inline-block;
      margin-bottom: 8px;
      font-size: 13px;
      font-weight: bold;
      letter-spacing: 0.08em;
      text-transform: uppercase;
      color: var(--ol-primary);
    }

    h1 {
      margin: 0 0 8px;
      font-size: 28px;
    }

    p {
      margin: 0 0 18px;
      line-height: 1.5;
      color: var(--ol-muted);
    }

    label {
      display: block;
      margin-bottom: 6px;
      font-weight: bold;
    }

    select,
    input[type="password"],
    button {
      width: 100%;
      border-radius: 8px;
      font-size: 16px;
    }

    select,
    input[type="password"] {
      padding: 12px;
      margin-bottom: 16px;
      border: 1px solid var(--ol-border);
      background: #fff;
    }

    button {
      border: 0;
      padding: 12px 16px;
      background: var(--ol-primary);
      color: #fff;
      font-weight: bold;
      cursor: pointer;
    }

    button:hover {
      background: var(--ol-primary-dark);
    }

    .footer {
      margin-top: 18px;
      font-size: 13px;
      color: var(--ol-muted);
    }
  </style>
</head>
<body>
  <main class="card">
    <span class="brand">OceanLabz</span>
    <h1>ESP32 WiFi Configurator</h1>
    <p>Select a nearby network, enter the password, and let the board restart with the saved credentials.</p>
    <form action="/save" method="post">
      <label for="ssid">WiFi network</label>
      <select name="ssid" id="ssid">
        %OPTIONS%
      </select>

      <label for="pass">Password</label>
      <input type="password" id="pass" name="pass" placeholder="Enter WiFi password">

      <button type="submit">Save and Connect</button>
    </form>
    <div class="footer">Default portal address: http://192.168.4.1</div>
  </main>
</body>
</html>
)rawliteral";

const char kConnectedPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz ESP32 Connected</title>
  <style>
    body {
      margin: 0;
      font-family: Arial, sans-serif;
      background: #f4f7fb;
      padding: 24px 16px;
    }

    .card {
      max-width: 460px;
      margin: 0 auto;
      background: #ffffff;
      border-radius: 14px;
      padding: 24px;
      box-shadow: 0 12px 30px rgba(15, 23, 42, 0.08);
      text-align: center;
    }

    h1 {
      color: #2196f3;
      margin-top: 0;
    }

    p {
      color: #52606d;
      line-height: 1.5;
    }

    button {
      width: 100%;
      border: 0;
      border-radius: 8px;
      padding: 12px 16px;
      font-size: 16px;
      font-weight: bold;
      background: #2196f3;
      color: #ffffff;
      cursor: pointer;
    }

    button:hover {
      background: #1976d2;
    }
  </style>
</head>
<body>
  <main class="card">
    <h1>OceanLabz Connected</h1>
    <p>The ESP32 is connected to WiFi and serving this page from station mode.</p>
    <p><strong>IP address:</strong> %IP%</p>
    <form action="/clear" method="post">
      <button type="submit">Clear Saved Credentials</button>
    </form>
  </main>
</body>
</html>
)rawliteral";

const char kClearedPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz Credentials Cleared</title>
  <style>
    body {
      margin: 0;
      font-family: Arial, sans-serif;
      background: #f4f7fb;
      padding: 24px 16px;
    }

    .card {
      max-width: 460px;
      margin: 0 auto;
      background: #ffffff;
      border-radius: 14px;
      padding: 24px;
      box-shadow: 0 12px 30px rgba(15, 23, 42, 0.08);
      text-align: center;
    }

    h1 {
      color: #2196f3;
      margin-top: 0;
    }

    p {
      color: #52606d;
      line-height: 1.5;
    }
  </style>
</head>
<body>
  <main class="card">
    <h1>Credentials Cleared</h1>
    <p>Saved WiFi details were removed successfully.</p>
    <p>The board will restart in access point mode.</p>
  </main>
</body>
</html>
)rawliteral";

String buildSetupPage() {
  WiFi.scanDelete();
  const int networkCount = WiFi.scanNetworks();

  String options;
  for (int index = 0; index < networkCount; ++index) {
    options += "<option value=\"" + WiFi.SSID(index) + "\">";
    options += WiFi.SSID(index) + " (" + String(WiFi.RSSI(index)) + " dBm)";
    options += "</option>\n";
  }

  if (networkCount == 0) {
    options = "<option disabled>No networks found</option>";
  }

  String page = kSetupPage;
  page.replace("%OPTIONS%", options);
  return page;
}

bool loadCredentials(String& ssid, String& password) {
  if (!SPIFFS.exists(kCredentialFile)) {
    return false;
  }

  File credentialFile = SPIFFS.open(kCredentialFile, "r");
  if (!credentialFile) {
    return false;
  }

  ssid = credentialFile.readStringUntil('\n');
  password = credentialFile.readStringUntil('\n');
  credentialFile.close();

  ssid.trim();
  password.trim();
  return ssid.length() > 0;
}

bool saveCredentials(const String& ssid, const String& password) {
  File credentialFile = SPIFFS.open(kCredentialFile, "w");
  if (!credentialFile) {
    return false;
  }

  credentialFile.println(ssid);
  credentialFile.println(password);
  credentialFile.close();
  return true;
}

void handleConnectedPage();
void handleClear();

void handleRoot() {
  server.send(200, "text/html", buildSetupPage());
}

void handleSave() {
  const String ssid = server.arg("ssid");
  const String password = server.arg("pass");

  Serial.println("Received WiFi credentials:");
  Serial.println("SSID: " + ssid);
  Serial.println("Password length: " + String(password.length()));

  if (!saveCredentials(ssid, password)) {
    server.send(500, "text/plain", "Failed to save WiFi credentials.");
    return;
  }

  server.send(200, "text/html", "<h2>OceanLabz: credentials saved. Restarting...</h2>");
  delay(kRestartDelayMs);
  ESP.restart();
}

void handleConnectedPage() {
  String page = kConnectedPage;
  page.replace("%IP%", WiFi.localIP().toString());
  server.send(200, "text/html", page);
}

void handleClear() {
  if (SPIFFS.exists(kCredentialFile)) {
    SPIFFS.remove(kCredentialFile);
    Serial.println("Deleted saved WiFi credentials.");
  }

  WiFi.disconnect(true, true);
  delay(500);
  WiFi.mode(WIFI_OFF);
  delay(500);

  server.send(200, "text/html", kClearedPage);
  delay(kRestartDelayMs);
  ESP.restart();
}

void startAccessPointMode() {
  WiFi.disconnect(true, true);
  WiFi.mode(WIFI_OFF);
  delay(300);

  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(kApSsid, kApPassword);

  Serial.println("Started OceanLabz AP mode.");
  Serial.println("SSID: " + String(kApSsid));
  Serial.println("Open http://192.168.4.1 to configure WiFi.");

  server.on("/", handleRoot);
  server.on("/save", HTTP_POST, handleSave);
  server.begin();
}

void startConnectedServer() {
  server.on("/", handleConnectedPage);
  server.on("/clear", HTTP_POST, handleClear);
  server.begin();
}

void tryConnectToSavedWiFi() {
  String ssid;
  String password;

  if (!loadCredentials(ssid, password)) {
    Serial.println("No saved credentials found. Starting AP mode.");
    startAccessPointMode();
    return;
  }

  WiFi.begin(ssid.c_str(), password.c_str());
  Serial.print("Connecting to ");
  Serial.println(ssid);

  const unsigned long startTime = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startTime < kConnectionTimeoutMs) {
    delay(500);
    Serial.print('.');
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("Connected successfully.");
    Serial.println("IP: " + WiFi.localIP().toString());
    startConnectedServer();
    return;
  }

  Serial.println();
  Serial.println("Connection failed. Returning to AP mode.");
  startAccessPointMode();
}

}  // namespace OceanLabzWiFiConfigurator

using namespace OceanLabzWiFiConfigurator;

void setup() {
  Serial.begin(115200);

  if (!SPIFFS.begin(true)) {
    Serial.println("Failed to mount SPIFFS.");
    return;
  }

  WiFi.mode(WIFI_AP_STA);
  tryConnectToSavedWiFi();
}

void loop() {
  server.handleClient();
}
