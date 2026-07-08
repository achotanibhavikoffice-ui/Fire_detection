# 🔥 IoT-Based Indoor Fire Detection and Alert System

A real-time fire detection and alert system built using **Arduino Uno** and **NodeMCU ESP8266**, combining multi-sensor hazard detection with local hardware alarms and remote smartphone notifications via the **Blynk IoT platform**.

---

## 📖 Overview

Traditional smoke detectors are passive and non-networked — they sound a local alarm but cannot notify occupants who are away from the premises, nor detect precursor fire signatures like rising gas concentration or abnormal temperature gradients.

This project implements a **two-tier embedded IoT architecture** that:
- Continuously monitors ambient **smoke/gas concentration** and **temperature/humidity**
- Triggers **local alerts** (buzzer + LED) the instant a hazard threshold is breached
- Pushes **real-time data and alerts** to a smartphone via the Blynk cloud, regardless of the user's location

Local safety functions remain fully operational even if Wi-Fi connectivity is lost, ensuring fail-safe behavior by design.

---

## ✨ Features

- 🌡️ **Multi-parameter sensing** — MQ2 gas/smoke sensor + DHT11 temperature & humidity sensor
- 🚨 **Dual-mode alerting** — local buzzer/LED plus remote Blynk push notifications
- 📶 **Wi-Fi connectivity** via NodeMCU ESP8266 (2.4 GHz, 802.11 b/g/n)
- ⚡ **Sub-2-second alert latency** from hazard detection to smartphone notification
- 🛡️ **Fail-safe design** — local alerts work independently of network status
- 💰 **Low-cost build** — total hardware cost of approximately ₹1,060
- 📊 **Live dashboard** — real-time gauges for smoke, temperature, and humidity in the Blynk app

---

## 🏗️ System Architecture

MQ2 Sensor ──┐
├──> Arduino Uno ──> Threshold Check ──> Buzzer + LED (local alert)
DHT11 Sensor ┘                        │
▼
SoftwareSerial (5V→3.3V divider)
│
▼
NodeMCU ESP8266 (Wi-Fi)
│
▼
Blynk Cloud Platform
│
▼
Smartphone Push Notification

**Data flow:**
1. MQ2 and DHT11 sample the environment continuously.
2. Arduino Uno reads sensor values every 500 ms.
3. Readings are evaluated against configured smoke/gas and temperature thresholds.
4. On breach: buzzer and LED activate immediately, and alert data is sent to the NodeMCU over `SoftwareSerial`.
5. NodeMCU parses the data and pushes sensor values + alert status to the Blynk cloud.
6. The user's smartphone receives a push notification and live sensor readings.

---

## 🔧 Hardware Requirements

| Component | Specification | Qty |
|---|---|---|
| Arduino Uno | ATmega328P, 5V, 16 MHz | 1 |
| NodeMCU ESP8266 | ESP-12E, 3.3V, 80 MHz, Wi-Fi 2.4 GHz | 1 |
| MQ2 Gas Sensor | Analog + digital output, 5V | 1 |
| DHT11 Sensor | Temp: 0–50 °C, Humidity: 20–90% RH | 1 |
| Piezoelectric Buzzer | 5V active buzzer | 1 |
| Red LED | 5 mm, 2V forward voltage | 2 |
| Resistors | 220 Ω (LED/Buzzer), 10 kΩ (DHT11 pull-up), 1 kΩ + 2 kΩ (voltage divider) | — |
| Jumper Wires | Male-to-male, male-to-female | 30+ |
| Breadboard | 830-point solderless | 1 |
| USB Cables | Type A–B (Arduino), Micro-USB (NodeMCU) | 2 |

**Estimated total cost:** ₹1,060

---

## 💻 Software Requirements

- [Arduino IDE 2.x](https://www.arduino.cc/en/software)
- ESP8266 board package (via Arduino Boards Manager)
- [Blynk Library](https://github.com/blynkkk/blynk-library) (v1.x)
- [Adafruit DHT Sensor Library](https://github.com/adafruit/DHT-sensor-library)
- SoftwareSerial library (bundled with Arduino IDE)
- Blynk mobile app (Android/iOS)

---

## 🔌 Circuit Connections

| Component | Arduino Pin |
|---|---|
| MQ2 AOUT | A0 |
| DHT11 Data | D7 (via 10 kΩ pull-up) |
| Buzzer | D8 (via 220 Ω resistor) |
| Red LED | D9 (via 220 Ω resistor) |
| NodeMCU RX | D10 (Arduino TX) |
| NodeMCU TX | D11 (Arduino RX) |

> ⚠️ **Note:** The Arduino operates at 5V logic while the NodeMCU GPIOs are 3.3V-tolerant. A resistor voltage divider (1 kΩ / 2 kΩ) must be used on the Arduino TX line to protect the NodeMCU RX pin.

---

## 🚀 Getting Started

### 1. Clone the repository
```bash
git clone https://github.com/<your-username>/iot-fire-detection-system.git
cd iot-fire-detection-system
```

### 2. Set up Blynk
1. Create a new template on the [Blynk web console](https://blynk.cloud).
2. Note down your `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, and `BLYNK_AUTH_TOKEN`.
3. Add virtual pins for humidity (V1), temperature (V2), and smoke (V3), and configure a datastream event named `fire_alert` for push notifications.

### 3. Configure and upload the Arduino firmware
Open `arduino/fire_detection.ino` in the Arduino IDE, verify pin assignments and thresholds, then upload to the Arduino Uno.

### 4. Configure and upload the NodeMCU firmware
Open `nodemcu/blynk_gateway.ino`, replace the following with your credentials, then upload to the NodeMCU ESP8266:
```cpp
#define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"
char ssid[] = "YOUR_WIFI_SSID";
char pass[] = "YOUR_WIFI_PASSWORD";
```

### 5. Power up and test
Allow the MQ2 sensor ~30 seconds to warm up on each power cycle. Monitor output via Serial Monitor (9600 / 115200 baud) and confirm live data on the Blynk dashboard.

---

## 📊 Results

| Condition | MQ2 (ADC) | Temperature | Status |
|---|---|---|---|
| Normal | 80–150 | 28–30 °C | SAFE |
| Simulated fire (flame exposure) | 450–520 | Rising | FIRE DETECTED |

- Alert triggered within **~200 ms** of smoke exposure
- Blynk push notification delivered within **~1.5 seconds**

---

## ⚠️ Known Limitations

- MQ2 is a broad-spectrum sensor and may false-trigger on cooking fumes or solvents
- DHT11 has limited accuracy (±2 °C, ±5% RH) and a 1-second minimum sampling interval
- Remote alerts depend on Wi-Fi availability; local alerts remain functional offline
- Currently a breadboard prototype — not suited for permanent/outdoor deployment

---

## 🔮 Future Work

- Add MQ7 (CO), IR flame sensor, and DS18B20 for multi-modal, more accurate detection
- Edge-based anomaly detection using ML on historical sensor data to reduce false positives
- GSM (SIM800L) backup channel for SMS alerts when Wi-Fi is unavailable
- Move from breadboard to a custom PCB for durable, permanent deployment

---

---

## 📚 References

1. A. Abas et al., "IoT-Based Fire Detection System using MQ2 Sensor and ESP8266," *IJACSA*, vol. 11, no. 3, 2020.
2. M. S. Islam et al., "Smart Fire Detection System Using Arduino and IoT," *ICECIT*, 2021.
3. R. Kumar and S. Singh, "Real-Time Fire and Gas Leakage Detection Using MQ2 and DHT11 with Arduino Uno," *IJERT*, vol. 9, no. 6, 2020.
4. N. Jain et al., "IoT-Based Home Fire and Smoke Detection System," *IEEE Industry 4.0, AI & Communications Tech*, 2022.
5. Blynk Documentation — [docs.blynk.io](https://docs.blynk.io)
6. Espressif Systems, "ESP8266 Technical Reference Manual," 2022.

---

## 👤 Author

**Bhavik**
Semester 6, Information Technology, Thadomal Shahani Engineering College, University of Mumbai

## 📄 License

This project is built for academic and educational purposes.
