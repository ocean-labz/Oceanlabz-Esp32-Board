/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 13.1 - Bluetooth A2DP Audio to I2S Speakers                   *
 *  Hardware  : ESP32 + I2S DAC / Amplifier module                           *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include "ESP_I2S.h"
#include "BluetoothA2DPSink.h"

// ---------------------------------------------------------------------------
//  Pin assignments
// ---------------------------------------------------------------------------
static constexpr uint8_t kI2sSck   = 26;   /* Audio data bit clock  (BCLK)    */
static constexpr uint8_t kI2sWs    = 25;   /* Audio left/right clock (LRCLK)  */
static constexpr uint8_t kI2sSdOut = 22;   /* ESP32 audio data output         */

// ---------------------------------------------------------------------------
//  Objects
// ---------------------------------------------------------------------------
I2SClass                gI2s;
BluetoothA2DPSink       gA2dpSink(gI2s);

// ---------------------------------------------------------------------------
//  setup()  –  initialise I2S & start Bluetooth A2DP sink
// ---------------------------------------------------------------------------
void setup() {
    Serial.begin(115200);
    gI2s.setPins(kI2sSck, kI2sWs, kI2sSdOut);
    if (!gI2s.begin(I2S_MODE_STD, 44100,
                    I2S_DATA_BIT_WIDTH_16BIT,
                    I2S_SLOT_MODE_STEREO,
                    I2S_STD_SLOT_BOTH)) {
        Serial.println("Failed to initialize I2S!");
        while (1) { /* halt */ }
    }
    gA2dpSink.start("MyMusic");
}

// ---------------------------------------------------------------------------
//  loop()  –  nothing to do; A2DP sink runs in the background
// ---------------------------------------------------------------------------
void loop() {}
