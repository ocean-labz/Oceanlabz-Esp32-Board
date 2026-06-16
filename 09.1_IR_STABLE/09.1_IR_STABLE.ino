/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 09.1 - IR Sensor Stable Detection
 *
 * Description:
 *   Reads a digital IR sensor (or any digital input) and only reports a
 *   state change when the signal stays constant for a configurable
 *   "stable time" (500 ms by default).  This filters out brief glitches
 *   and ensures robust object-detection output.
 *
 * Hardware:
 *   - ESP32 development board
 *   - IR obstacle-avoidance sensor module connected to GPIO 15
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pin assignment
// ---------------------------------------------------------------------------
static constexpr uint8_t kSensorPin = 15;

// ---------------------------------------------------------------------------
// Stability timeout
// ---------------------------------------------------------------------------
static constexpr unsigned long kStableTimeMs = 500;

// ---------------------------------------------------------------------------
// State variables
// ---------------------------------------------------------------------------
static unsigned long gLastChangeMs = 0;
static bool          gLastRaw      = LOW;
static bool          gStableState  = LOW;

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kSensorPin, INPUT);
  Serial.println("IR stable detection ready.");
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  const bool current = digitalRead(kSensorPin);
  const unsigned long now = millis();

  if (current != gLastRaw) {
    gLastChangeMs = now;
    gLastRaw = current;
  }

  if (now - gLastChangeMs >= kStableTimeMs) {
    if (gStableState != current) {
      gStableState = current;
      Serial.print("Stable state: ");
      Serial.println(gStableState ? "HIGH" : "LOW");
    }
  }

  delay(10);
}
