/*
 * ESP32 GPS Tracker with MQTT
 * Edge Device untuk IoT GPS Monitoring System
 * 
 * Hardware:
 * - ESP32
 * - Ublox NEO-6M GPS Module
 * - Antenna GPS
 * 
 * Koneksi:
 * - GPS TX -> ESP32 GPIO 12 (RX)
 * - GPS RX -> ESP32 GPIO 13 (TX)
 * - GPS VCC -> 5V
 * - GPS GND -> GND
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <TinyGPS++.h>
#include <HardwareSerial.h>

// ==================== KONFIGURASI WIFI ====================
const char* ssid = "PutriTunggal";
const char* password = "uu311009";

// ==================== KONFIGURASI MQTT ====================
const char* mqtt_server = "192.168.100.35";
const int mqtt_port = 1883;
const char* mqtt_topic = "gps/coordinates";
const char* device_id = "esp32-gps-002"; 

// ==================== KONFIGURASI GPS ====================
static const uint32_t GPSBaud = 9600;
TinyGPSPlus gps;

// Hardware Serial untuk GPS (RX=GPIO12, TX=GPIO13)
HardwareSerial gpsSerial(2);

// ==================== GLOBAL VARIABLES ====================
WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastPublish = 0;
const long publishInterval = 5000; // Publish setiap 5 detik
unsigned long lastMqttRetry = 0;

// ==================== SETUP ====================
void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("\n=================================");
  Serial.println("ESP32 GPS Tracker Starting...");
  Serial.println("=================================");

  // Initialize GPS Serial
  gpsSerial.begin(GPSBaud, SERIAL_8N1, 12, 13);
  Serial.println("GPS Serial initialized at 9600 baud (RX=12, TX=13)");

  // Initialize WiFi
  setupWiFi();

  // Initialize MQTT
  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setCallback(mqttCallback);

  Serial.println("\nDevice Configuration:");
  Serial.println("  Device ID: " + String(device_id));
  Serial.println("  MQTT Broker: " + String(mqtt_server));
  Serial.println("  MQTT Topic: " + String(mqtt_topic));
  Serial.println("  Publish Interval: " + String(publishInterval) + "ms\n");
}

// ==================== MAIN LOOP ====================
void loop() {
  // 1. Selalu kuras dan encode buffer GPS agar tidak tertinggal
  feedGPS();

  // 2. Jaga koneksi WiFi
  if (WiFi.status() != WL_CONNECTED) {
    setupWiFi();
  }

  // 3. Jaga koneksi MQTT secara NON-BLOCKING
  if (!mqttClient.connected()) {
    unsigned long now = millis();
    if (now - lastMqttRetry > 5000) { // Coba hubungi MQTT tiap 5 detik tanpa freeze
      lastMqttRetry = now;
      reconnectMQTT();
    }
  } else {
    mqttClient.loop();
  }

  // 4. Publish data GPS secara periodik
  unsigned long currentMillis = millis();
  if (currentMillis - lastPublish >= publishInterval) {
    lastPublish = currentMillis;
    
    if (gps.location.isValid()) {
      publishGPSData();
    } else {
      Serial.print("Waiting for GPS fix... Satellites tracked: ");
      Serial.print(gps.satellites.value());
      Serial.print(" | Characters received from GPS: ");
      Serial.println(gps.charsProcessed());
      
      if (gps.charsProcessed() == 0) {
        Serial.println("  [WARNING] No data received from GPS module. Please check RX/TX wiring!");
      }
    }
  }
}

// ==================== HELPER FUNCTION UNTUK GPS ====================
void feedGPS() {
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }
}

// ==================== WIFI SETUP ====================
void setupWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) { // Timeout ~10 detik
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nWiFi Connection Failed! Will retry in background...");
  }
}

// ==================== MQTT FUNCTIONS ====================
void reconnectMQTT() {
  Serial.print("Attempting MQTT connection...");
  
  if (mqttClient.connect(device_id)) {
    Serial.println(" Connected!");
  } else {
    Serial.print(" Failed, rc=");
    Serial.println(mqttClient.state());
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("]: ");
  
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

// ==================== PUBLISH GPS DATA ====================
void publishGPSData() {
  String payload = "{";
  payload += "\"deviceId\":\"" + String(device_id) + "\",";
  payload += "\"latitude\":" + String(gps.location.lat(), 6) + ",";
  payload += "\"longitude\":" + String(gps.location.lng(), 6) + ",";
  payload += "\"speed\":" + String(gps.speed.kmph(), 1) + ",";
  payload += "\"altitude\":" + String(gps.altitude.meters(), 1) + ",";
  payload += "\"satellites\":" + String(gps.satellites.value()) + ",";
  payload += "\"hdop\":" + String(gps.hdop.hdop(), 2) + ","; // Menggunakan .hdop() agar dpt nilai desimal asli
  payload += "\"battery\":100";
  payload += "}";

  if (mqttClient.publish(mqtt_topic, payload.c_str())) {
    Serial.println("GPS Data Published:");
    Serial.println(payload);
  } else {
    Serial.println("Failed to publish GPS data");
  }
}