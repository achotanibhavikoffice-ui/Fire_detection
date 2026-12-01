# Fire Detection System Architecture

## Two-Tier Fail-Safe IoT Topology

```mermaid
flowchart LR
    subgraph Edge["Tier 1: Edge Sensing & Fail-Safe Alarm (Arduino Uno · 5V)"]
        MQ2[MQ-2 Smoke/Gas Sensor<br/>Pin A0] --> UNO[Arduino Uno<br/>ATmega328P]
        DHT[DHT11 Temp & Humidity<br/>Pin D4] --> UNO
        UNO --> BUZ[Active Buzzer<br/>Pin D8]
        UNO --> LED1[Status LED<br/>Pin D6]
        UNO --> LED2[Alert LED<br/>Pin D7]
    end

    subgraph Gateway["Tier 2: Cloud Telemetry Gateway (NodeMCU ESP8266 · 3.3V)"]
        UNO -->|SoftwareSerial 9600 baud<br/>TX D3 → 1kΩ/2kΩ Divider → RX D1<br/>Frame: H:xx T:yy S:zzz| ESP[NodeMCU ESP8266]
        ESP -->|Wi-Fi 2.4 GHz<br/>V1/V2/V3 + fire_alert| BLYNK[Blynk Cloud Platform]
        BLYNK --> PHONE[Smartphone Push Notification<br/>& Live Dashboard]
    end
```

## UART Frame Protocol

The Arduino Uno transmits a newline-terminated telemetry frame every 2 seconds over `SoftwareSerial` at `9600` baud:

```text
H:<humidity_float> T:<temperature_float> S:<mq2_adc_int>\n
```

Example:

```text
H:62.00 T:29.40 S:118
```

## Verified Hardware Pinout (Matches `arduino.ino` & `nodemcu.ino`)

| Signal / Component | Arduino Uno Pin | NodeMCU ESP8266 Pin | Notes |
|---|---|---|---|
| MQ-2 Analog Output (`AOUT`) | `A0` | — | 10-bit ADC (`0–1023`), threshold `125` (Arduino) / `100` (NodeMCU) |
| DHT11 Data | `D4` | — | Requires 10 kΩ pull-up resistor |
| Status LED (Online indicator) | `D6` | — | Active HIGH when system boots |
| Alert LED (Blinks with alarm) | `D7` | — | Synchronized with buzzer tone |
| Piezoelectric Buzzer | `D8` | — | Distinct alarm frequencies for humidity / temperature / smoke |
| UART Link (Arduino TX → NodeMCU RX) | `D3` (TX) | `D1` (RX) | Use 1 kΩ / 2 kΩ voltage divider (5V → 3.3V level shift) |
| UART Link (NodeMCU TX → Arduino RX) | `D2` (RX) | `D2` (TX) | `SoftwareSerial` at 9600 baud |
