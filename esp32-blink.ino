/*************************************************
 * SMART ENVIRONMENT IoT PROJECT
 * ESP32 + DHT22 + MQ-2 + OLED + ThingSpeak (HTTP)
 *************************************************/

#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

/* ================= WIFI CONFIG ================= */
const char* ssid = "Wokwi-GUEST";
const char* password = "";

/* ================= THINGSPEAK CONFIG =========== */
const char* thingSpeakServer = "http://api.thingspeak.com/update";
String thingSpeakAPIKey = "TKAPT9XQIF9ZJ91K";

/* ================= OLED CONFIG ================= */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

/* ================= SENSOR CONFIG =============== */
#define DHTPIN 15
#define DHTTYPE DHT22
#define MQ2_PIN 34

/* ================= ANALYTICS CONFIG ============ */
#define AIR_QUALITY_THRESHOLD 1800
#define LED_PIN 25

DHT dht(DHTPIN, DHTTYPE);

/* ================= WIFI CONNECT ================ */
void connectWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

/* ================= SEND DATA TO THINGSPEAK ===== */
void sendToThingSpeak(float t, float h, int airQuality, bool unsafe) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;

    String url = thingSpeakServer;
    url += "?api_key=" + thingSpeakAPIKey;
    url += "&field1=" + String(t);            // Temperature
    url += "&field2=" + String(h);            // Humidity
    url += "&field3=" + String(airQuality);   // Air Quality
    url += "&field4=" + String(unsafe ? 1 : 0);

    http.begin(url);
    http.GET();
    http.end();
  }
}

/* ================= SETUP ======================= */
void setup() {
  pinMode(LED_PIN, OUTPUT);

  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Smart Environment");
  display.println("Air Quality Mode");
  display.display();

  dht.begin();
  connectWiFi();

  delay(2000);
}

/* ================= LOOP ======================== */
void loop() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  int airQuality = analogRead(MQ2_PIN);

  bool unsafe = airQuality > AIR_QUALITY_THRESHOLD;

  // Autonomous action
  digitalWrite(LED_PIN, unsafe ? HIGH : LOW);

  // OLED Display
  display.clearDisplay();
  display.setCursor(0, 0);

  display.println("Sensor Readings");
  display.print("Temp: ");
  display.print(temperature);
  display.println(" C");

  display.print("Humidity: ");
  display.print(humidity);
  display.println(" %");

  display.print("Air Quality: ");
  display.println(airQuality);

  display.println("----------------");

  display.print("STATUS: ");
  display.println(unsafe ? "UNSAFE!" : "SAFE");

  display.display();

  // Send data to ThingSpeak
  sendToThingSpeak(temperature, humidity, airQuality, unsafe);

  delay(15000); // ThingSpeak minimum delay
}
