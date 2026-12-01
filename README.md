# 🔥 IoT-Based Indoor Fire Detection and Alert System

[![Firmware Compilation CI](https://github.com/achotanibhavikoffice-ui/Fire_detection/actions/workflows/ci.yml/badge.svg)](https://github.com/achotanibhavikoffice-ui/Fire_detection/actions/workflows/ci.yml)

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
- 🔐 **Credential separation** — Wi-Fi & Blynk tokens live in a git-ignored `secrets.h` (template in `secrets.example.h`)
- 💰 **Low-cost build** — total hardware cost of approximately ₹1,060
- 📊 **Live dashboard** — real-time gauges for smoke, temperature, and humidity in the Blynk app

---

## 🏗️ System Architecture

*(See [ARCHITECTURE.md](ARCHITECTURE.md) for full protocol & pinout documentation.)*

```mermaid
flowchart LR
    MQ2[MQ2 Gas/Smoke<br/>Pin A0] --> UNO[Arduino Uno<br/>Threshold Engine]
    DHT[DHT11 Temp/Hum<br/>Pin D4] --> UNO
    UNO --> ALARM[Buzzer D8 + Alert LED D7<br/>Status LED D6]
    UNO -->|SoftwareSerial 9600 baud<br/>D3 TX → 1kΩ/2kΩ → D1 RX| ESP[NodeMCU ESP8266]
    ESP -->|Wi-Fi 2.4 GHz| BLYNK[Blynk Cloud<br/>V1 / V2 / V3 + fire_alert]
    BLYNK --> APP[Smartphone Push Alert & Gauges]
```

**Data flow:**
1. MQ2 and DHT11 sample the environment continuously.
2. Arduino Uno reads sensor values every 2 seconds (`delay(2000)` in `arduino.ino`).
3. Readings are evaluated against configured humidity (`≥ 70%`), temperature (`≥ 30 °C`), and smoke (`≥ 125 ADC`) thresholds.
4. On breach: buzzer and alert LED activate immediately, and formatted telemetry (`H:<hum> T:<temp> S:<smoke>`) is streamed to the NodeMCU over `SoftwareSerial`.
5. NodeMCU parses the telemetry frame, publishes live values to Blynk virtual pins (`V1`, `V2`, `V3`), and dispatches a `fire_alert` push event with cooldown throttling.

---

## 📸 Hardware Prototype & Blynk Dashboard

| Breadboard Circuit | Active Hardware Prototype | Blynk Live Dashboard |
|---|---|---|
| ![Circuit Setup](./Circuit.jpeg) | ![Circuit Working](./Circuit%20Working.jpeg) | ![Blynk App Dashboard](./Blynk.jpeg) |

---

## 🔧 Hardware Requirements

| Component | Specification | Qty |
|---|---|---|
| Arduino Uno | ATmega328P, 5V, 16 MHz | 1 |
| NodeMCU ESP8266 | ESP-12E, 3.3V, 80 MHz, Wi-Fi 2.4 GHz | 1 |
| MQ2 Gas Sensor | Analog + digital output, 5V | 1 |
| DHT11 Sensor | Temp: 0–50 °C, Humidity: 20–90% RH | 1 |
| Piezoelectric Buzzer | 5V active buzzer | 1 |
| LEDs (Status & Alert) | 5 mm, 2V forward voltage | 2 |
| Resistors | 220 Ω (LED/Buzzer), 10 kΩ (DHT11 pull-up), 1 kΩ + 2 kΩ (voltage divider) | — |
| Jumper Wires | Male-to-male, male-to-female | 30+ |
| Breadboard | 830-point solderless | 1 |
| USB Cables | Type A–B (Arduino), Micro-USB (NodeMCU) | 2 |

**Estimated total cost:** ₹1,060

---

## 💻 Software Requirements

- [Arduino IDE 2.x](https://www.arduino.cc/en/software)
- ESP8266 board package (`esp8266:esp8266` via Arduino Boards Manager)
- [Blynk Library](https://github.com/blynkkk/blynk-library) (v1.x)
- [Adafruit DHT Sensor Library](https://github.com/adafruit/DHT-sensor-library) + Adafruit Unified Sensor
- SoftwareSerial library (bundled with Arduino IDE / ESP8266 core)
- Blynk mobile app (Android/iOS)

---

## 🔌 Circuit Connections

Verified directly against [`arduino.ino`](./arduino.ino) and [`nodemcu.ino`](./nodemcu.ino):

| Component | Arduino Uno Pin | NodeMCU ESP8266 Pin |
|---|---|---|
| MQ2 `AOUT` | `A0` | — |
| DHT11 Data | `D4` (via 10 kΩ pull-up) | — |
| Status LED (System Online) | `D6` (via 220 Ω resistor) | — |
| Alert LED (Blinks with Alarm) | `D7` (via 220 Ω resistor) | — |
| Buzzer | `D8` (via 220 Ω resistor) | — |
| UART Link (Arduino TX → NodeMCU RX) | `D3` (TX) | `D1` (RX, via 1 kΩ / 2 kΩ divider) |
| UART Link (NodeMCU TX → Arduino RX) | `D2` (RX) | `D2` (TX) |

> ⚠️ **Note:** The Arduino operates at 5V logic while the NodeMCU GPIOs are 3.3V-tolerant. A resistor voltage divider (1 kΩ / 2 kΩ) must be used on the Arduino TX (`D3`) line to protect the NodeMCU RX (`D1`) pin.

---

## 🚀 Getting Started

### 1. Clone the repository
```bash
git clone https://github.com/achotanibhavikoffice-ui/Fire_detection.git
cd Fire_detection
```

### 2. Set up Blynk
1. Create a new template on the [Blynk web console](https://blynk.cloud).
2. Note down your `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, and `BLYNK_AUTH_TOKEN`.
3. Add virtual pins for humidity (`V1`), temperature (`V2`), and smoke (`V3`), and configure a datastream event named `fire_alert` for push notifications.

### 3. Configure and upload the Arduino firmware
Open [`arduino.ino`](./arduino.ino) in the Arduino IDE, verify pin assignments and thresholds, and upload to the Arduino Uno.

### 4. Configure secrets and upload the NodeMCU firmware
Copy [`secrets.example.h`](./secrets.example.h) to `secrets.h` (which is git-ignored) and fill in your own credentials:
```cpp
#define BLYNK_TEMPLATE_ID   "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_BLYNK_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"
#define WIFI_SSID           "YOUR_WIFI_SSID"
#define WIFI_PASSWORD       "YOUR_WIFI_PASSWORD"
```
Then open [`nodemcu.ino`](./nodemcu.ino) in the Arduino IDE and upload to the NodeMCU ESP8266.

### 5. Power up and test
Allow the MQ2 sensor ~30 seconds to warm up on each power cycle. Monitor output via Serial Monitor (`9600` baud on Arduino / `115200` baud on NodeMCU) and confirm live data on the Blynk dashboard.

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

## 📚 References

1. A. Abas et al., "IoT-Based Fire Detection System using MQ2 Sensor and ESP8266," *IJACSA*, vol. 11, no. 3, 2020.
2. M. S. Islam et al., "Smart Fire Detection System Using Arduino and IoT," *ICECIT*, 2021.
3. R. Kumar and S. Singh, "Real-Time Fire and Gas Leakage Detection Using MQ2 and DHT11 with Arduino Uno," *IJERT*, vol. 9, no. 6, 2020.
4. N. Jain et al., "IoT-Based Home Fire and Smoke Detection System," *IEEE Industry 4.0, AI & Communications Tech*, 2022.
5. Blynk Documentation — [docs.blynk.io](https://docs.blynk.io)
6. Espressif Systems, "ESP8266 Technical Reference Manual," 2022.

---

## 👤 Author

**Bhavik Achotani**
Department of Information Technology, Thadomal Shahani Engineering College, University of Mumbai

## 📄 License

This project is built for academic and educational purposes.
