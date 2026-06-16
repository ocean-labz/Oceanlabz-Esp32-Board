/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 01.1 - LED Blink
 *
 * Description:
 *   The simplest ESP32 GPIO demo.  Turns the built-in LED on and off every
 *   second to verify that the board, the toolchain, and the upload process
 *   all work correctly.
 *
 * Hardware:
 *   - ESP32 development board  (the built-in LED is usually on GPIO 2)
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pin assignment
// ---------------------------------------------------------------------------
// Most ESP32 dev boards have the built-in LED on GPIO 2.
// Change this if your board uses a different pin.
static constexpr uint8_t kBuiltInLedPin = 2;

// ---------------------------------------------------------------------------
// Blink timing (milliseconds)
// ---------------------------------------------------------------------------
static constexpr uint32_t kBlinkIntervalMs = 1000;

// ---------------------------------------------------------------------------
// setup() — runs once when the board powers on or is reset
// ---------------------------------------------------------------------------
void setup() {
  // Configure the LED pin as a digital output.
  pinMode(kBuiltInLedPin, OUTPUT);
}

// ---------------------------------------------------------------------------
// loop() — runs forever after setup()
// ---------------------------------------------------------------------------
void loop() {
  digitalWrite(kBuiltInLedPin, HIGH);   // Turn the LED on
  delay(kBlinkIntervalMs);              // Keep it on for 1 second

  digitalWrite(kBuiltInLedPin, LOW);    // Turn the LED off
  delay(kBlinkIntervalMs);              // Keep it off for 1 second
}
