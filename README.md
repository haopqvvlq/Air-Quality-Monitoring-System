# 🌿 Air Quality Monitoring System (Arduino, IoT)

## 📌 Overview

This project is an **IoT-based Air Quality Monitoring System** designed to measure and monitor environmental conditions in real time.
It collects data from multiple sensors and sends it to a mobile application for visualization and alerts.

The system is capable of tracking:

- 🌡️ Temperature
- 💧 Humidity
- 🫁 CO₂ concentration
- 🌫️ Fine dust (PM levels)

---

## 🚀 Features

- 📡 Real-time data acquisition from multiple sensors
- 📱 Remote monitoring via mobile app (Blynk)
- 🚨 Threshold-based alert system for abnormal air quality
- 🔧 Custom hardware circuit design and assembly
- 🌐 WiFi connectivity for IoT integration

---

## 🛠️ Hardware Components

- Arduino (e.g., Arduino Uno / ESP8266 / ESP32)
- Temperature & Humidity Sensor (e.g., DHT11/DHT22)
- CO₂ Sensor
- PM (Dust) Sensor
- WiFi Module (if using Arduino Uno)
- Power supply and supporting components

---

## 🧠 System Architecture

1. Sensors collect environmental data
2. Arduino processes and reads sensor values
3. Data is sent to Blynk via WiFi
4. User monitors data through mobile app
5. Alerts are triggered when thresholds are exceeded

---

## 📲 Mobile App Integration

- Platform: **Blynk**
- Features:
  - Real-time data display
  - Remote monitoring
  - Notification alerts

---

## 🎥 Demo Videos

### 🔌 WiFi Connection Demo

https://drive.google.com/file/d/1QfBH--fyDCPo-RPagfgOTrj8JkhAhXnp/view?usp=drive_link

### 📱 User Interface Demo

https://drive.google.com/file/d/1M5AIpo-FKzwzPJbaXtME4BMKvO7Qk8qj/view?usp=drive_link

### 🚨 Alert System Demo

https://drive.google.com/file/d/1C3AQ9Z_NIBfnXz26bsnUVU4y3IvB2F6J/view?usp=drive_link

---

## ⚙️ How It Works

- The system continuously reads sensor data
- Data is processed and compared with predefined thresholds
- If values exceed safe limits:
  - Alerts are triggered on the mobile app

- Users can monitor air quality remotely in real time

---

## 📈 Future Improvements

- Add data logging (cloud/database)
- Improve calibration for sensors
- Add OLED/LCD display for local monitoring
- Enhance power efficiency

---
