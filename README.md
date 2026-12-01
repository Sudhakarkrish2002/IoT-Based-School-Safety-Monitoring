# IoT-Based School Safety Monitoring Using KiwisIoT

## 📌 Project Overview

The **IoT-Based School Safety Monitoring System** is designed to monitor environmental conditions using IoT sensors and NodeMCU ESP8266. The system monitors gas/smoke-related readings, temperature, humidity, and motion.

When the MQ-2 gas sensor reading exceeds a predefined threshold, the system activates a buzzer to provide an audible alert. Sensor readings are also transmitted to the **KiwisIoT platform**, where they can be monitored in real time through a dashboard.

This project demonstrates how IoT technology can be used to build a simple environmental monitoring and alert prototype for educational environments.

---

## 🎯 Project Objectives

- Monitor gas and smoke-related sensor readings.
- Measure temperature and humidity.
- Detect motion using a PIR sensor.
- Trigger a buzzer when the gas sensor reading exceeds the configured threshold.
- Monitor sensor data remotely using KiwisIoT.
- Develop a simple IoT-based monitoring prototype.

---

## 🛠️ Hardware Components

| S.No | Component | Quantity |
|---|---|---|
| 1 | NodeMCU ESP8266 | 1 |
| 2 | MQ-2 Gas Sensor | 1 |
| 3 | DHT11 Temperature & Humidity Sensor | 1 |
| 4 | PIR Motion Sensor | 1 |
| 5 | Buzzer | 1 |
| 6 | Breadboard | 1 |
| 7 | Jumper Wires | As required |
| 8 | USB Cable | 1 |

---

## 🔌 Circuit and Pin Connections

| Component | Component Pin | NodeMCU Pin |
|---|---|---|
| MQ-2 Gas Sensor | AO | A0 |
| MQ-2 Gas Sensor | VCC | VIN / 5V |
| MQ-2 Gas Sensor | GND | GND |
| PIR Motion Sensor | OUT | D2 |
| PIR Motion Sensor | VCC | Module-rated supply |
| PIR Motion Sensor | GND | GND |
| DHT11 Sensor | DATA | D4 |
| DHT11 Sensor | VCC | 3.3V |
| DHT11 Sensor | GND | GND |
| Buzzer | IN / Signal | D1 |
| Buzzer | GND | GND |

> **Note:** Check the NodeMCU A0 input voltage limit before connecting the MQ-2 analog output. Use a voltage divider if required.

---

## ⚙️ Software Requirements

- Arduino IDE
- NodeMCU ESP8266 Board Package
- KiwisIoT Library
- DHT Sensor Library by Adafruit
- Adafruit Unified Sensor Library
- Wi-Fi Connection

---

## 📡 KiwisIoT Dashboard

The project uses KiwisIoT to visualize sensor data in real time.

| Channel | Widget Name | Data |
|---|---|---|
| 0 | Gas Sensor | Analog Reading |
| 1 | Temperature | Temperature in °C |
| 2 | Humidity | Humidity in % |
| 3 | Motion | Motion Status |
| 4 | Gas Alert | Alert Status |

### Dashboard Data

- **Channel 0:** MQ-2 sensor analog value.
- **Channel 1:** Temperature reading.
- **Channel 2:** Humidity reading.
- **Channel 3:** PIR motion status.
- **Channel 4:** Gas detection alert status.

---

## 🔄 Working Principle

1. The NodeMCU ESP8266 initializes the sensors and connects to Wi-Fi.
2. The MQ-2 sensor monitors gas-related readings.
3. The DHT11 measures temperature and humidity.
4. The PIR sensor detects motion in the monitored area.
5. The NodeMCU checks the MQ-2 sensor value against a configured threshold.
6. If the gas reading reaches or exceeds the threshold, the buzzer is activated.
7. If the reading falls below the threshold, the buzzer is turned OFF.
8. Sensor readings and alert status are transmitted to KiwisIoT.
9. The data is displayed on the IoT dashboard.

---

## 🚨 Gas Detection Logic

| Condition | Buzzer | Status |
|---|---|---|
| Gas reading ≥ configured threshold | ON | Gas Alert |
| Gas reading < configured threshold | OFF | Normal |

The gas detection threshold is configurable in the Arduino code.

---

## 💻 Code Configuration

Before uploading the code to NodeMCU, update the Wi-Fi credentials:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";
```

KiwisIoT Topic ID:

```cpp
const char* topic = "dash_1795083209761";
```

Gas detection threshold:

```cpp
const int GAS_THRESHOLD = 500;
```

The threshold should be adjusted based on testing and sensor behavior.

---

## 📊 System Features

- Gas and smoke-related sensor monitoring.
- Temperature and humidity monitoring.
- Motion detection.
- Automatic buzzer alert for threshold-based gas detection.
- Real-time IoT dashboard.
- Wi-Fi-based data transmission.
- Simple and low-cost prototype.

---

## 🏫 Applications

- School classrooms.
- Science laboratories.
- Storage rooms.
- Indoor educational spaces.
- Computer laboratories.
- Restricted monitoring areas.

---

## 🚀 Future Improvements

- SMS alerts during emergency conditions.
- Email notifications.
- Multiple sensor nodes across classrooms.
- Additional environmental sensors.
- Historical data visualization.
- Battery backup.
- Improved alert management.

---

## 📝 Conclusion

The IoT-Based School Safety Monitoring System demonstrates the integration of NodeMCU ESP8266, environmental sensors, a buzzer and the KiwisIoT platform.

The prototype monitors gas-related readings, temperature, humidity and motion while providing an audible alert when the gas sensor reading exceeds the configured threshold. The integration with KiwisIoT enables remote visualization of sensor data.

This project demonstrates a practical application of IoT technology for environmental monitoring and alert-system prototyping in educational environments.

---

## ⚠️ Safety Disclaimer

This project is an educational prototype and is not a certified fire, smoke or gas safety system. The MQ-2 sensor and threshold-based buzzer are not substitutes for certified safety detectors or professional safety installations.

---

## 👨‍💻 Technologies Used

- NodeMCU ESP8266
- Arduino IDE
- MQ-2 Gas Sensor
- DHT11 Sensor
- PIR Motion Sensor
- Buzzer
- KiwisIoT
- Wi-Fi
