#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32Servo.h>

// Konfigurasi WiFi
const char* ssid = "hanz";
const char* password = "12345678";

// Konfigurasi Telegram Bot
String botToken = "8323438272:AAGGs5xyX-IR3eZEggNPXSt92GXYjJM8VtM";
String chatID = "6952242238";

// Konfigurasi sensor ultrasonic
const int trigPin = 5;
const int echoPin = 18;

// Servo dan buzzer
Servo servo;
const int servoPin = 19;
const int buzzerPin = 21;

// Threshold jarak (dalam cm)
const int paketThreshold = 10;

void setup() {
  Serial.begin(115200);

  // Setup pin
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  servo.attach(servoPin);
  digitalWrite(buzzerPin, HIGH);
  // Koneksi WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected");
}

void loop() {
  long duration;
  int distance;

  // Baca jarak dari sensor ultrasonic
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;

  Serial.print("Jarak: ");
  Serial.println(distance);

  if (distance < paketThreshold) {
    // Paket terdeteksi
    servo.write(90); // kunci box
    digitalWrite(buzzerPin, LOW);
    delay(1000);
    digitalWrite(buzzerPin, HIGH);

    // Kirim notifikasi ke Telegram
    sendTelegramMessage("📦 Paket telah diterima dan box terkunci.");
    
    // Tunggu agar tidak spam
    delay(10000);
  }

  delay(1000);
}

void sendTelegramMessage(String message) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = "https://api.telegram.org/bot" + botToken + "/sendMessage?chat_id=" + chatID + "&text=" + message;
    http.begin(url);
    int httpCode = http.GET();
    if (httpCode > 0) {
      Serial.println("Notifikasi terkirim ke Telegram");
    } else {
      Serial.println("Gagal kirim notifikasi");
    }
    http.end();
  }
}