const mqtt = require("mqtt");
const db = require("./db");

const client = mqtt.connect("mqtt://broker.hivemq.com");

client.on("connect", () => {
  console.log("Connected to HiveMQ");

  client.subscribe("edgepulse/device/+/telemetry");
});

client.on("message", (topic, message) => {
  try {
    const data = JSON.parse(message.toString());

    console.log("Incoming:", data);

    // insert telemetry
    db.run(
      `INSERT INTO telemetry (deviceId, temperature, humidity, motion, timestamp)
       VALUES (?, ?, ?, ?, ?)`,
      [
        data.deviceId,
        data.temperature,
        data.humidity,
        data.motion ? 1 : 0,
        data.timestamp || Date.now()
      ]
    );

    // update device registry
    db.run(
      `INSERT INTO devices (deviceId, lastSeen)
       VALUES (?, ?)
       ON CONFLICT(deviceId)
       DO UPDATE SET lastSeen=excluded.lastSeen`,
      [data.deviceId, Date.now()]
    );

  } catch (err) {
    console.error("MQTT parse error:", err);
  }
});