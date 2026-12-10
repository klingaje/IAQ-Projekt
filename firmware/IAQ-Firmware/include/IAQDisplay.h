#pragma once

#include <Adafruit_SSD1306.h>
#include "STCC4Sensor.h"

class IAQDisplay {
public:
    IAQDisplay();

    bool begin();
    void showMeasurement(const STCC4Measurement& measurement);

private:
    Adafruit_SSD1306 display;
};
