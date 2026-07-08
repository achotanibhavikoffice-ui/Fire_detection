#include <DHT.h>
#include <SoftwareSerial.h>

#define DHTPIN 4
#define DHTTYPE DHT11
#define MQ2_PIN A0
#define BUZZER 8
#define LED_STATUS 6    // stays ON when system is running
#define LED_ALERT 7     // blinks with buzzer

SoftwareSerial nodeSerial(2, 3);  // RX=2, TX=3

DHT dht(DHTPIN, DHTTYPE);

#define TEMP_THRESHOLD 30
#define HUM_THRESHOLD 70
#define SMOKE_THRESHOLD 125

void setup() {
  Serial.begin(9600);
  nodeSerial.begin(9600);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED_STATUS, OUTPUT);
  pinMode(LED_ALERT, OUTPUT);
  dht.begin();
  delay(1000);
  digitalWrite(LED_STATUS, HIGH);  // turn ON status LED
  Serial.println("--- System Online ---");
}

void beep(int frequency, int times, int duration, int pause) {
  for (int i = 0; i < times; i++) {
    tone(BUZZER, frequency);   // generate sound
    digitalWrite(LED_ALERT, HIGH);
    
    delay(duration);
    
    noTone(BUZZER);            // stop sound
    digitalWrite(LED_ALERT, LOW);
    
    delay(pause);
  }
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  int s = analogRead(MQ2_PIN);

  if (isnan(h) || isnan(t)) {
    Serial.println("DHT11 read failed!");
    delay(2000);
    return;
  }

  nodeSerial.print("H:"); nodeSerial.print(h);
  nodeSerial.print(" T:"); nodeSerial.print(t);
  nodeSerial.print(" S:"); nodeSerial.println(s);

  Serial.print("H:"); Serial.print(h);
  Serial.print(" T:"); Serial.print(t);
  Serial.print(" S:"); Serial.println(s);

  if (h >= HUM_THRESHOLD) {
    Serial.println("!!! HUMIDITY ALERT !!!");
    beep(1500, 3, 200, 150);   
  }
  if (t >= TEMP_THRESHOLD) {
    Serial.println("!!! TEMPERATURE ALERT !!!");
    beep(1000, 2, 300, 200);
  }
  if (s >= SMOKE_THRESHOLD) {
    Serial.println("!!! SMOKE ALERT !!!");
    beep(2000, 1, 500, 0);   
  }

  delay(2000);
}