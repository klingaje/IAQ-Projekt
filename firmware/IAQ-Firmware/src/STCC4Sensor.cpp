#include "STCC4Sensor.h"

namespace {
constexpr uint8_t SENSOR_ADDRESS = 0x64;
}

STCC4Sensor::STCC4Sensor()
    : sensor(&Wire, SENSOR_ADDRESS) {
}

bool STCC4Sensor::begin() {
    return sensor.begin();
}

bool STCC4Sensor::startContinuousMeasurement() {
    return sensor.startMeasurement();
}

bool STCC4Sensor::readMeasurement(STCC4Measurement& measurement) {
    return sensor.measurement(
        &measurement.co2Concentration,
        &measurement.temperature,
        &measurement.humidity,
        &measurement.status
    );
}
