/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 10.1 - PWM Basic Breathing LED
 *
 * Description:
 *   Fades an LED smoothly in and out using cosine-based PWM, creating a
 *   natural "breathing" effect.  Works on any PWM-capable GPIO pin.
 *
 * Hardware:
 *   - ESP32 development board
 *   - LED + 220 Ω resistor connected to GPIO 2 (or any PWM pin)
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Configuration
// ---------------------------------------------------------------------------
static constexpr uint8_t kLedPin         = 2;
static constexpr uint8_t kPwmResolution  = 8;        // 0–255
static constexpr uint16_t kCycleDelayMs  = 10;       // Speed of one step
static constexpr uint16_t kStepsPerCycle = 360;      // Full cosine cycle

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  pinMode(kLedPin, OUTPUT);
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  for (uint16_t angle = 0; angle < kStepsPerCycle; ++angle) {
    const float radians = angle * PI / 180.0f;
    const uint8_t brightness = static_cast<uint8_t>(
        127.5f * (1.0f - cosf(radians)));
    analogWrite(kLedPin, brightness);
    delay(kCycleDelayMs);
  }
}
