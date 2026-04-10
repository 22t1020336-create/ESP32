#define BLYNK_PRINT Serial

#define BLYNK_TEMPLATE_ID "TMPL66JkyPF0h"
#define BLYNK_TEMPLATE_NAME "ESP32SMARTFAN"
#define BLYNK_AUTH_TOKEN "4WGgFA_R5hAb-V0oS0Hwrzt1xXxi221M"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// WIFI
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// HARDWARE
#define DHTPIN 4
#define DHTTYPE DHT22
#define RELAY_PIN 5

#define TEMP_ON 30
#define TEMP_OFF 25

DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// ===== TRẠNG THÁI =====
int fanState = 0;
bool manualMode = false;

// ===== ĐỌC CẢM BIẾN =====
void sendSensor() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("DHT lỗi → fake data");
    t = random(25, 35);
    h = random(50, 80);
  }

  // ===== GỬI ĐÚNG V0 V1 =====
  Blynk.virtualWrite(V0, t); // Temp
  Blynk.virtualWrite(V1, h); // Hum

  Serial.print("Temp: ");
  Serial.print(t);
  Serial.print(" | Hum: ");
  Serial.println(h);

  // ===== AUTO =====
  if (!manualMode) {
    if (t > TEMP_ON) {
      fanState = 1;
    } else if (t < TEMP_OFF) {
      fanState = 0;
    }
  }

  // ===== ÁP DỤNG =====
  digitalWrite(RELAY_PIN, fanState ? LOW : HIGH);

  // ===== GỬI V2 =====
  Blynk.virtualWrite(V2, fanState);

  Serial.print("Fan: ");
  Serial.println(fanState ? "ON" : "OFF");
  Serial.println("----------------");
}

// ===== BUTTON V3 =====
BLYNK_WRITE(V3) {
  manualMode = true; // chuyển sang chế độ tay

  fanState = param.asInt();

  digitalWrite(RELAY_PIN, fanState ? LOW : HIGH);

  // đồng bộ lại Fan
  Blynk.virtualWrite(V2, fanState);

  Serial.print("Manual: ");
  Serial.println(fanState ? "ON" : "OFF");
}

// ===== SETUP =====
void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  dht.begin();

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  timer.setInterval(2000L, sendSensor);
}

// ===== LOOP =====
void loop() {
  Blynk.run();
  timer.run();
}