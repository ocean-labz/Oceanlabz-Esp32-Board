/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 17.2 - Sa Re Ga Ma Buzzer Melody (Wi-Fi control)             *
 *  Hardware  : ESP32 + Piezo Buzzer (GPIO 4)                               *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Ticker.h>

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
//  Melody notes (Indian classical Sa Re Ga Ma)
// ---------------------------------------------------------------------------
static constexpr uint16_t kMelody[] = {261, 294, 329, 349, 392, 440, 493, 523};
static constexpr uint8_t  kNumNotes = sizeof(kMelody) / sizeof(kMelody[0]);

// ---------------------------------------------------------------------------
//  Playback state
// ---------------------------------------------------------------------------
volatile bool       gIsPlayingMelody  = false;
volatile uint8_t    gMelodyIndex      = 0;
volatile uint16_t   gNoteDurationMs   = 500;   /* default speed: medium      */

Ticker gMelodyTicker;

// ---------------------------------------------------------------------------
//  Melody step  –  called by Ticker
// ---------------------------------------------------------------------------
void playNextNote() {
  if (!gIsPlayingMelody) {
    noTone(kBuzzerPin);
    gMelodyTicker.detach();
    return;
  }
  tone(kBuzzerPin, kMelody[gMelodyIndex]);
  gMelodyIndex = (gMelodyIndex + 1) % kNumNotes;
}

// ---------------------------------------------------------------------------
//  Web handlers
// ---------------------------------------------------------------------------

// --- Root HTML ---
void handleRoot() {
  String html = R"rawliteral(
  <!DOCTYPE html>
  <html>
  <head>
    <title>Sa Re Ga Ma — OceanLabz Buzzer</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
      body { background: #1a1a2e; color: white; text-align: center; font-family: sans-serif; padding-top: 40px; }
      h2 { color: #e94560; }
      button { background: #0f3460; border: none; color: white; padding: 15px 30px; margin: 8px; font-size: 18px; border-radius: 10px; cursor: pointer; }
      button:hover { background: #16213e; }
      .note-buttons { display: flex; flex-wrap: wrap; justify-content: center; max-width: 600px; margin: 0 auto; }
    </style>
    <script>
      function playNote(freq) { fetch("/tone?freq=" + freq); }
      function stopNote()     { fetch("/stop"); }
      function playMelody(speed) { fetch("/melody?speed=" + speed); }
    </script>
  </head>
  <body>
    <h2>🎶 Sa Re Ga Ma — OceanLabz Buzzer 🎶</h2>
    <div class="note-buttons">
      <button onclick="playNote(261)">Sa</button>
      <button onclick="playNote(294)">Re</button>
      <button onclick="playNote(329)">Ga</button>
      <button onclick="playNote(349)">Ma</button>
      <button onclick="playNote(392)">Pa</button>
      <button onclick="playNote(440)">Dha</button>
      <button onclick="playNote(493)">Ni</button>
      <button onclick="playNote(523)">Sa′</button>
    </div>
    <br><br>
    <button onclick="stopNote()" style="background:#e94560;">Stop</button>
    <h3>Play Full Melody</h3>
    <button onclick="playMelody(1000)">Slow</button>
    <button onclick="playMelody(500)">Medium</button>
    <button onclick="playMelody(250)">Fast</button>
  </body>
  </html>
  )rawliteral";
  server.send(200, "text/html", html);
}

// --- Single tone ---
void handleTone() {
  if (server.hasArg("freq")) {
    int freq = server.arg("freq").toInt();
    gMelodyTicker.detach();
    gIsPlayingMelody = false;
    tone(kBuzzerPin, freq);
    server.send(200, "text/plain", "OK");
  } else {
    server.send(400, "text/plain", "Missing freq");
  }
}

// --- Stop ---
void handleStop() {
  noTone(kBuzzerPin);
  gIsPlayingMelody = false;
  gMelodyTicker.detach();
  server.send(200, "text/plain", "Stopped");
}

// --- Start melody ---
void handleMelody() {
  if (server.hasArg("speed")) {
    gNoteDurationMs = server.arg("speed").toInt();
    gMelodyIndex    = 0;
    gIsPlayingMelody = true;
    gMelodyTicker.attach_ms(gNoteDurationMs, playNextNote);
    server.send(200, "text/plain", "Melody playing");
  } else {
    server.send(400, "text/plain", "Missing speed");
  }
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
  Serial.println("\nConnected. IP: " + WiFi.localIP().toString());

  server.on("/",       handleRoot);
  server.on("/tone",   handleTone);
  server.on("/stop",   handleStop);
  server.on("/melody", handleMelody);
  server.begin();
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();
}
