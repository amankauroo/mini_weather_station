/*
 * Mini Weather Station
 * Hardware: ESP32-C3 SuperMini + AHT20/BMP280 3-in-1 Sensor Module + 0.96" SSD1306 OLED (128x64)
 * Interface: Shared I2C bus (SDA = GPIO 8, SCL = GPIO 9)
 *
 * I2C Addresses:
 *   - SSD1306 OLED : 0x3C
 *   - AHT20        : 0x38 (default)
 *   - BMP280       : 0x77 (use 0x76 if your module's SDO pin is pulled low)
 */

#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>


// OLED & I2C configuration (ESP32-C3 SuperMini)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SDA_PIN 8
#define SCL_PIN 9

#define OLED_ADDR 0x3C
#define BMP280_ADDR 0x77

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);


// Sensor objects
Adafruit_AHTX0 aht;
Adafruit_BMP280 bmp;


void setup() {

  Serial.begin(115200);

  // Initialize I2C bus on ESP32-C3 SuperMini GPIO 8 (SDA) and GPIO 9 (SCL)
  Wire.begin(SDA_PIN, SCL_PIN);


  // Start OLED display
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {

    Serial.println("OLED not found");
    while (1);
  }


  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("Starting...");
  display.display();


  // Start AHT20 (Temperature & Humidity)
  if (!aht.begin()) {

    Serial.println("AHT20 not found");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("AHT20 ERROR");
    display.display();

    while (1);
  }


  // Start BMP280 (Barometric Pressure) at address 0x77
  if (!bmp.begin(BMP280_ADDR)) {

    Serial.println("BMP280 not found");

    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("BMP280 ERROR");
    display.display();

    while (1);
  }


  Serial.println("Sensors OK");

  delay(1000);
}


void loop() {

  // Read temperature and humidity from AHT20
  sensors_event_t humidity;
  sensors_event_t temperature;

  aht.getEvent(
    &humidity,
    &temperature
  );


  // Read barometric pressure from BMP280 (convert Pa to hPa)
  float pressure = bmp.readPressure() / 100.0F;


  // Print readings to Serial Monitor
  Serial.println("----------------");

  Serial.print("Temperature: ");
  Serial.print(temperature.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(humidity.relative_humidity);
  Serial.println(" %");

  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");


  // Render readings on the 128x64 OLED display
  display.clearDisplay();

  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println("Weather Station");

  display.setCursor(0, 16);
  display.print("Temperature: ");
  display.print(temperature.temperature, 1);
  display.print((char)247);
  display.println("C");

  display.setCursor(0, 32);
  display.print("Humidity: ");
  display.print(humidity.relative_humidity, 1);
  display.println(" %");

  display.setCursor(0, 48);
  display.print("Pressure: ");
  display.print(pressure, 1);
  display.println(" hPa");

  display.display();


  delay(2000);
}
