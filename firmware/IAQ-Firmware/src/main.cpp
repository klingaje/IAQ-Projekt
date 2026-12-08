#include <Arduino.h>
#include "STCC4Sensor.h"

constexpr unsigned long MEASUREMENT_INTERVAL_MS = 2000;

STCC4Sensor iaqSensor;
STCC4Measurement measurement = {};
unsigned long lastMeasurementTime = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("IAQ Monitoring System Started!");

    if (!iaqSensor.begin()) {
        Serial.println("STCC4 initialization failed. Check I2C wiring and sensor address.");
        while (true) {
            delay(1000);
        }
    }

    if (!iaqSensor.startContinuousMeasurement()) {
        Serial.println("Failed to start STCC4 continuous measurement.");
        while (true) {
            delay(1000);
        }
    }

    Serial.println("STCC4 continuous measurement started.");
}

void loop() {
    if (millis() - lastMeasurementTime < MEASUREMENT_INTERVAL_MS) {
        return;
    }
    lastMeasurementTime = millis();

    if (!iaqSensor.readMeasurement(measurement)) {
        Serial.println("STCC4 measurement read failed.");
        return;
    }

    Serial.print("CO2: ");
    Serial.print(measurement.co2Concentration);
    Serial.print(" ppm, Temperature: ");
    Serial.print(measurement.temperature);
    Serial.print(" C, Humidity: ");
    Serial.print(measurement.humidity);
    Serial.print(" %, Sensor status: ");
    Serial.println(measurement.status);
}