#pragma once

#include <Arduino.h>
#include <DFRobot_STCC4.h>

struct STCC4Measurement {
    uint16_t co2Concentration;
    float temperature;
    float humidity;
    uint16_t status;
};

class STCC4Sensor {
public:
    STCC4Sensor();

    bool begin();
    bool startContinuousMeasurement();
    bool readMeasurement(STCC4Measurement& measurement);

private:
    DFRobot_STCC4_I2C sensor;
};
