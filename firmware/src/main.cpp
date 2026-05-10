#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  Serial.println("EdgePulse starting...");
}

void loop() {
  Serial.println("EdgePulse running...");
  delay(1000);
}