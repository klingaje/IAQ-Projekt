#include "IAQDisplay.h"

namespace {
constexpr int8_t DISPLAY_MOSI_PIN = 13;
constexpr int8_t DISPLAY_SCLK_PIN = 14;
constexpr int8_t DISPLAY_DC_PIN = 2;
constexpr int8_t DISPLAY_RESET_PIN = 16;
constexpr int8_t DISPLAY_CS_PIN = 12;
}

IAQDisplay::IAQDisplay()
    : display(
          128,
          64,
          DISPLAY_MOSI_PIN,
          DISPLAY_SCLK_PIN,
          DISPLAY_DC_PIN,
          DISPLAY_RESET_PIN,
          DISPLAY_CS_PIN
      ) {
}

bool IAQDisplay::begin() {
    if (!display.begin(SSD1306_SWITCHCAPVCC)) {
        return false;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println("OLED test");
    display.println("SSD1306 SPI");
    display.display();
    return true;
}

void IAQDisplay::showMeasurement(const STCC4Measurement& measurement) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("Indoor Air Quality");
    display.println();
    display.print("CO2: ");
    display.print(measurement.co2Concentration);
    display.println(" ppm");
    display.print("Temp: ");
    display.print(measurement.temperature, 1);
    display.println(" C");
    display.print("Humidity: ");
    display.print(measurement.humidity, 1);
    display.println(" %");
    display.print("Sensor: ");
    display.println(measurement.status == 0 ? "OK" : "Error");

    display.display();
}
