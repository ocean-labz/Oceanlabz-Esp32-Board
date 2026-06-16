/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 04.1 - WS2812 RGB Colour Cycle
 *
 * Description:
 *   Drives a single WS2812 (NeoPixel) RGB LED and smoothly cycles through
 *   a full rainbow using a colour-wheel helper function.
 *
 * Hardware:
 *   - ESP32 development board
 *   - WS2812 RGB LED connected to GPIO 26 (or change kLedPin below)
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>

// ---------------------------------------------------------------------------
// Configuration
// ---------------------------------------------------------------------------
static constexpr uint8_t kLedPin    = 26;       // Data pin for the NeoPixel
static constexpr uint8_t kNumLeds   = 1;         // Number of LEDs in the chain
static constexpr uint8_t kBrightness = 50;       // 0 (off) … 255 (full)
static constexpr uint16_t kCycleDelayMs = 20;    // Speed of colour change

// ---------------------------------------------------------------------------
// NeoPixel object  (NEO_GRB + NEO_KHZ800 is the most common format)
// ---------------------------------------------------------------------------
static Adafruit_NeoPixel gStrip(kNumLeds, kLedPin, NEO_GRB + NEO_KHZ800);

// ---------------------------------------------------------------------------
// Colour-wheel helper
// Returns a 32-bit colour from a position 0…255.
// ---------------------------------------------------------------------------
static uint32_t colourWheel(byte position) {
  position = 255 - position;
  if (position < 85) {
    return gStrip.Color(255 - position * 3, 0, position * 3);
  }
  if (position < 170) {
    position -= 85;
    return gStrip.Color(0, position * 3, 255 - position * 3);
  }
  position -= 170;
  return gStrip.Color(position * 3, 255 - position * 3, 0);
}

// ---------------------------------------------------------------------------
// setup() — runs once on power-up or reset
// ---------------------------------------------------------------------------
void setup() {
  gStrip.begin();
  gStrip.setBrightness(kBrightness);
  gStrip.show();   // All LEDs off initially
}

// ---------------------------------------------------------------------------
// loop() — runs forever
// ---------------------------------------------------------------------------
void loop() {
  for (int pos = 0; pos < 256; ++pos) {
    gStrip.setPixelColor(0, colourWheel(pos));
    gStrip.show();
    delay(kCycleDelayMs);
  }
}
