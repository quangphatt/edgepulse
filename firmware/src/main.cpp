#include <Arduino.h>

String deviceId = "esp32-01";

float readTemperature() {
  return random(250, 350) / 10.0; // 25.0 - 35.0
}

float readHumidity() {
  return random(400, 800) / 10.0; // 40 - 80%
}

bool readMotion() {
  return random(0, 10) > 7; // 30% chance
}

unsigned long lastTime = 0;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("EdgePulse device started");
}

void loop() {
  if (millis() - lastTime > 2000) {
    lastTime = millis();

    float temp = readTemperature();
    float humidity = readHumidity();
    bool motion = readMotion();

    unsigned long timestamp = millis();

    // LOG HUMAN READABLE (debug stage)
    String payload = "{";

    payload += "\"deviceId\":\"esp32-01\",";

    payload += "\"temperature\":" + String(temp) + ",";

    payload += "\"humidity\":" + String(humidity) + ",";

    payload += "\"motion\":" + String(motion);

    payload += "}";

    Serial.println(payload);

    delay(10);
  }
}