/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 14.1 - Joystick Shooter Game (AP mode)                       *
 *  Hardware  : ESP32 + Joystick module (VRX, VRY, SW)                      *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// ---------------------------------------------------------------------------
//  Wi-Fi Access Point credentials
// ---------------------------------------------------------------------------
static const char* kApSsid     = "ESP32-JOYSTICK";
static const char* kApPassword = "12345678";

// ---------------------------------------------------------------------------
//  Joystick pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kVrxPin = 34;
static constexpr uint8_t kVryPin = 35;
static constexpr uint8_t kSwPin  = 32;

WebServer server(80);

// ---------------------------------------------------------------------------
//  HTML page  –  Joystick Shooter game (JavaScript canvas)
// ---------------------------------------------------------------------------
void handleRoot() {
  String html = R"rawliteral(
    <!DOCTYPE html><html><head><meta charset="UTF-8">
    <title>OceanLabz Joystick Shooter</title>
    <style>
      body { margin:0; background:#111; color:white; text-align:center; overflow:hidden; }
      canvas { background:#222; display:block; margin:20px auto; border:2px solid #555; }
      h2 { color:#00ffcc; }
    </style></head><body>
    <h2>🕹️ OceanLabz Joystick Shooter</h2>
    <h3 id="score">Score: 0</h3>
    <canvas id="game" width="400" height="400"></canvas>
    <script>
      const canvas = document.getElementById("game");
      const ctx = canvas.getContext("2d");

      let player = { x: 200, y: 350, size: 15 };
      let bullets = [];
      let enemies = [];
      let lastFire = 0;
      let score = 0;
      let explosions = [];

      function drawPlayer() {
        ctx.fillStyle = "#00ffcc";
        ctx.fillRect(player.x - player.size, player.y - player.size, player.size * 2, player.size * 2);
      }

      function drawBullets() {
        ctx.fillStyle = "#ffff00";
        bullets.forEach(b => {
          ctx.fillRect(b.x - 2, b.y - 10, 4, 10);
          b.y -= 5;
        });
        bullets = bullets.filter(b => b.y > 0);
      }

      function updateScoreDisplay() {
        document.getElementById("score").innerText = "Score: " + score;
      }

      function drawEnemies() {
        ctx.fillStyle = "#ff4444";
        enemies.forEach(e => {
          ctx.fillRect(e.x - 10, e.y - 10, 20, 20);
          e.y += 1;
        });
        enemies = enemies.filter(e => {
          if (e.y >= canvas.height) {
            score--;
            updateScoreDisplay();
            return false;
          }
          return true;
        });
      }

      function checkCollision() {
        bullets.forEach((b, bi) => {
          enemies.forEach((e, ei) => {
            if (Math.abs(b.x - e.x) < 10 && Math.abs(b.y - e.y) < 10) {
              let ex = e.x, ey = e.y;
              bullets.splice(bi, 1);
              enemies.splice(ei, 1);
              explosions.push({ x: ex, y: ey, radius: 1, alpha: 1 });
              score++;
              updateScoreDisplay();
            }
          });
        });
      }

      async function updateJoystick() {
        const res = await fetch("/joy");
        const data = await res.json();
        player.x += data.x * 0.5;
        player.y += data.y * 0.5;
        player.x = Math.max(10, Math.min(390, player.x));
        player.y = Math.max(10, Math.min(390, player.y));
        if (data.fire === 1 && Date.now() - lastFire > 100) {
          bullets.push({ x: player.x, y: player.y });
          lastFire = Date.now();
        }
      }

      function spawnEnemy() {
        if (Math.random() < 0.05) {
          enemies.push({ x: Math.random() * 380 + 10, y: 0 });
        }
      }

      function drawExplosions() {
        for (let i = 0; i < explosions.length; i++) {
          let ex = explosions[i];
          ctx.beginPath();
          ctx.arc(ex.x, ex.y, ex.radius, 0, Math.PI * 2);
          ctx.fillStyle = `rgba(255, 255, 0, ${ex.alpha})`;
          ctx.fill();
          ex.radius += 2;
          ex.alpha -= 0.05;
        }
        explosions = explosions.filter(ex => ex.alpha > 0);
      }

      function gameLoop() {
        ctx.clearRect(0, 0, canvas.width, canvas.height);
        drawPlayer();
        drawBullets();
        drawEnemies();
        checkCollision();
        spawnEnemy();
        drawExplosions();
      }

      setInterval(() => {
        updateScoreDisplay();
        gameLoop();
        updateJoystick();
      }, 50);
    </script>
    </body></html>
  )rawliteral";
  server.send(200, "text/html", html);
}

// ---------------------------------------------------------------------------
//  JSON endpoint  –  joystick state (x, y, fire)
// ---------------------------------------------------------------------------
void handleJoy() {
  int rawX  = analogRead(kVrxPin);
  int rawY  = analogRead(kVryPin);
  int dx    = map(rawX, 0, 4095, 10, -10);
  int dy    = map(rawY, 0, 4095, -10, 10);
  int sw    = digitalRead(kSwPin) == LOW ? 1 : 0;

  String json = "{\"x\":" + String(dx) + ",\"y\":" + String(dy) + ",\"fire\":" + String(sw) + "}";
  server.send(200, "application/json", json);
}

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kSwPin, INPUT_PULLUP);

  WiFi.softAP(kApSsid, kApPassword);
  Serial.print("Access Point IP: ");
  Serial.println(WiFi.softAPIP());

  server.on("/",     handleRoot);
  server.on("/joy",  handleJoy);
  server.begin();
}

// ---------------------------------------------------------------------------
//  loop()
// ---------------------------------------------------------------------------
void loop() {
  server.handleClient();
}
