/**
 * OceanLabz ESP32 Board Examples
 * ===============================
 * Project 08.2 - Ultrasonic Distance with Median Filter
 *
 * Description:
 *   Reads an HC-SR04 ultrasonic sensor and applies a running median filter
 *   to reject spurious readings.  Each filter window collects N samples,
 *   sorts them, and outputs the middle value.
 *
 *   This is especially useful when the sensor is in a noisy environment
 *   where a single reading may glitch.
 *
 * Hardware:
 *   - ESP32 development board
 *   - HC-SR04 ultrasonic module
 *     TRIG -> GPIO 5
 *     ECHO -> GPIO 18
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
// Median filter configuration
// ---------------------------------------------------------------------------
static constexpr uint8_t kFilterSize = 5;          // Number of samples per window

// ---------------------------------------------------------------------------
// State
// ---------------------------------------------------------------------------
static long    gSamples[kFilterSize];
static uint8_t gSampleIndex = 0;

// ---------------------------------------------------------------------------
// Send a trigger pulse and measure echo duration.
// Returns the distance in centimetres, or -1 on timeout.
// ---------------------------------------------------------------------------
static float measureCm() {
  digitalWrite(kTrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(kTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(kTrigPin, LOW);

  const uint32_t duration = pulseIn(kEchoPin, HIGH, 30000);  // 30 ms timeout
  if (duration == 0) return -1.0f;

  return duration * 0.0343f / 2.0f;
}

// ---------------------------------------------------------------------------
// Return the median of a small array by sorting a copy.
// Uses bubble sort — fine for tiny arrays (kFilterSize ≤ 10).
// ---------------------------------------------------------------------------
static float medianOf(long* arr, uint8_t size) {
  long temp[size];
  memcpy(temp, arr, sizeof(long) * size);

  for (uint8_t i = 0; i < size - 1; ++i) {
    for (uint8_t j = 0; j < size - i - 1; ++j) {
      if (temp[j] > temp[j + 1]) {
        const long t  = temp[j];
        temp[j]       = temp[j + 1];
        temp[j + 1]   = t;
      }
    }
  }

  return static_cast<float>(temp[size / 2]);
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
  const float distance = measureCm();

  // Store the reading (truncated to long — fine for centimetre precision).
  gSamples[gSampleIndex] = static_cast<long>(distance);
  gSampleIndex = (gSampleIndex + 1) % kFilterSize;

  // Once the buffer is full, report the median.
  if (gSampleIndex == 0) {
    const float stable = medianOf(gSamples, kFilterSize);
    Serial.print("Distance: ");
    Serial.print(stable, 1);
    Serial.println(" cm");
  }

  delay(50);
}
