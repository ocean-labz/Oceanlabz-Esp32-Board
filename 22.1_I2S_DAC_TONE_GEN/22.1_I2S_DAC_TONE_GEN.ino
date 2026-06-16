/* ========================================================================== *
 *  OceanLabz | ESP32 Learning Suite                                         *
 *  Project  : 22.1 - I2S DAC Sine Wave Tone Generator                      *
 *  Hardware  : ESP32 + I2S DAC (BCLK=48, LRCLK=45, DATA=47)               *
 *  Author    : OceanLabz                                                     *
 *  License   : MIT                                                           *
 * ========================================================================== */

#include <Arduino.h>
#include <driver/i2s.h>
#include <math.h>

// ---------------------------------------------------------------------------
//  I2S configuration constants
// ---------------------------------------------------------------------------
static constexpr uint32_t kSampleRate       = 44100;
static const i2s_port_t   kI2sNum           = I2S_NUM_0;

// I2S pin assignments
static constexpr uint8_t  kPinBclk           = 48;    /* bit clock           */
static constexpr uint8_t  kPinLrclk          = 45;    /* left/right clock    */
static constexpr uint8_t  kPinDataOut        = 47;    /* serial data out     */

// Tone settings
static constexpr uint16_t kToneFrequency     = 440;   /* A4 note             */
static constexpr int16_t  kAmplitude         = 20000; /* 16-bit signed PCM   */

// ---------------------------------------------------------------------------
//  setup()
// ---------------------------------------------------------------------------
void setup() {
  Serial.begin(115200);

  // I2S driver configuration
  i2s_config_t i2sConfig = {
    .mode                 = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate          = kSampleRate,
    .bits_per_sample      = I2S_BITS_PER_SAMPLE_16BIT,
    .channel_format       = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = (i2s_comm_format_t)(I2S_COMM_FORMAT_I2S | I2S_COMM_FORMAT_I2S_MSB),
    .intr_alloc_flags     = 0,
    .dma_buf_count        = 8,
    .dma_buf_len          = 64,
    .use_apll             = false,
    .tx_desc_auto_clear   = true,
    .fixed_mclk           = 0
  };

  i2s_pin_config_t pinConfig = {
    .bck_io_num   = kPinBclk,
    .ws_io_num    = kPinLrclk,
    .data_out_num = kPinDataOut,
    .data_in_num  = I2S_PIN_NO_CHANGE
  };

  i2s_driver_install(kI2sNum, &i2sConfig, 0, NULL);
  i2s_set_pin(kI2sNum, &pinConfig);

  Serial.println("I2S Tone Generator started!");
}

// ---------------------------------------------------------------------------
//  loop()  –  generate and play a continuous sine wave
// ---------------------------------------------------------------------------
void loop() {
  const int         samples = kSampleRate / kToneFrequency;
  int16_t           buffer[samples * 2];   /* stereo interleaved           */

  for (int i = 0; i < samples; i++) {
    float     sample = sinf((2.0f * M_PI * i) / samples);
    int16_t   value  = (int16_t)(sample * kAmplitude);
    buffer[2 * i]     = value;             /* left channel                 */
    buffer[2 * i + 1] = value;             /* right channel                */
  }

  size_t bytesWritten;
  i2s_write(kI2sNum, buffer, sizeof(buffer), &bytesWritten, portMAX_DELAY);
}
