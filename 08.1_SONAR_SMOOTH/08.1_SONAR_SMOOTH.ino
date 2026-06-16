/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 08.1 - Ultrasonic Distance with Exponential Smoothing
 *
 * Description:
 *   Reads an HC-SR04 ultrasonic sensor and applies an exponential moving
 *   average filter to produce steady, jitter-free distance readings.
 *   Only significant changes are printed to the Serial Monitor.
 *
 * Hardware:
 *   - ESP32 development board
 *   - HC-SR04 (or compatible) ultrasonic module
 *     TRIG -> GPIO 5
 *     ECHO -> GPIO 18
 *
 * How the filter works:
 *   smoothed = (new_reading × factor) + (old_smoothed × (1 − factor))
 *
 *   A factor of 0.2 means 20 % of each new reading is mixed with 80 %
 *   of the previous value, so the output responds slowly and smoothly.
 *
 * Author  : OceanLabz (www.oceanlabz.in)
 * Created : April 2025
 * License : Open-source — use, modify, and share freely.
 */

#include <Arduino.h>

// ---------------------------------------------------------------------------
// Pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kTrigPin = 5;
static constexpr uint8_t kEchoPin = 18;

// ---------------------------------------------------------------------------
// Filter parameters
// ---------------------------------------------------------------------------
static constexpr float kSmoothFactor    = 0.20f;   // 0.0 = infinite smoothing; 1.0 = none
static constexpr float kPrintThreshold  = 1.0f;    // Minimum change (cm) before printing

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------
static float gSmoothedDistance = -1.0f;   // Initialised on first valid reading

// ---------------------------------------------------------------------------
// Send a trigger pulse and measure the echo duration.
// Returns distance in centimetres, or -1 if the sensor did not respond.
// ---------------------------------------------------------------------------
static float measureCm() {
  digitalWrite(kTrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(kTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(kTrigPin, LOW);

  const uint32_t duration = pulseIn(kEchoPin, HIGH, 30000);  // 30 ms timeout
  if (duration == 0) return -1.0f;

  // Speed of sound ≈ 343 m/s → 0.0343 cm/µs
  return duration * 0.0343f / 2.0f;
}

// ---------------------------------------------------------------------------
// Exponential moving average
// ---------------------------------------------------------------------------
static float smooth(float oldValue, float newValue, float factor) {
  return (newValue * factor) + (oldValue * (1.0f - factor));
}

// ---------------------------------------------------------------------------
// setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  pinMode(kTrigPin, OUTPUT);
  pinMode(kEchoPin, INPUT);
}

// ---------------------------------------------------------------------------
// loop()
// ---------------------------------------------------------------------------
void loop() {
  const float raw = measureCm();

  if (raw > 0.0f) {
    // Initialise on the first valid reading, otherwise smooth.
    if (gSmoothedDistance < 0.0f) {
      gSmoothedDistance = raw;
    } else {
      gSmoothedDistance = smooth(gSmoothedDistance, raw, kSmoothFactor);
    }

    // Print only when the filtered value has moved significantly.
    static float lastPrinted = -1.0f;
    if (fabsf(gSmoothedDistance - lastPrinted) >= kPrintThreshold) {
      lastPrinted = gSmoothedDistance;
      Serial.print("Distance: ");
      Serial.print(gSmoothedDistance, 1);
      Serial.println(" cm");
    }
  }

  delay(50);
}
