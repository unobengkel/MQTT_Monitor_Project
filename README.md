# MQTT-Based Zero-Server IoT Monitor

Sistem pemantauan suhu dan kelembapan real-time berbasis IoT dengan arsitektur "Zero-Server". Menggunakan protokol MQTT untuk komunikasi antara perangkat keras (ESP32/ESP8266) dan dashboard Web SPA (Single Page Application).

## 🚀 Fitur Utama
*   **Encapsulated Library:** Logika koneksi Wi-Fi dan MQTT dibungkus rapi dalam library Arduino kustom.
*   **Zero-Server Architecture:** Tidak perlu hosting backend; dashboard hanya berupa satu file HTML mandiri.
*   **Real-time Dashboard:** Visualisasi data instan menggunakan WebSockets.
*   **Dynamic Settings:** Konfigurasi broker MQTT bisa diubah langsung melalui UI Web.
*   **Clean Architecture:** Pemisahan yang jelas antara logika hardware, pengiriman data, dan presentasi data.

## 📁 Struktur Folder
*   `/src`: Source code library (`.h` & `.cpp`).
*   `/examples`: Sketsa contoh penggunaan (`.ino`).
*   `/web`: Dashboard monitor berbasis HTML/Tailwind CSS.

## 🛠️ Instalasi & Penggunaan

### 1. Sisi Hardware (Arduino)
1.  Unduh repositori ini dan masukkan isi folder `src` ke folder `libraries` Arduino IDE Anda.
2.  Buka contoh di `examples/BasicMonitor/BasicMonitor.ino`.
3.  Sesuaikan kredensial Wi-Fi dan topik MQTT.
4.  Flash ke perangkat ESP32/ESP8266 Anda.

### 2. Sisi Dashboard (Web)
1.  Buka file `web/index.html` menggunakan browser apapun.
2.  Klik tombol **Settings**.
3.  Masukkan alamat broker MQTT, port (WebSocket), dan topik yang sama dengan yang diisi di Arduino.
4.  Klik **Save & Connect**.

## ⚙️ Skema Data (JSON)
Library secara otomatis mengirimkan data dalam format berikut:
```json
{
  "temperature": 28.5,
  "humidity": 65.0,
  "status": "online"
}