/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 16.2 - ESP32 Web Tetris (joystick control, AP mode)          *
 *  Hardware  : ESP32 + Joystick module (VRX, VRY, SW)                     *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------------------------------------------------------------------------
//  Joystick pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kVrxPin = 32;
static constexpr uint8_t kVryPin = 33;
static constexpr uint8_t kSwPin  = 4;

// ---------------------------------------------------------------------------
//  Joystick thresholds
// ---------------------------------------------------------------------------
static constexpr int16_t kDeadzone = 400;   /* centre dead-zone               */

WebServer server(80);

// ---------------------------------------------------------------------------
//  Edge-triggered flags (prevent repeated firing)
// ---------------------------------------------------------------------------
bool gLeftTriggered    = false;
bool gRightTriggered   = false;
bool gDownTriggered    = false;
bool gRotateTriggered  = false;

// ---------------------------------------------------------------------------
//  Wi-Fi AP credentials
// ---------------------------------------------------------------------------
static const char* kApSsid     = "ESP32-TETRIS";
static const char* kApPassword = "12345678";

// ---------------------------------------------------------------------------
//  Full Tetris HTML (PROGMEM) — joystick controlled via /input
// ---------------------------------------------------------------------------
const char kTetrisHtml[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <title>OceanLabz Joystick Tetris</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { background: #111; color: white; text-align: center; font-family: sans-serif; }
    canvas { background: #000; margin-top: 20px; border: 2px solid #00ffcc; }
    h2 { color: #00ffcc; }
  </style>
</head>
<body>
  <h2>🕹️ OceanLabz Joystick Tetris</h2>
  <p id="score">Score: 0</p>
  <canvas id="tetris" width="200" height="400"></canvas>
  <script>
    const canvas = document.getElementById('tetris');
    const context = canvas.getContext('2d');
    context.scale(20, 20);

    const colors = [null,'#FF0D72','#0DC2FF','#0DFF72','#F538FF','#FF8E0D','#FFE138','#3877FF'];
    const arena = createMatrix(10, 20);
    const player = { pos: {x:0, y:0}, matrix: null, score: 0 };

    function createMatrix(w, h) {
      const matrix = [];
      while (h--) matrix.push(new Array(w).fill(0));
      return matrix;
    }

    function createPiece(type) {
      if (type === 'T') return [[0,1,0],[1,1,1],[0,0,0]];
      if (type === 'O') return [[2,2],[2,2]];
      if (type === 'L') return [[0,3,0],[0,3,0],[0,3,3]];
      if (type === 'J') return [[0,4,0],[0,4,0],[4,4,0]];
      if (type === 'I') return [[0,5,0,0],[0,5,0,0],[0,5,0,0],[0,5,0,0]];
      if (type === 'S') return [[0,6,6],[6,6,0],[0,0,0]];
      if (type === 'Z') return [[7,7,0],[0,7,7],[0,0,0]];
    }

    function drawMatrix(matrix, offset) {
      matrix.forEach((row, y) => {
        row.forEach((value, x) => {
          if (value !== 0) {
            context.fillStyle = colors[value];
            context.fillRect(x + offset.x, y + offset.y, 1, 1);
          }
        });
      });
    }

    function draw() {
      context.fillStyle = '#000';
      context.fillRect(0, 0, canvas.width, canvas.height);
      drawMatrix(arena, {x:0, y:0});
      drawMatrix(player.matrix, player.pos);
    }

    function merge(a, p) {
      p.matrix.forEach((row, y) => {
        row.forEach((value, x) => {
          if (value !== 0) a[y + p.pos.y][x + p.pos.x] = value;
        });
      });
    }

    function collide(a, p) {
      const [m, o] = [p.matrix, p.pos];
      for (let y = 0; y < m.length; ++y)
        for (let x = 0; x < m[y].length; ++x)
          if (m[y][x] !== 0 && (a[y + o.y] && a[y + o.y][x + o.x]) !== 0) return true;
      return false;
    }

    function playerDrop() {
      player.pos.y++;
      if (collide(arena, player)) {
        player.pos.y--;
        merge(arena, player);
        playerReset();
        arenaSweep();
      }
      dropCounter = 0;
    }

    function playerMove(dir) {
      player.pos.x += dir;
      if (collide(arena, player)) player.pos.x -= dir;
    }

    function playerRotate(dir) {
      const pos = player.pos.x;
      let offset = 1;
      rotate(player.matrix, dir);
      while (collide(arena, player)) {
        player.pos.x += offset;
        offset = -(offset + (offset > 0 ? 1 : -1));
        if (offset > player.matrix[0].length) {
          rotate(player.matrix, -dir);
          player.pos.x = pos;
          return;
        }
      }
    }

    function rotate(matrix, dir) {
      for (let y = 0; y < matrix.length; ++y)
        for (let x = 0; x < y; ++x)
          [matrix[x][y], matrix[y][x]] = [matrix[y][x], matrix[x][y]];
      if (dir > 0) matrix.forEach(row => row.reverse());
      else matrix.reverse();
    }

    function playerReset() {
      const pieces = 'TJLOSZI';
      player.matrix = createPiece(pieces[Math.floor(Math.random() * pieces.length)]);
      player.pos.y = 0;
      player.pos.x = (arena[0].length / 2 | 0) - (player.matrix[0].length / 2 | 0);
      if (collide(arena, player)) {
        arena.forEach(row => row.fill(0));
        player.score = 0;
      }
      document.getElementById('score').innerText = 'Score: ' + player.score;
    }

    function arenaSweep() {
      let rowCount = 1;
      outer: for (let y = arena.length - 1; y > 0; --y) {
        for (let x = 0; x < arena[y].length; ++x)
          if (arena[y][x] === 0) continue outer;
        const row = arena.splice(y, 1)[0].fill(0);
        arena.unshift(row);
        ++y;
        player.score += rowCount * 10;
        rowCount *= 2;
      }
    }

    let dropCounter = 0;
    let dropInterval = 1000;
    let originalDropInterval = dropInterval;
    let lastTime = 0;

    function update(time = 0) {
      const deltaTime = time - lastTime;
      lastTime = time;
      dropCounter += deltaTime;
      if (dropCounter > dropInterval) playerDrop();
      draw();
      requestAnimationFrame(update);
    }

    document.addEventListener('keydown', event => {
      if (event.keyCode === 37) playerMove(-1);
      else if (event.keyCode === 39) playerMove(1);
      else if (event.keyCode === 40) playerDrop();
      else if (event.keyCode === 81) playerRotate(-1);
      else if (event.keyCode === 87) playerRotate(1);
    });

    function simulateKey(code) {
      document.dispatchEvent(new KeyboardEvent('keydown', {'keyCode': code}));
    }

    setInterval(() => {
      fetch('/input')
        .then(r => r.text())
        .then(dir => {
          if (dir === 'LEFT')   simulateKey(37);
          else if (dir === 'RIGHT')  simulateKey(39);
          else if (dir === 'ROTATE') simulateKey(87);
          dropInterval = (dir === 'DOWN') ? 10 : originalDropInterval;
        });
    }, 150);

    playerReset();
    update();
  </script>
</body>
</html>
)rawliteral";

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  // AP mode
  WiFi.softAP(kApSsid, kApPassword);
  Serial.print("AP started: ");
  Serial.println(kApSsid);
  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

  pinMode(kSwPin, INPUT_PULLUP);

  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", kTetrisHtml);
  });

  server.on("/input", HTTP_GET, []() {
    int xVal      = analogRead(kVrxPin);
    int yVal      = analogRead(kVryPin);
    bool swPressed = digitalRead(kSwPin) == LOW;

    int xOffset = xVal - 2048;
    int yOffset = yVal - 2048;

    String dir = "";

    // ROTATE (edge-triggered)
    if (swPressed && !gRotateTriggered) {
      dir = "ROTATE";
      gRotateTriggered = true;
    } else if (!swPressed) {
      gRotateTriggered = false;
    }

    // LEFT (edge-triggered)
    if (xOffset < -kDeadzone && !gLeftTriggered) {
      dir = "LEFT";
      gLeftTriggered = true;
    } else if (xOffset >= -kDeadzone) {
      gLeftTriggered = false;
    }

    // RIGHT (edge-triggered)
    if (xOffset > kDeadzone && !gRightTriggered) {
      dir = "RIGHT";
      gRightTriggered = true;
    } else if (xOffset <= kDeadzone) {
      gRightTriggered = false;
    }

    // DOWN (continuous while held)
    if (yOffset > kDeadzone) {
      dir = "DOWN";
      gDownTriggered = true;
    } else {
      gDownTriggered = false;
    }

    server.send(200, "text/plain", dir);
  });

  server.begin();
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();
}