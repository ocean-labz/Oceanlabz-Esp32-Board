/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 06.1 - OLED Basic Display
 *
 * Description:
 *   Initialises a 128 × 64 I2C OLED (SSD1306) and prints a welcome
 *   message.  This is the starting point for any OLED-based project.
 *
 * Hardware wiring:
 *   OLED -> ESP32
 *   VCC  -> 3.3 V
 *   GND  -> GND
 *   SCL  -> GPIO 22  (I²C clock)
 *   SDA  -> GPIO 21  (I²C data)
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---------------------------------------------------------------------------
// OLED dimensions and reset pin
// ---------------------------------------------------------------------------
static constexpr uint8_t kScreenWidth  = 128;
static constexpr uint8_t kScreenHeight =  64;
static constexpr int8_t  kOledReset    = -1;   // No reset pin needed for I²C

// ---------------------------------------------------------------------------
// Create the display object
// ---------------------------------------------------------------------------
static Adafruit_SSD1306 gDisplay(kScreenWidth, kScreenHeight, &Wire, kOledReset);

// ---------------------------------------------------------------------------
// setup() — runs once on power-up or reset
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  // Try to initialise the OLED at the default I²C address 0x3C.
  if (!gDisplay.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED init failed — check wiring."));
    while (true) {
      delay(10);   // Halt if the display isn't found
    }
  }

  // Clear the display buffer and set up text style.
  gDisplay.clearDisplay();
  gDisplay.setTextSize(1);
  gDisplay.setTextColor(SSD1306_WHITE);
  gDisplay.setCursor(0, 0);

  // Write a message and flush it to the screen.
  gDisplay.println(F("Hello from ESP32!"));
  gDisplay.display();
}

// ---------------------------------------------------------------------------
// loop() — empty; the display keeps its content after display()
// ---------------------------------------------------------------------------
void loop() {
  // Add scrolling or animation here, or leave empty for a static message.
}
