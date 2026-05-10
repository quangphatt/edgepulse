#include <WiFi.h>
#include <PubSubClient.h>
#include <Arduino.h>

const char *ssid = "Wokwi-GUEST";
const char *mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);

const char *deviceId = "esp32-01";

// ---------------- SENSOR SIM ----------------
float readTemperature()
{
  return random(250, 360) / 10.0;
}

float readHumidity()
{
  return random(400, 850) / 10.0;
}

bool readMotion()
{
  return random(0, 10) > 6;
}

// ---------------- MQTT RECONNECT ----------------
void reconnect()
{
  while (!client.connected())
  {
    Serial.print("Connecting MQTT...");
    if (client.connect(deviceId))
    {
      Serial.println(" connected");
    }
    else
    {
      Serial.print(" failed rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

// ---------------- SETUP ----------------
void setup()
{
  Serial.begin(115200);

  WiFi.begin(ssid);
  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
  }

  client.setServer(mqtt_server, 1883);

  Serial.println("EdgePulse Device Ready (Day 2)");
}

// ---------------- LOOP ----------------
void loop()
{
  if (!client.connected())
  {
    reconnect();
  }
  client.loop();

  float temp = readTemperature();
  float humidity = readHumidity();
  bool motion = readMotion();

  String payload = "{";
  payload += "\"deviceId\":\"esp32-01\",";
  payload += "\"temperature\":" + String(temp) + ",";
  payload += "\"humidity\":" + String(humidity) + ",";
  payload += "\"motion\":" + String(motion) + ",";
  payload += "\"timestamp\":" + String(millis());
  payload += "}";

  String topic = "edgepulse/device/esp32-01/telemetry";

  client.publish(topic.c_str(), payload.c_str());

  Serial.println("Published: " + payload);

  delay(3000);
}