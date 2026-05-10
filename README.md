# EdgePulse

EdgePulse is a lightweight edge-to-cloud IoT monitoring platform built with ESP32, MQTT, Docker, and realtime telemetry dashboards.

The project simulates and manages IoT devices that publish telemetry data such as:
- temperature
- humidity
- uptime
- device status
- alerts

This repository is designed as a practical IoT/Edge Engineering portfolio project.

---

# Architecture

```text
ESP32 Devices
        ↓
   MQTT Broker
        ↓
 Backend Service
        ↓
    Database
        ↓
 REST API / Dashboard