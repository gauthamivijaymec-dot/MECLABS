#define BLYNK_PRINT Serial

// -------- BLYNK DETAILS --------
#define BLYNK_TEMPLATE_ID "TMPL3cOlAkNGQ"
#define BLYNK_TEMPLATE_NAME "SMART HELMET"
#define BLYNK_AUTH_TOKEN "ER_4T4xTFeQPGoa1Bi6XvhQ2s5w0HSfl"
// -------- LIBRARIES --------
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>
#include <Wire.h>
#include <MPU6050.h>

// -------- PIN DEFINITIONS --------
#define GAS_PIN 34          // MQ Gas sensor (ADC)
#define DHTPIN 4            // DHT11 data pin
#define DHTTYPE DHT11
#define BUZZER 25           // Buzzer pin

// -------- THRESHOLDS --------
int gasThreshold = 2000;    // Adjust as needed
float fallThreshold = 2.5;  // Acceleration threshold
float tempThreshold = 25;   // Temperature in °C

// -------- OBJECTS --------
DHT dht(DHTPIN, DHTTYPE);
MPU6050 mpu;
BlynkTimer timer;

// -------- WIFI CREDENTIALS --------
char ssid[] = "Maria";
char pass[] = "12345678";

// -------- SENSOR FUNCTION --------
void readSensors() {
  // Gas sensor
  int gasValue = analogRead(GAS_PIN);

  // DHT11
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // MPU6050
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);
  float acc = sqrt((ax * ax) + (ay * ay) + (az * az)) / 16384.0;

  // Send data to Blynk
  Blynk.virtualWrite(V0, gasValue);
  Blynk.virtualWrite(V1, temperature);
  Blynk.virtualWrite(V3, humidity);

  digitalWrite(BUZZER, LOW);

  // Gas alert
  if (gasValue > gasThreshold) {
    digitalWrite(BUZZER, HIGH);
    Blynk.logEvent("gas_alert", "Gas Leak Detected!");
  }

  // Fall detection alert
  if (acc > fallThreshold) {
    digitalWrite(BUZZER, HIGH);
    Blynk.virtualWrite(V2, 255);
    Blynk.logEvent("fall_alert", "Worker Fall Detected!");
  } else {
    Blynk.virtualWrite(V2, 0);
  }

  // Temperature alert
  if (temperature > tempThreshold) {
    digitalWrite(BUZZER, HIGH);
    Blynk.logEvent("temp_alert", "High Temperature Detected!");
  }

  // Serial monitor
  Serial.print("Gas: ");
  Serial.print(gasValue);
  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.print(" | Hum: ");
  Serial.print(humidity);
  Serial.print(" | Acc: ");
  Serial.println(acc);
}

// -------- SETUP --------
void setup() {
  Serial.begin(115200);

  pinMode(BUZZER, OUTPUT);
  digitalWrite(BUZZER, LOW);

  dht.begin();
  Wire.begin(21, 22);       // ESP32 I2C pins
  mpu.initialize();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, readSensors);

  Blynk.logEvent("helmet_on", "Smart Helmet Activated");
}

// -------- LOOP --------
void loop() {
  Blynk.run();
  timer.run();
}
