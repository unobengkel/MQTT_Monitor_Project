#include "MQTTMonitor.h"

/**
 * @brief Constructor
 * Menginisialisasi objek PubSubClient dengan client WiFi.
 */
MQTTMonitor::MQTTMonitor() : _client(_espClient) {
}

/**
 * @brief Inisialisasi parameter dan konfigurasi awal.
 */
void MQTTMonitor::begin(const char* ssid, const char* pass, const char* mqttServer, int mqttPort, const char* topic) {
    _ssid = ssid;
    _password = pass;
    _mqttServer = mqttServer;
    _mqttPort = mqttPort;
    _mqttTopic = topic;

    setupWifi();
    
    // Konfigurasi MQTT
    _client.setServer(_mqttServer, _mqttPort);
    
    // Menggunakan Lambda untuk mendaftarkan callback agar tetap dalam konteks class
    _client.setCallback([this](char* topic, byte* payload, unsigned int length) {
        this->callback(topic, payload, length);
    });
}

/**
 * @brief Logika internal untuk menghubungkan ke jaringan Wi-Fi.
 */
void MQTTMonitor::setupWifi() {
    delay(10);
    Serial.println("\n--- WiFi Setup ---");
    Serial.printf("Connecting to: %s\n", _ssid);

    WiFi.mode(WIFI_STA);
    WiFi.begin(_ssid, _password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    randomSeed(micros());
    Serial.println("\nWiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
}

/**
 * @brief Menangani pesan MQTT yang masuk (Downlink).
 */
void MQTTMonitor::callback(char* topic, byte* payload, unsigned int length) {
    Serial.printf("Message arrived [%s]\n", topic);
    
    // Parsing payload menjadi string
    String message;
    for (int i = 0; i < length; i++) {
        message += (char)payload[i];
    }

    // Deserialisasi JSON jika pesan masuk
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, message);

    if (error) {
        Serial.print("JSON Parse Failed: ");
        Serial.println(error.c_str());
        return;
    }

    // Contoh logika eksekusi perintah dari web
    if (doc.containsKey("cmd")) {
        const char* cmd = doc["cmd"];
        Serial.printf("Command Received: %s\n", cmd);
    }
}

/**
 * @brief Logika Reconnection MQTT yang tangguh.
 */
void MQTTMonitor::reconnect() {
    while (!_client.connected()) {
        Serial.print("Attempting MQTT connection...");
        
        // Membuat Client ID unik untuk menghindari tabrakan koneksi di broker
        String clientId = "ESP32-Client-";
        clientId += String(random(0xffff), HEX);

        if (_client.connect(clientId.c_str())) {
            Serial.println("Connected to Broker");
            // Melakukan subscribe ke topik sendiri jika ingin menerima feedback
            _client.subscribe(_mqttTopic); 
        } else {
            Serial.printf("Failed, rc=%d. Retrying in 5 seconds...\n", _client.state());
            delay(5000);
        }
    }
}

/**
 * @brief Loop utama untuk menjaga konektivitas.
 */
void MQTTMonitor::run() {
    if (WiFi.status() != WL_CONNECTED) {
        setupWifi();
    }
    
    if (!_client.connected()) {
        reconnect();
    }
    _client.loop();
}

/**
 * @brief Mengemas data sensor ke JSON dan mengirimkannya (Uplink).
 */
void MQTTMonitor::sendData(float temperature, float humidity) {
    if (!_client.connected()) return;

    // Validasi data sensor
    if (isnan(temperature) || isnan(humidity)) {
        Serial.println("Invalid sensor data! Skipping publish.");
        return;
    }

    // Membuat JSON Payload
    StaticJsonDocument<128> doc;
    doc["temperature"] = serialized(String(temperature, 2));
    doc["humidity"] = serialized(String(humidity, 2));
    doc["status"] = "online";

    char buffer[128];
    serializeJson(doc, buffer);

    // Publish ke Broker
    if (_client.publish(_mqttTopic, buffer)) {
        Serial.printf("Published to %s: %s\n", _mqttTopic, buffer);
    } else {
        Serial.println("Publish failed!");
    }
}