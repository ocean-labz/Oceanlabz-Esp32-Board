/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 11.1 - Rotary Encoder Basic
 *
 * Description:
 *   Reads a mechanical rotary encoder and prints direction (CW / CCW)
 *   plus a running counter to the Serial Monitor.
 *
 * Hardware:
 *   - ESP32 development board
 *   - Rotary encoder module
 *     CLK -> GPIO 26
 *     DT  -> GPIO 27
 *     +   -> 3.3 V
 *     GND -> GND
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kEncoderClkPin = 26;   // Pin A
static constexpr uint8_t kEncoderDtPin  = 27;   // Pin B

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------
static int  gLastClkState = HIGH;
static int  gCounter      = 0;

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kEncoderClkPin, INPUT);
  pinMode(kEncoderDtPin,  INPUT);
  gLastClkState = digitalRead(kEncoderClkPin);
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  const int currentClk = digitalRead(kEncoderClkPin);

  if (currentClk != gLastClkState) {
    // DT differs from CLK → rotating clockwise
    if (digitalRead(kEncoderDtPin) != currentClk) {
      ++gCounter;
      Serial.print("CW  → counter: ");
      Serial.println(gCounter);
    } else {
      --gCounter;
      Serial.print("CCW ← counter: ");
      Serial.println(gCounter);
    }
    delay(2);   // Simple debounce
  }

  gLastClkState = currentClk;
}
