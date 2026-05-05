#include <MQTTMonitor.h>
#include <DHT.h> // Contoh menggunakan sensor DHT

// 1. Inisialisasi Objek
MQTTMonitor monitor;
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// 2. Konfigurasi
const char* ssid = "NAMA_WIFI_ANDA";
const char* pass = "PASSWORD_WIFI_ANDA";
const char* mqtt_server = "broker.emqx.io"; // Broker publik gratis
const char* topic = "pramono/iot/sensor_data";

unsigned long lastSend = 0;
const int interval = 5000; // Kirim data setiap 5 detik

void setup() {
    Serial.begin(115200);
    dht.begin();

    // Inisialisasi Library (Clean & Simple)
    monitor.begin(ssid, pass, mqtt_server, 1883, topic);
}

void loop() {
    // Menjaga koneksi tetap hidup
    monitor.run();

    // Manajemen pengiriman data non-blocking
    unsigned long now = millis();
    if (now - lastSend > interval) {
        lastSend = now;
        
        float t = dht.readTemperature();
        float h = dht.readHumidity();

        // Mengirim data melalui library
        monitor.sendData(t, h);
    }
}