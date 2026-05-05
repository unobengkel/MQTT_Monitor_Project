#ifndef MQTT_MONITOR_H
#define MQTT_MONITOR_H

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

/**
 * @class MQTTMonitor
 * @brief Library untuk monitoring IoT berbasis MQTT dengan format JSON.
 * Standar Clean Architecture: Memisahkan logika infrastruktur dari aplikasi utama.
 */
class MQTTMonitor {
private:
    // Konfigurasi Koneksi Jaringan & MQTT
    const char* _ssid;
    const char* _password;
    const char* _mqttServer;
    int _mqttPort;
    const char* _mqttTopic;

    // Instance Hardware & Protocol
    WiFiClient _espClient;
    PubSubClient _client;

    // Internal Helpers (Private Logic)
    void setupWifi();
    void reconnect();
    void callback(char* topic, byte* payload, unsigned int length);

public:
    /**
     * @brief Constructor untuk inisialisasi awal.
     */
    MQTTMonitor();

    /**
     * @brief Inisialisasi parameter jaringan dan broker.
     * @param ssid Nama WiFi
     * @param pass Password WiFi
     * @param mqttServer Alamat Broker (Host)
     * @param mqttPort Port MQTT (Default 1883)
     * @param topic Topik untuk publish data
     */
    void begin(const char* ssid, const char* pass, const char* mqttServer, int mqttPort, const char* topic);
    
    /**
     * @brief Menjaga koneksi tetap hidup dan memproses antrian MQTT.
     * Harus dipanggil di dalam loop() utama.
     */
    void run();
    
    /**
     * @brief Mengirim data sensor terformat JSON ke broker.
     * @param temperature Nilai suhu
     * @param humidity Nilai kelembapan
     */
    void sendData(float temperature, float humidity);
};

#endif