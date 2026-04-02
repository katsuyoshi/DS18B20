// DS18B20 - 単一センサーの温度測定

#include <Arduino.h>
#include <DS18B20.h>

constexpr int PIN_DS18B20 = 4;

DS18B20 sensor(PIN_DS18B20);

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n=== DS18B20 Single Sensor ===");

    sensor.begin();
    Serial.printf("Sensors found: %d\n", sensor.count());

    if (sensor.count() == 0) {
        Serial.println("No sensor found!");
        while (1) delay(1000);
    }
}

void loop() {
    sensor.measure();
    float temp = sensor.temperature();

    if (DS18B20::isError(temp)) {
        Serial.println("Read error");
    } else {
        Serial.printf("Temp: %.1f C\n", temp);
    }

    delay(2000);
}
