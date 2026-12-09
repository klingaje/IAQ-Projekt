#include "SGP30Sensor.h"

bool SGP30Sensor::begin() {
    return sensor.begin();
}

bool SGP30Sensor::readMeasurement(SGP30Measurement& measurement) {
    if (!sensor.IAQmeasure()) {
        return false;
    }

    measurement.tvocPpb = sensor.TVOC;
    measurement.equivalentCo2Ppm = sensor.eCO2;
    return true;
}
