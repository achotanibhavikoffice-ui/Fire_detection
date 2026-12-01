#if defined(__has_include) && __has_include("secrets.h")
#include "secrets.h"
#else
#define BLYNK_TEMPLATE_ID   "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "YOUR_BLYNK_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"
#define WIFI_SSID           "YOUR_WIFI_SSID"
#define WIFI_PASSWORD       "YOUR_WIFI_PASSWORD"
#endif

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <SoftwareSerial.h>

char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASSWORD;

#define RX_PIN D1
#define TX_PIN D2

// --- Thresholds ---
#define HUMIDITY_THRESHOLD    80
#define TEMPERATURE_THRESHOLD 30
#define SMOKE_THRESHOLD       100

// --- Alert settings ---
#define ALERT_COOLDOWN_MS 5000UL  // 5 seconds between alerts
#define MAX_REPEAT_ALERTS 50000   // max alerts per fire event

SoftwareSerial arduinoSerial(RX_PIN, TX_PIN);

unsigned long lastAlertTime = 0;
bool alertSent = false;
int alertCount = 0;

void setup() {
  Serial.begin(115200);
  arduinoSerial.begin(9600);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  delay(1000);
  Serial.println("--- NodeMCU Online ---");
  Serial.println("--- Waiting for Arduino data ---");
}

void loop() {
  Blynk.run();

  // Reconnect WiFi if dropped
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi lost. Reconnecting...");
    WiFi.reconnect();
    delay(3000);
    return;
  }

  if (arduinoSerial.available()) {
    String data = arduinoSerial.readStringUntil('\n');
    data.trim();

    Serial.println("Received: " + data);

    int hIndex = data.indexOf("H:");
    int tIndex = data.indexOf("T:");
    int sIndex = data.indexOf("S:");
    int hEnd   = (hIndex != -1) ? data.indexOf(" ", hIndex) : -1;
    int tEnd   = (tIndex != -1) ? data.indexOf(" ", tIndex) : -1;

    if (hIndex != -1 && tIndex != -1 && sIndex != -1 && hEnd != -1 && tEnd != -1) {
      float hum   = data.substring(hIndex + 2, hEnd).toFloat();
      float temp  = data.substring(tIndex + 2, tEnd).toFloat();
      int   smoke = data.substring(sIndex + 2).toInt();

      // Send to Blynk dashboard
      Blynk.virtualWrite(V1, hum);
      Blynk.virtualWrite(V2, temp);
      Blynk.virtualWrite(V3, smoke);

      Serial.println("---------------------");
      Serial.print("Humidity    : "); Serial.print(hum);   Serial.println(" %");
      Serial.print("Temperature : "); Serial.print(temp);  Serial.println(" C");
      Serial.print("Smoke (ADC) : "); Serial.println(smoke);

      // Local serial alerts
      if (hum   >= HUMIDITY_THRESHOLD)    Serial.println(">> HUMIDITY ALERT");
      if (temp  >= TEMPERATURE_THRESHOLD) Serial.println(">> TEMPERATURE ALERT");
      if (smoke >= SMOKE_THRESHOLD)       Serial.println(">> SMOKE ALERT");

      // Fire condition check
      bool fireCondition = (temp >= TEMPERATURE_THRESHOLD || smoke >= SMOKE_THRESHOLD);
      unsigned long now = millis();

      if (fireCondition && alertCount < MAX_REPEAT_ALERTS &&
         (!alertSent || (now - lastAlertTime >= ALERT_COOLDOWN_MS))) {

        Serial.println(">> ATTEMPTING BLYNK LOGEVENT NOW");
        Blynk.logEvent("fire_alert",
          String("F I R E   A L A R M! Temp: ") + temp + "C, Smoke: " + smoke);
        lastAlertTime = now;
        alertSent = true;
        alertCount++;
        Serial.println(">> FIRE ALERT SENT TO BLYNK #" + String(alertCount));
      }

      if (alertCount >= MAX_REPEAT_ALERTS) {
        Serial.println(">> MAX ALERTS REACHED - Waiting for condition to clear");
      }

      // Reset when fire condition clears
      if (!fireCondition) {
        alertSent = false;
        alertCount = 0;
      }

      Serial.println("---------------------");

    } else {
      Serial.println("Parse error - unexpected format: " + data);
    }
  }
}
