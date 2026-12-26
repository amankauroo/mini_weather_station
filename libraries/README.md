# Bundled Arduino Libraries

This folder contains offline `.zip` archives of every third-party library required to compile [`mini_weather_station/mini_weather_station.ino`](../mini_weather_station/mini_weather_station.ino) in the Arduino IDE.

## Included Archives

### Primary Libraries (4)

| Archive | Library | Version | Purpose |
| :--- | :--- | :--- | :--- |
| `Adafruit_GFX_Library.zip` | Adafruit GFX Library | `1.13.0` | Core graphics primitives (text, cursor, layout) |
| `Adafruit_SSD1306.zip` | Adafruit SSD1306 | `2.5.17` | 128×64 I²C OLED display driver |
| `Adafruit_AHTX0.zip` | Adafruit AHTX0 | `2.0.6` | Driver for AHT20 temperature & humidity sensor |
| `Adafruit_BMP280_Library.zip` | Adafruit BMP280 Library | `3.0.0` | Driver for BMP280 barometric pressure sensor |

### Required Transitive Dependencies (2)

| Archive | Library | Version | Required By |
| :--- | :--- | :--- | :--- |
| `Adafruit_BusIO.zip` | Adafruit BusIO | `1.17.4` | All four Adafruit libraries above (I²C/SPI abstraction) |
| `Adafruit_Unified_Sensor.zip` | Adafruit Unified Sensor | `1.1.15` | `Adafruit_AHTX0` & `Adafruit_BMP280_Library` (`sensors_event_t`) |

### Built-In Library

- **`Wire.h`** — Included automatically with the ESP32 Arduino core (no ZIP needed).

## How to Install from ZIP (Arduino IDE)

1. Open **Arduino IDE**.
2. Go to **Sketch → Include Library → Add .ZIP Library...**
3. Select each `.zip` file in this folder one at a time.
4. Restart the IDE if prompted, then open `mini_weather_station/mini_weather_station.ino`.

> **Tip:** Alternatively, you can install all 4 primary libraries from **Tools → Manage Libraries...** in the Arduino IDE and let the Library Manager pull in `Adafruit BusIO` and `Adafruit Unified Sensor` automatically.
