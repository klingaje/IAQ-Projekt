#include <Arduino.h>
#include <DFRobot_STCC4.h>

constexpr uint8_t SENSOR_ADDRESS = 0x64;
constexpr unsigned long MEASUREMENT_INTERVAL_MS = 2000;

DFRobot_STCC4_I2C sensor(&Wire, SENSOR_ADDRESS);

uint16_t co2Concentration = 0;
float temperature = 0.0;
float humidity = 0.0;
uint16_t sensorStatus = 0;
unsigned long lastMeasurementTime = 0;

void setup() {
    Serial.begin(115200);
    Serial.println("IAQ Monitoring System Started!");

    if (!sensor.begin()) {
        Serial.println("STCC4 initialization failed. Check I2C wiring and sensor address.");
        while (true) {
            delay(1000);
        }
    }

    if (!sensor.startMeasurement()) {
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

    if (!sensor.measurement(&co2Concentration, &temperature, &humidity, &sensorStatus)) {
        Serial.println("STCC4 measurement read failed.");
        return;
    }

    Serial.print("CO2: ");
    Serial.print(co2Concentration);
    Serial.print(" ppm, Temperature: ");
    Serial.print(temperature);
    Serial.print(" C, Humidity: ");
    Serial.print(humidity);
    Serial.print(" %, Sensor status: ");
    Serial.println(sensorStatus);
}