# Mini Weather Station

A compact, real-time environmental monitoring station built with an **ESP32-C3 SuperMini**, an **AHT20 + BMP280 3-in-1 Environmental Sensor Module**, and a **0.96" SSD1306 I²C OLED display** — all wired together on a single shared I²C bus.

It continuously measures **temperature (°C)**, **relative humidity (%)**, and **barometric pressure (hPa)**, renders them cleanly on the OLED screen every 2 seconds, and streams formatted readings over USB Serial for logging or debugging.

---

## About the Sensor Fusion Module

This project uses the **AHT20 + BMP280 3-in-1 Environmental Sensor Module** (commonly known as the *AHT20/BMP280 combo breakout* — the compact purple I²C PCB shown below). It combines two dedicated ICs on a single board as an affordable alternative to the Bosch BME280:

- **ASAIR AHT20 (`0x38`)** — Calibrated digital **temperature** and **relative humidity** sensor.
- **Bosch BMP280 (`0x77`)** — High-precision **barometric pressure** (and secondary temperature) sensor.

Because both chips sit on the same I²C bus with distinct addresses, the entire weather station—including the OLED display—runs using only **4 wires** (`3.3V`, `GND`, `SDA`, `SCL`) from the ESP32-C3 SuperMini.

---

## Build Preview

| Full Breadboard Build | OLED Live Readout |
| :---: | :---: |
| <img src="assets/breadboard_build.jpg" alt="Breadboard build with ESP32-C3 SuperMini, AHT20+BMP280 sensor module, and SSD1306 OLED" width="460"> | <img src="assets/oled_display.jpg" alt="Close-up of SSD1306 OLED displaying live weather station readings" width="460"> |

---

## Hardware & Bill of Materials

| Qty | Component | Notes |
| :---: | :--- | :--- |
| 1 | **ESP32-C3 SuperMini** | Compact RISC-V microcontroller with built-in USB-C |
| 1 | **AHT20 + BMP280 3-in-1 Sensor Module** | Purple 4-pin I²C breakout (`SCL`, `GND`, `SDA`, `VDD`) |
| 1 | **0.96" SSD1306 OLED Display (128×64)** | Blue 4-pin I²C module (`GND`, `VCC`, `SCL`, `SDA`) |
| 1 | Breadboard & jumper wires | For prototyping |
| 1 | USB-C data cable | For power, flashing, and Serial Monitor |

---

## Circuit Diagram

![Mini Weather Station Circuit Diagram](assets/circuit_diagram.png)

> A scalable vector version is also included at [`assets/circuit_diagram.svg`](assets/circuit_diagram.svg).

### Pin-to-Pin Wiring (Shared I²C Bus)

| Signal | Wire Color | ESP32-C3 SuperMini | AHT20 + BMP280 Module | SSD1306 OLED Display |
| :--- | :--- | :--- | :--- | :--- |
| **Power (+3.3V)** | Red | `3V3` | `VDD` | `VCC` |
| **Ground** | Black | `GND` | `GND` | `GND` |
| **I²C Data (SDA)** | Green | `GPIO 8` | `SDA` | `SDA` |
| **I²C Clock (SCL)** | Amber | `GPIO 9` | `SCL` | `SCL` |

### I²C Device Addresses

| Device | I²C Address | Function |
| :--- | :---: | :--- |
| **SSD1306 OLED (128×64)** | `0x3C` | Displays live environmental readings |
| **AHT20** | `0x38` | Reads temperature (°C) and relative humidity (%) |
| **BMP280** | `0x77` | Reads barometric pressure (hPa); use `0x76` if SDO is pulled low |

---

## Required Libraries

All third-party libraries (including required Adafruit transitive dependencies) are bundled as ready-to-import `.zip` archives inside the [`libraries/`](libraries/) folder.

### Primary Libraries (4)

| Library | Version | Header | Purpose |
| :--- | :---: | :--- | :--- |
| **Adafruit GFX Library** | `1.13.0` | `<Adafruit_GFX.h>` | Core graphics & text rendering engine |
| **Adafruit SSD1306** | `2.5.17` | `<Adafruit_SSD1306.h>` | Hardware driver for 128×64 I²C OLED |
| **Adafruit AHTX0** | `2.0.6` | `<Adafruit_AHTX0.h>` | Driver for AHT20 temperature & humidity sensor |
| **Adafruit BMP280 Library** | `3.0.0` | `<Adafruit_BMP280.h>` | Driver for BMP280 barometric pressure sensor |

### Transitive Dependencies & Built-In

| Library | Version | Notes |
| :--- | :---: | :--- |
| **Adafruit BusIO** | `1.17.4` | Required by all 4 Adafruit libraries for I²C communication |
| **Adafruit Unified Sensor** | `1.1.15` | Required by `Adafruit_AHTX0` and `Adafruit_BMP280_Library` |
| **Wire** | Built-in | Standard Arduino/ESP32 I²C library (`<Wire.h>`) |

### Installation Options

**Option A — Offline install using the bundled `.zip` files**
1. Open the **Arduino IDE**.
2. Navigate to **Sketch → Include Library → Add .ZIP Library...**
3. Import each `.zip` file from [`libraries/`](libraries/) (see [`libraries/README.md`](libraries/README.md) for the exact list).

**Option B — Online install via Arduino Library Manager**
1. Open **Tools → Manage Libraries...**
2. Search for and install:
   - `Adafruit GFX Library`
   - `Adafruit SSD1306`
   - `Adafruit AHTX0`
   - `Adafruit BMP280 Library`
3. Click **Install all** when prompted to include `Adafruit BusIO` and `Adafruit Unified Sensor`.

---

## Code Explanation

The firmware lives in [`mini_weather_station/mini_weather_station.ino`](mini_weather_station/mini_weather_station.ino).

1. **Libraries & Configuration**
   - Includes `Wire.h`, `Adafruit_GFX.h`, `Adafruit_SSD1306.h`, `Adafruit_AHTX0.h`, and `Adafruit_BMP280.h`.
   - Defines OLED dimensions (`128 × 64`, `OLED_RESET -1`), ESP32-C3 I²C pins (`SDA_PIN 8`, `SCL_PIN 9`), and explicit I²C addresses (`OLED_ADDR 0x3C`, `BMP280_ADDR 0x77`).
   - Instantiates the `display`, `aht`, and `bmp` global objects.

2. **Initialization (`setup()`)**
   - Starts USB serial communication at **115200 baud**.
   - Calls `Wire.begin(SDA_PIN, SCL_PIN)` so the ESP32-C3 initializes hardware I²C specifically on **GPIO 8 (SDA)** and **GPIO 9 (SCL)**.
   - Initializes the SSD1306 OLED (`SSD1306_SWITCHCAPVCC`, `0x3C`) and prints `"Starting..."`.
   - Initializes both `aht.begin()` (`0x38`) and `bmp.begin(0x77)`. If either device is missing or miswired, it prints an error over Serial, displays `"AHT20 ERROR"` or `"BMP280 ERROR"` on the OLED, and halts cleanly so wiring issues are immediately visible.

3. **Measurement & Display Loop (`loop()`)**
   - Reads calibrated temperature and humidity via `aht.getEvent(&humidity, &temperature)` into `sensors_event_t` structs.
   - Reads barometric pressure from the BMP280 with `bmp.readPressure() / 100.0F` to convert Pascals (`Pa`) into hectopascals (`hPa`, equivalent to millibars).
   - Streams all three readings to the Serial Monitor for logging or verification.
   - Clears the OLED buffer, renders `"Weather Station"` along with temperature (to 1 decimal place + degree symbol `(char)247`), humidity (`%`), and pressure (`hPa`), pushes the buffer via `display.display()`, and waits **2 seconds** (`delay(2000)`) before the next sample.

---

## Getting Started (Arduino IDE)

1. Install the **esp32** board package by Espressif Systems via **Boards Manager**.
2. Open `mini_weather_station/mini_weather_station.ino`.
3. Configure the board settings under **Tools**:
   - **Board:** `ESP32C3 Dev Module` (or `Nologo ESP32C3 Super Mini`)
   - **USB CDC On Boot:** `Enabled` *(important for Serial Monitor output over USB-C)*
   - **Port:** Select the ESP32-C3 USB serial port
4. Install the required libraries (Option A or B above).
5. Click **Upload**.
6. Open **Serial Monitor** at `115200` baud to verify readings alongside the OLED screen.

---

## Troubleshooting

- **`BMP280 not found` / `BMP280 ERROR`**: Some AHT20+BMP280 combo modules pull the BMP280 `SDO` pin low, changing its address from `0x77` to `0x76`. Update `#define BMP280_ADDR 0x77` to `0x76` and re-upload.
- **No output in Serial Monitor**: On the ESP32-C3 SuperMini, make sure **Tools → USB CDC On Boot** is set to **Enabled** before flashing.
- **Blank OLED / `OLED not found`**: Double-check that `SDA` goes to `GPIO 8` and `SCL` goes to `GPIO 9`, and confirm the display uses `0x3C` (a few 128×64 modules ship at `0x3D`).
- **Slightly elevated temperature reading**: Keep the sensor away from direct USB/ESP32 heat or breadboard power rails; the AHT20 reads ambient air right above its package, so slight self-heating from nearby boards can bump readings up a couple of degrees in tight enclosures.

---

## Repository Structure

```text
.
├── .gitignore
├── LICENSE
├── README.md
├── assets/
│   ├── breadboard_build.jpg
│   ├── circuit_diagram.png
│   ├── circuit_diagram.svg
│   └── oled_display.jpg
├── libraries/
│   ├── README.md
│   ├── Adafruit_AHTX0.zip
│   ├── Adafruit_BMP280_Library.zip
│   ├── Adafruit_BusIO.zip
│   ├── Adafruit_GFX_Library.zip
│   ├── Adafruit_SSD1306.zip
│   └── Adafruit_Unified_Sensor.zip
└── mini_weather_station/
    └── mini_weather_station.ino
```

---

## License

This project is open-source under the [MIT License](LICENSE).
