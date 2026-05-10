const mqtt = require("mqtt");

// HiveMQ public broker
const client = mqtt.connect("mqtt://broker.hivemq.com");

client.on("connect", () => {
  console.log("✅ Connected to HiveMQ");

  client.subscribe("edgepulse/device/+/telemetry", (err) => {
    if (!err) {
      console.log("📡 Subscribed to telemetry topic");
    }
  });
});

client.on("message", (topic, message) => {
  try {
    const data = JSON.parse(message.toString());

    console.log("\n----------------------");
    console.log("📡 Topic:", topic);
    console.log("📊 Device:", data.deviceId);
    console.log("🌡 Temp:", data.temperature);
    console.log("💧 Humidity:", data.humidity);
    console.log("🚶 Motion:", data.motion);
    console.log("⏱ Timestamp:", data.timestamp);
  } catch (err) {
    console.error("Parse error:", err);
  }
});