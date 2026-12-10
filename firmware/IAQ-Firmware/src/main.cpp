#include <Arduino.h>
#include "IAQDisplay.h"
#include "SGP30Sensor.h"
#include "STCC4Sensor.h"

constexpr unsigned long STCC4_MEASUREMENT_INTERVAL_MS = 2000;
constexpr unsigned long SGP30_MEASUREMENT_INTERVAL_MS = 1000;

STCC4Sensor stcc4Sensor;
STCC4Measurement measurement = {};
SGP30Sensor sgp30Sensor;
SGP30Measurement sgp30Measurement = {};
IAQDisplay iaqDisplay;
unsigned long lastSTCC4MeasurementTime = 0;
unsigned long lastSGP30MeasurementTime = 0;
bool sgp30Ready = false;
bool displayReady = false;

void setup() {
    Serial.begin(115200);
    Serial.println("IAQ Monitoring System Started!");

    displayReady = iaqDisplay.begin();
    if (!displayReady) {
        Serial.println("OLED buffer initialization failed. Continuing without display.");
    } else {
        Serial.println("OLED test screen sent.");
    }

    if (!stcc4Sensor.begin()) {
        Serial.println("STCC4 initialization failed. Check I2C wiring and sensor address.");
        while (true) {
            delay(1000);
        }
    }

    if (!stcc4Sensor.startContinuousMeasurement()) {
        Serial.println("Failed to start STCC4 continuous measurement.");
        while (true) {
            delay(1000);
        }
    }

    if (!sgp30Sensor.begin()) {
        Serial.println("SGP30 initialization failed. Check I2C wiring and sensor address.");
    } else {
        sgp30Ready = true;
        Serial.println("SGP30 initialized; TVOC and equivalent CO2 readings will follow.");
    }

    Serial.println("STCC4 continuous measurement started.");
}

void loop() {
    const unsigned long now = millis();

    if (sgp30Ready &&
        now - lastSGP30MeasurementTime >= SGP30_MEASUREMENT_INTERVAL_MS) {
        lastSGP30MeasurementTime = now;

        if (!sgp30Sensor.readMeasurement(sgp30Measurement)) {
            Serial.println("SGP30 measurement read failed.");
        } else {
            Serial.print("TVOC: ");
            Serial.print(sgp30Measurement.tvocPpb);
            Serial.print(" ppb, SGP30 equivalent CO2: ");
            Serial.print(sgp30Measurement.equivalentCo2Ppm);
            Serial.println(" ppm");
        }
    }

    if (now - lastSTCC4MeasurementTime >= STCC4_MEASUREMENT_INTERVAL_MS) {
        lastSTCC4MeasurementTime = now;

        if (!stcc4Sensor.readMeasurement(measurement)) {
            Serial.println("STCC4 measurement read failed.");
        } else {
            Serial.print("STCC4 CO2: ");
            Serial.print(measurement.co2Concentration);
            Serial.print(" ppm, Temperature: ");
            Serial.print(measurement.temperature);
            Serial.print(" C, Humidity: ");
            Serial.print(measurement.humidity);
            Serial.print(" %, Sensor status: ");
            Serial.println(measurement.status);

            if (displayReady) {
                iaqDisplay.showMeasurement(measurement);
            }
        }
    }
}