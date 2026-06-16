# 🌊 OceanLabz ESP32 Learning Suite

A comprehensive collection of **20 hands-on ESP32 projects** designed to teach IoT, embedded systems, and electronics from beginner to intermediate level. Each project introduces a new concept — from basic GPIO blinking to web-controlled games, audio streaming, and I²S waveform generation.

---

## 📦 Repository Structure

```
Oceanlabz-Esp32-Board/
├── 01.1_BLINK/                  # LED Blink
├── 03.1_SWITCH_DEBOUNCE/        # Push-Button Debounce
├── 04.1_BASIC_WS2812/           # WS2812 RGB LED Colour Cycle
├── 04.2_WS2812_WIFI_CONTROL/    # Web-Controlled NeoPixel Strip
├── 05.1_AUDIO_SENSOR_WEB/       # Audio Waveform Web Visualizer
├── 06.1_OLED_BASIC/             # OLED SSD1306 Hello World
├── 06.2_OLED_WEB/               # Web-to-OLED Message Display
├── 07.1_SOIL_SENSOR/            # Soil Moisture Web Monitor
├── 08.1_SONAR_SMOOTH/           # HC-SR04 Sonar with Exponential Smoothing
├── 08.2_SONAR_MEDIAN_FILTERING/ # HC-SR04 Sonar with Median Filter
├── 08.3_SONAR_PERSON_COUNTER/   # Sonar Person Counter Web UI
├── 08.4_SONAR_GAME_INCOMPLETER/ # Steady-Hand Sonar Game
├── 09.1_IR_STABLE/              # IR Obstacle Stable-State Detection
├── 10.1_PWM_BASIC/              # PWM Breathing LED
├── 10.2_PWM_SLIDER/             # Web Slider Brightness Control
├── 11.1_ROT_ENCODER_BASIC/      # Rotary Encoder Counter
├── 11.2_ROT_ENCODER_BRIGHTNESS/ # Rotary Encoder Web Brightness
├── 12.1_WIFI_RECONNECT/         # WiFi Auto-Reconnect
├── 13.1_BLUETOOTH_TO_I2S/       # Bluetooth A2DP to I²S Audio
├── 14.1_JOYSTICK_SHOOTER_GAME/  # Joystick Shooter Web Game
├── 15.1_ESP32_WIFI_CONFIGURATOR/# WiFi Config Portal (SPIFFS)
├── 16.1_GAME_TETRIS_KEYBOARD/   # Web Tetris Game (Keyboard)
├── 16.2_GAME_TETRIS_JOYSTICK/   # Web Tetris Game (Joystick)
├── 17.1_BUZZER_WEB/             # Web Buzzer Tone Control
├── 17.2_BUZZER_SA_RE_GA/        # Sa-Re-Ga-Ma Melody Player
├── 18.1_DHT11_WEB/              # DHT11 Temperature & Humidity Web
├── 19.1_WATER_LEVEL_WEB/        # Water Level Web Monitor
├── 20.1_99GAME/                 # 99 Reflex Counting Game
├── 21.1_ESP32_AP_STA_MODE/      # AP + STA Dual-Mode
├── 21.2_ESP32_AP_STA_WEATHER/   # OpenWeather API Dual-Mode
├── 22.1_I2S_DAC_TONE_GEN/       # I²S DAC Sine Wave Generator
├── .gitignore
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites

- **ESP32 development board** (any variant with sufficient GPIOs)
- **Arduino IDE** (v2.x recommended) or **PlatformIO** (VS Code)
- **ESP32 Arduino Core** (v2.0.17+)

### Installation

1. **Clone the repository:**
   ```bash
   git clone https://github.com/OceanLabz/ESP32-Learning-Suite.git
   ```

2. **Open a sketch** — navigate into any project folder (e.g., `01.1_BLINK`) and open the `.ino` file in Arduino IDE.

3. **Configure Wi-Fi credentials** — for sketches that require networking, replace the placeholder credentials at the top of each file:
   ```cpp
   static const char* kWiFiSsid     = "YOUR_SSID";
   static const char* kWiFiPassword = "YOUR_PASSWORD";
   ```

4. **Select board** — Tools → Board → `ESP32 Dev Module` (or your specific variant).

5. **Select port** — Tools → Port → (your ESP32's COM port).

6. **Upload** — press the Upload button (→).

---

## 📚 Project Index

### Category 1: Basics

| # | Project | Concepts |
|---|---------|----------|
| 01.1 | LED Blink | `pinMode()`, `digitalWrite()`, `delay()` |
| 03.1 | Push-Button Debounce | `INPUT_PULLUP`, debounce timing, edge detection |

### Category 2: Sensors

| # | Project | Sensor |
|---|---------|--------|
| 07.1 | Soil Moisture Web | Capacitive soil moisture sensor (analog) |
| 08.1 | HC-SR04 Exponential Smoothing | HC-SR04 ultrasonic + exponential moving average |
| 08.2 | HC-SR04 Median Filter | HC-SR04 + median filter |
| 08.3 | Sonar Person Counter | HC-SR04 + web-based people counting |
| 09.1 | IR Stable-State Detection | IR sensor with stable-state detection |
| 18.1 | DHT11 Temperature & Humidity Web | DHT11 temperature + humidity web dashboard |
| 19.1 | Water Level Web Monitor | Analog water level sensor with tank visualisation |

### Category 3: Outputs & Actuators

| # | Project | Output |
|---|---------|--------|
| 04.1 | WS2812 RGB Colour Cycle | Addressable RGB LED strip |
| 10.1 | PWM Breathing LED | LED brightness breathing effect |
| 17.1 | Buzzer Web Control | Piezo buzzer frequency control |
| 17.2 | Sa-Re-Ga-Ma Melody Player | Musical note sequence player |

### Category 4: Displays

| # | Project | Display |
|---|---------|---------|
| 06.1 | OLED SSD1306 Hello World | SSD1306 I²C OLED "Hello World" |
| 06.2 | Web-to-OLED Message Display | Send messages to OLED via browser |

### Category 5: Networking

| # | Project | Mode |
|---|---------|------|
| 04.2 | WS2812 Web Control | STA + WebServer |
| 05.1 | Audio Waveform Web Visualizer | STA + WebServer |
| 06.2 | Web-to-OLED Message Display | STA + WebServer |
| 10.2 | Web Slider Brightness Control | STA + WebServer |
| 11.2 | Rotary Encoder Web Brightness | STA + WebServer |
| 12.1 | WiFi Auto-Reconnect | STA with auto-reconnect |
| 15.1 | WiFi Config Portal | AP captive portal + SPIFFS |
| 21.1 | AP + STA Dual-Mode | Dual-mode networking |
| 21.2 | OpenWeather API Dual-Mode | Dual-mode + OpenWeatherMap API |

### Category 6: Bluetooth

| # | Project | Feature |
|---|---------|---------|
| 13.1 | Bluetooth A2DP to I²S | Bluetooth audio streaming via I²S DAC |

### Category 7: Games & Interactive

| # | Project | Control |
|---|---------|---------|
| 08.4 | Steady-Hand Sonar Game | Steady-hand game (HC-SR04) |
| 14.1 | Joystick Shooter | Canvas shooter with joystick |
| 16.1 | Web Tetris (Keyboard) | Full Tetris via keyboard |
| 16.2 | Web Tetris (Joystick) | Tetris with physical joystick |
| 20.1 | 99 Reflex Counting Game | Reflex-based counting game |

### Category 8: Advanced

| # | Project | Technology |
|---|---------|------------|
| 22.1 | I²S DAC Sine Wave Generator | `driver/i2s.h`, sine wave, 16-bit PCM |

---

## 🔧 Coding Standards

All sketches follow these conventions:

| Rule | Convention |
|------|-----------|
| **Constants** | `static constexpr uint8_t kPinName = 4;` |
| **String constants** | `static const char* kName = "value";` |
| **Global variables** | `g`-prefixed — `gCounter`, `gState` |
| **Functions** | `camelCase()` — `measureDistance()`, `handleRoot()` |
| **OceanLabz header** | Every file starts with a branded comment block |
| **Wi-Fi credentials** | Always placeholders — `"YOUR_SSID"` / `"YOUR_PASSWORD"` |
| **Web UIs** | OceanLabz branded, dark-themed, responsive |
| **Trailing newline** | All files end with `\n` |

---

## ⚠️ Important Notes

- **VS Code IntelliSense errors** are expected and harmless. The C/C++ extension cannot find ESP32 SDK headers (`Arduino.h`, `WiFi.h`, etc.) without the proper include path configured. Use Arduino IDE or PlatformIO for actual compilation.
- **Real credentials** have been replaced with placeholders throughout. Update them before uploading any networking sketch.
- **`08.4_SONAR_GAME_INCOMPLETER.ino`** has a `.ino` in its folder name; the contained file is `08.4_SONAR_GAME_INCOMPLETER.ino.ino`. This is a work-in-progress sketch.
- **`21.2_ESP32_AP_STA_WEATHER_DATA`** requires an [OpenWeatherMap API key](https://openweathermap.org/api). Replace `"YOUR_OPENWEATHER_API_KEY"` with your own.

---

## 📄 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details (if included).

---

## 🤝 Contributing

Contributions, bug reports, and improvements are welcome! Please open an issue or submit a pull request.

---

<p align="center">Made with ❤️ by <a href="https://github.com/Ocean-Labz">OceanLabz</a></p>