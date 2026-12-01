#include <ESP8266WiFi.h>
#include <KiwisIoT.h>
#include <DHT.h>

// ================= WIFI CONFIGURATION =================
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// ================= KIWISIOT CONFIGURATION =================
const char* topic = "dash_1795083209761";

KiwisIoT kiwisiot(ssid, pass, topic);

// ================= PIN CONFIGURATION =================
#define MQ2_PIN A0
#define PIR_PIN D2
#define DHT_PIN D4
#define BUZZER_PIN D1

// ================= DHT CONFIGURATION =================
#define DHT_TYPE DHT11
DHT dht(DHT_PIN, DHT_TYPE);

// ================= GAS THRESHOLD =================
const int GAS_THRESHOLD = 500;

// ================= TIMER =================
unsigned long previousMillis = 0;
const unsigned long interval = 2000;

// ================= SETUP =================
void setup() {

  Serial.begin(115200);

  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  dht.begin();

  Serial.println();
  Serial.println("================================");
  Serial.println(" SCHOOL SAFETY MONITORING SYSTEM");
  Serial.println("================================");

  kiwisiot.begin();

  Serial.println("System Initialized");
}

// ================= MAIN LOOP =================
void loop() {

  kiwisiot.run();

  if (millis() - previousMillis >= interval) {

    previousMillis = millis();

    // MQ-2 GAS SENSOR
    int gasValue = analogRead(MQ2_PIN);

    // PIR SENSOR
    int motionValue = digitalRead(PIR_PIN);

    // DHT11 SENSOR
    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    // DHT VALIDATION
    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("DHT11 Reading Failed!");
      temperature = 0;
      humidity = 0;
    }

    // GAS DETECTION
    bool gasDetected = gasValue >= GAS_THRESHOLD;

    // BUZZER CONTROL
    if (gasDetected) {
      digitalWrite(BUZZER_PIN, HIGH);
      Serial.println("!!! GAS DETECTED !!!");
      Serial.println("BUZZER ON");
    } 
    else {
      digitalWrite(BUZZER_PIN, LOW);
      Serial.println("Gas Level Normal");
      Serial.println("BUZZER OFF");
    }

    // SERIAL MONITOR
    Serial.println();
    Serial.println("-------- SENSOR DATA --------");

    Serial.print("Gas Value: ");
    Serial.println(gasValue);

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.print("Motion: ");
    Serial.println(motionValue == HIGH ? "DETECTED" : "NOT DETECTED");

    Serial.print("Gas Status: ");
    Serial.println(gasDetected ? "ALERT" : "NORMAL");

    Serial.println("----------------------------");

    // ================= KIWISIOT DATA =================

    // Channel 0 - Gas Sensor
    kiwisiot.send("0", String(gasValue));

    // Channel 1 - Temperature
    kiwisiot.send("1", String(temperature, 2));

    // Channel 2 - Humidity
    kiwisiot.send("2", String(humidity, 2));

    // Channel 3 - Motion
    kiwisiot.send("3", String(motionValue));

    // Channel 4 - Gas Alert
    kiwisiot.send("4", gasDetected ? "1" : "0");

    Serial.println("Data Sent to KiwisIoT");
  }

  delay(50);
}
