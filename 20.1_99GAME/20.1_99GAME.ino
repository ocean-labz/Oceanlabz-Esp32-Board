/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 20.1 - Fast Counting Game (99 Game)                          *
 *  Hardware  : ESP32 + Push button (GPIO 4)  —  AP mode                   *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

// ---------------------------------------------------------------------------
//  Access Point credentials
// ---------------------------------------------------------------------------
static const char* kApSsid     = "ESP32_CountingGame";
static const char* kApPassword = "123456789";    /* minimum 8 chars          */

// ---------------------------------------------------------------------------
//  Pin & game constants
// ---------------------------------------------------------------------------
static constexpr uint8_t kButtonPin        = 4;
static constexpr uint16_t kMaxCounter      = 9999;
static constexpr uint8_t  kUpdateSpeedMs   = 10;   /* counter tick interval  */
static constexpr uint16_t kDebounceDelayMs = 50;

WebServer           server(80);
WebSocketsServer    webSocket(81);

// ---------------------------------------------------------------------------
//  Game state
// ---------------------------------------------------------------------------
volatile int16_t    gCounter      = 0;
bool                gCounting     = false;
bool                gGameOver     = false;
unsigned long       gLastUpdate   = 0;
unsigned long       gLastDebounce = 0;

// ---------------------------------------------------------------------------
//  WebSocket event handler
// ---------------------------------------------------------------------------
void webSocketEvent(uint8_t num, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_DISCONNECTED:
      Serial.printf("[%u] Disconnected\n", num);
      break;
    case WStype_CONNECTED: {
      IPAddress ip = webSocket.remoteIP(num);
      Serial.printf("[%u] Connected from %d.%d.%d.%d\n", num, ip[0], ip[1], ip[2], ip[3]);
      // Send current state immediately
      String json = "{\"counter\":" + String(gCounter) +
                    ",\"counting\":" + String(gCounting) +
                    ",\"gameOver\":" + String(gGameOver) + "}";
      webSocket.sendTXT(num, json);
      break;
    }
    case WStype_TEXT:
      break;
  }
}

// ---------------------------------------------------------------------------
//  Broadcast game state to all connected clients
// ---------------------------------------------------------------------------
void broadcastGameState() {
  String json = "{\"counter\":" + String(gCounter) +
                ",\"counting\":" + String(gCounting) +
                ",\"gameOver\":" + String(gGameOver) + "}";
  webSocket.broadcastTXT(json);
}

// ---------------------------------------------------------------------------
//  Root HTML  –  counting game UI with WebSocket
// ---------------------------------------------------------------------------
void handleRoot() {
  String html = R"=====(
<!DOCTYPE html><html><head>
<meta name='viewport' content='width=device-width, initial-scale=1'>
<title>Fast Counting Game — OceanLabz</title>
<style>
  body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background: #1a1a2e; color: white; }
  h1 { color: #e94560; }
  #counter { font-size: 72px; font-weight: bold; margin: 30px; color: #00ffcc; transition: all 0.1s ease-out; }
  .counter-animate { transform: scale(1.05); }
  .button { background-color: #0f3460; border: none; color: white; padding: 15px 32px; text-align: center; text-decoration: none; display: inline-block; font-size: 16px; margin: 10px; cursor: pointer; border-radius: 5px; }
  .button:hover { background-color: #16213e; }
  .button:disabled { background-color: #555; cursor: not-allowed; }
  .win { color: #27ae60; animation: pulse 0.5s infinite alternate; }
  .lose { color: #e74c3c; }
  @keyframes pulse { from { transform: scale(1); } to { transform: scale(1.1); } }
  #message { min-height: 24px; margin: 20px; font-size: 18px; }
</style>
<script>
  var websocket;
  function initWebSocket() {
    websocket = new WebSocket('ws://' + window.location.hostname + ':81/');
    websocket.onopen    = function(e) { console.log('WS Connected'); };
    websocket.onclose   = function(e) { setTimeout(initWebSocket, 500); };
    websocket.onmessage = function(e) { updateGameState(JSON.parse(e.data)); };
  }
  function updateGameState(data) {
    var counterEl  = document.getElementById('counter');
    var buttonEl   = document.getElementById('gameButton');
    var messageEl  = document.getElementById('message');
    counterEl.classList.add('counter-animate');
    setTimeout(function() { counterEl.classList.remove('counter-animate'); }, 100);
    counterEl.textContent = data.counter;
    if (data.gameOver) {
      buttonEl.textContent = 'Play Again';
      buttonEl.disabled = false;
      buttonEl.onclick = function() { window.location.href = '/start'; };
      if (data.counter == 9999) {
        counterEl.className = 'win';
        messageEl.innerHTML = '<span style="color:#27ae60">✓ YOU WIN!</span> Pressed exactly at 9999!';
      } else {
        counterEl.className = 'lose';
        messageEl.innerHTML = '<span style="color:#e74c3c">✗ Pressed at ' + data.counter + '</span>. Try again!';
      }
    } else if (data.counting) {
      buttonEl.textContent = 'Game Running';
      buttonEl.disabled = true;
      messageEl.textContent = 'Press the physical button when counter reaches 9999!';
      counterEl.className = '';
    } else {
      counterEl.textContent = 'Ready?';
      counterEl.className = '';
      buttonEl.textContent = 'Start Game';
      buttonEl.disabled = false;
      buttonEl.onclick = function() { window.location.href = '/start'; };
      messageEl.textContent = '';
    }
  }
  window.onload = function() { initWebSocket(); };
</script>
</head>
<body>
  <h1>🎮 OceanLabz Fast Counting Game</h1>
  <div id="counter">Ready?</div>
  <button id="gameButton" class="button">Start Game</button>
  <div id="message"></div>
</body>
</html>
  )=====";
  server.send(200, "text/html", html);
}

// ---------------------------------------------------------------------------
//  /start  –  begin a new game
// ---------------------------------------------------------------------------
void handleStart() {
  gCounter    = 0;
  gCounting   = true;
  gGameOver   = false;
  gLastUpdate = millis();
  Serial.println("Game started!");
  broadcastGameState();
  server.sendHeader("Location", "/");
  server.send(303);
}

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kButtonPin, INPUT_PULLUP);

  WiFi.softAP(kApSsid, kApPassword);
  Serial.print("AP \"");
  Serial.print(kApSsid);
  Serial.println("\" started");
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/",      handleRoot);
  server.on("/start", handleStart);
  server.begin();

  webSocket.begin();
  webSocket.onEvent(webSocketEvent);
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();
  webSocket.loop();

  if (gCounting) {
    unsigned long now = millis();
    if (now - gLastUpdate >= kUpdateSpeedMs) {
      gCounter++;
      gLastUpdate = now;

      // Throttle broadcast to every 10 counts
      if (gCounter % 10 == 0 || gCounter >= kMaxCounter) {
        broadcastGameState();
      }
      if (gCounter >= kMaxCounter) {
        gCounting = false;
        gGameOver = true;
        broadcastGameState();
        Serial.println("Game over — counter reached 9999");
      }
    }

    // Button press (debounced)
    if (digitalRead(kButtonPin) == LOW) {
      unsigned long now2 = millis();
      if (now2 - gLastDebounce > kDebounceDelayMs) {
        gCounting   = false;
        gGameOver   = true;
        gLastDebounce = now2;
        broadcastGameState();
        Serial.println("Button pressed at count: " + String(gCounter));
      }
    }
  }
}