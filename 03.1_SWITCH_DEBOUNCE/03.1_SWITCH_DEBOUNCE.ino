/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 03.1 - Switch Debounce
 *
 * Description:
 *   Reads a push-button with software debounce using the ESP32's internal
 *   pull-up resistor.  When the button is pressed (LOW) or released (HIGH),
 *   a message is printed to the Serial Monitor.
 *
 * Hardware:
 *   - ESP32 development board
 *   - Push-button switch connected between GPIO 4 and GND
 *
 * How it works:
 *   The sketch samples the button pin repeatedly.  When a change is
 *   detected, it waits for the signal to remain stable for the debounce
 *   period before registering a press or release event.  This prevents
 *   false triggers caused by mechanical bounce.
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pin assignment
// ---------------------------------------------------------------------------
static constexpr uint8_t kButtonPin = 4;

// ---------------------------------------------------------------------------
// Debounce timing
// ---------------------------------------------------------------------------
// The pin state must be stable for this many milliseconds before we accept
// it as a genuine press or release.
static constexpr unsigned long kDebounceDelayMs = 50;

// ---------------------------------------------------------------------------
// Debounce state variables
// ---------------------------------------------------------------------------
static bool         gLastStableState = HIGH;   // Last confirmed button state
static bool         gLastRawReading  = HIGH;   // Last raw pin reading
static unsigned long gLastChangeTime = 0;      // When the pin last changed

// ---------------------------------------------------------------------------
// setup() — runs once on power-up or reset
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kButtonPin, INPUT_PULLUP);           // Use internal pull-up
  Serial.println("Switch debounce ready.");
}

// ---------------------------------------------------------------------------
// loop() — runs repeatedly
// ---------------------------------------------------------------------------
void loop() {
  bool reading = digitalRead(kButtonPin);

  // If the raw reading changed, reset the debounce timer.
  if (reading != gLastRawReading) {
    gLastChangeTime = millis();
    gLastRawReading = reading;
  }

  // If the pin has been stable longer than the debounce period...
  if (millis() - gLastChangeTime > kDebounceDelayMs) {
    // ...and the stable value differs from the last reported state...
    if (reading != gLastStableState) {
      gLastStableState = reading;

      if (reading == LOW) {
        Serial.println("Button pressed.");
      } else {
        Serial.println("Button released.");
      }
    }
  }

  // Small delay to prevent flooding the serial output.
  delay(5);
}
