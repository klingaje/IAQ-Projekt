#pragma once

#include <Arduino.h>
#include <Adafruit_SGP30.h>

struct SGP30Measurement {
    uint16_t tvocPpb;
    uint16_t equivalentCo2Ppm;
};

class SGP30Sensor {
public:
    bool begin();
    bool readMeasurement(SGP30Measurement& measurement);

private:
    Adafruit_SGP30 sensor;
};
