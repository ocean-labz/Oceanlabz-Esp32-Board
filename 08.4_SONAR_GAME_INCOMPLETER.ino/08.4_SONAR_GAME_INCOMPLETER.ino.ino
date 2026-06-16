/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 08.4 - Steady Hand Sonar Game (experimental / work in progress)
 *
 * Description:
 *   A game where the player must hold their hand steady within a random
 *   target zone for a set period of time, using an HC-SR04 ultrasonic
 *   sensor as input.  Status is displayed via a web page.
 *
 * Hardware:
 *   - ESP32 development board
 *   - HC-SR04 ultrasonic module
 *     TRIG -> GPIO 5
 *     ECHO -> GPIO 18
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------------------------------------------------------------------------
// Pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kTrigPin = 5;
static constexpr uint8_t kEchoPin = 18;

// ---------------------------------------------------------------------------
// WiFi credentials  —  replace with your own network settings
// ---------------------------------------------------------------------------
static const char* kWiFiSSID     = "YOUR_SSID";
static const char* kWiFiPassword = "YOUR_PASSWORD";

// ---------------------------------------------------------------------------
// Game constants
// ---------------------------------------------------------------------------
static constexpr int  kMinDistanceCm = 10;
static constexpr int  kMaxDistanceCm = 100;
static constexpr int  kMinZoneWidth  = 5;
static constexpr int  kMaxZoneWidth  = 15;

static constexpr unsigned long kSettleTimeMs = 3000;   // Seconds to get into zone
static constexpr unsigned long kHoldTimeMs   = 5000;   // Seconds to stay in zone

// ---------------------------------------------------------------------------
// Game state machine
// ---------------------------------------------------------------------------
enum class GameState : uint8_t {
  kWaiting,
  kSettling,
  kHolding,
  kSuccess,
  kFailed
};

static GameState     gState           = GameState::kWaiting;
static unsigned long gStateStartMs    = 0;
static int           gTargetMin       = 0;
static int           gTargetMax       = 0;
static float         gCurrentDistance = 0.0f;

// ---------------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------------
static WebServer gServer(80);

// ---------------------------------------------------------------------------
// Measure distance in centimetres (returns -1 on timeout)
// ---------------------------------------------------------------------------
static float measureCm() {
  digitalWrite(kTrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(kTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(kTrigPin, LOW);

  const uint32_t duration = pulseIn(kEchoPin, HIGH, 30000);
  if (duration == 0) return -1.0f;

  return duration * 0.0343f / 2.0f;
}

// ---------------------------------------------------------------------------
// Generate a new random target zone
// ---------------------------------------------------------------------------
static void generateTargetZone() {
  const int zoneWidth = random(kMinZoneWidth, kMaxZoneWidth + 1);
  gTargetMin = random(kMinDistanceCm, kMaxDistanceCm - zoneWidth);
  gTargetMax = gTargetMin + zoneWidth;
}

// ---------------------------------------------------------------------------
// Convert the current game state to a short label string
// ---------------------------------------------------------------------------
static const char* stateLabel() {
  switch (gState) {
    case GameState::kWaiting:  return "Waiting";
    case GameState::kSettling: return "Settling";
    case GameState::kHolding:  return "Holding";
    case GameState::kSuccess:  return "Success";
    case GameState::kFailed:   return "Failed";
  }
  return "Unknown";
}

// ---------------------------------------------------------------------------
// Run one tick of the game state machine
// ---------------------------------------------------------------------------
static void tickGame() {
  gCurrentDistance = measureCm();
  if (gCurrentDistance < 0) return;

  const bool insideZone = (gCurrentDistance >= gTargetMin &&
                           gCurrentDistance <= gTargetMax);

  switch (gState) {
    case GameState::kWaiting:
      // Idle — waiting for a POST /start request
      break;

    case GameState::kSettling:
      if (millis() - gStateStartMs > kSettleTimeMs) {
        if (insideZone) {
          gState = GameState::kHolding;
          gStateStartMs = millis();
          Serial.println("Phase: holding.");
        } else {
          gState = GameState::kFailed;
          Serial.println("Failed — did not settle in time.");
        }
      }
      break;

    case GameState::kHolding:
      if (!insideZone) {
        gState = GameState::kFailed;
        Serial.println("Failed — moved out of zone.");
      } else if (millis() - gStateStartMs > kHoldTimeMs) {
        gState = GameState::kSuccess;
        Serial.println("Success! Held steady.");
      }
      break;

    case GameState::kSuccess:
    case GameState::kFailed:
      // Wait for reset
      break;
  }
}

// ---------------------------------------------------------------------------
// Build a JSON status string
// ---------------------------------------------------------------------------
static String buildStatusJson() {
  String json = "{";
  json += "\"state\":\"" + String(stateLabel()) + "\",";
  json += "\"distance\":" + String(gCurrentDistance, 1) + ",";
  json += "\"targetMin\":" + String(gTargetMin) + ",";
  json += "\"targetMax\":" + String(gTargetMax);
  json += "}";
  return json;
}

// ---------------------------------------------------------------------------
// Web handlers
// ---------------------------------------------------------------------------
static void handleRoot() {
  const char page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>OceanLabz Steady Hand Game</title>
  <style>
    body { font-family: Arial, sans-serif; background: #f4f7fb; padding: 24px 16px; }
    .card { max-width: 420px; margin: auto; background: #fff; border-radius: 14px; padding: 28px; box-shadow: 0 12px 30px rgba(0,0,0,0.08); text-align: center; }
    .brand { color: #2196f3; font-size: 13px; font-weight: bold; text-transform: uppercase; letter-spacing: 0.08em; }
    h1 { margin: 6px 0 16px; font-size: 22px; }
    .row { margin: 10px 0; font-size: 18px; }
    .val { color: #2196f3; font-weight: bold; }
    button { padding: 12px 24px; margin: 8px; border: 0; border-radius: 8px; font-size: 16px; font-weight: bold; cursor: pointer; }
    .btn-start { background: #2196f3; color: #fff; }
    .btn-reset { background: #e74c3c; color: #fff; }
  </style>
</head>
<body>
  <div class="card">
    <div class="brand">OceanLabz</div>
    <h1>Steady Hand Game</h1>
    <div class="row">Status: <span class="val" id="status">Waiting</span></div>
    <div class="row">Distance: <span class="val" id="distance">--</span> cm</div>
    <div class="row">Target: <span class="val" id="target">--</span></div>
    <br>
    <button class="btn-start" onclick="fetch('/start').then(poll)">Start</button>
    <button class="btn-reset" onclick="fetch('/reset').then(poll)">Reset</button>
  </div>
  <script>
    async function poll() {
      const r = await fetch('/status');
      const d = await r.json();
      document.getElementById('status').textContent = d.state;
      document.getElementById('distance').textContent = d.distance;
      document.getElementById('target').textContent = d.targetMin + ' - ' + d.targetMax + ' cm';
    }
    setInterval(poll, 500);
  </script>
</body>
</html>
  )rawliteral";
  gServer.send(200, "text/html", page);
}

static void handleStatus() {
  gServer.send(200, "application/json", buildStatusJson());
}

static void handleStart() {
  generateTargetZone();
  gState = GameState::kSettling;
  gStateStartMs = millis();
  Serial.println("Game started.");
  gServer.send(200, "text/plain", "Started");
}

static void handleReset() {
  gState = GameState::kWaiting;
  gCurrentDistance = 0.0f;
  Serial.println("Game reset.");
  gServer.send(200, "text/plain", "Reset");
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kTrigPin, OUTPUT);
  pinMode(kEchoPin, INPUT);

  WiFi.begin(kWiFiSSID, kWiFiPassword);
  Serial.print("Connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print('.');
  }
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  gServer.on("/",         handleRoot);
  gServer.on("/status",   handleStatus);
  gServer.on("/start",    handleStart);
  gServer.on("/reset",    handleReset);
  gServer.begin();
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  gServer.handleClient();
  tickGame();
  delay(100);
}
