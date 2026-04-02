// DS18B20 - 複数センサーの温度測定 (メディアンフィルタ付き)

#include <Arduino.h>
#include <DS18B20.h>

constexpr int PIN_DS18B20 = 4;
constexpr int REPEATS = 5;  // 5回測定のメディアン

DS18B20 sensor(PIN_DS18B20, REPEATS);

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.println("\n=== DS18B20 Multi Sensor ===");

    sensor.begin();
    Serial.printf("Sensors found: %d\n", sensor.count());

    if (sensor.count() == 0) {
        Serial.println("No sensor found!");
        while (1) delay(1000);
    }
}

void loop() {
    sensor.measure();

    for (int i = 0; i < sensor.count(); i++) {
        float temp = sensor.temperature(i);
        if (DS18B20::isError(temp)) {
            Serial.printf("Sensor %d: error\n", i);
        } else {
            Serial.printf("Sensor %d: %.1f C\n", i, temp);
        }
    }
    Serial.println();

    delay(5000);
}
