# IoT GPS Monitoring System

Sistem monitoring GPS real-time untuk melacak perangkat IoT menggunakan MQTT, Node.js backend, dan dashboard map.

## Arsitektur

```
Edge Device (GPS) → MQTT Broker → Backend API → WebSocket → Frontend Map
```

### Komponen

1. **MQTT Broker (Mosquitto)**: Menerima data GPS dari edge device
2. **Backend API (Node.js)**: Memproses dan menyimpan data GPS
3. **Frontend Map (Nginx)**: Dashboard visualisasi real-time
4. **Socket.IO**: Komunikasi real-time antara backend dan frontend

## Prerequisites

- Docker & Docker Compose
- Node.js 18+ (untuk development)

## Struktur Project

```
iot-gps/
├── docker-compose.yml          # Orchestration utama
├── docker/
│   ├── mosquitto/
│   │   └── config/
│   │       └── mosquitto.conf  # Konfigurasi MQTT broker
│   └── nginx/
│       ├── nginx.conf          # Konfigurasi web server
│       └── html/
│           └── index.html      # Dashboard monitoring
├── server/
│   ├── package.json            # Dependencies
│   ├── Dockerfile              # Backend image
│   └── src/
│       └── app.js              # Backend API
└── README.md
```

## Quick Start

### 1. Clone Repository

```bash
git clone https://github.com/dendie851/iot-gps.git
cd iot-gps
```

### 2. Start Services

```bash
# Start semua services
docker-compose up -d

# Lihat logs
docker-compose logs -f

# Stop services
docker-compose down
```

### 3. Access Dashboard

Buka browser dan akses:

```
http://localhost
```

Dashboard akan menampilkan:
- Map dengan marker perangkat GPS
- Daftar perangkat aktif
- Statistik sistem (uptime, total records, dll.)

### 4. Test dengan Sample Data

Untuk testing, Anda bisa publish sample GPS data ke MQTT broker:

```bash
# Install mosquitto clients (jika belum ada)
# Windows: Download dari https://mosquitto.org/download/

# Publish test data
mosquitto_pub -h localhost -p 1883 -t "gps/coordinates" -m '{
  "deviceId": "device-001",
  "latitude": -6.2088,
  "longitude": 106.8456,
  "speed": 45.5,
  "battery": 85,
  "altitude": 10
}'
```

## API Endpoints

### Backend API (http://localhost:3000)

- `GET /health` - Health check
- `GET /api/gps/latest` - Get semua data GPS terbaru
- `GET /api/gps/device/:deviceId` - Get data GPS per device
- `GET /api/gps/history?deviceId=&limit=&offset=` - Get history GPS
- `GET /api/gps/stats` - Get statistik sistem

### MQTT Topics

- `gps/coordinates` - Topic untuk menerima data GPS dari edge device

### WebSocket Events

- `gps_update` - Real-time GPS update broadcast ke semua client
- `gps_history` - Data GPS terbaru dikirim ke client baru

## Edge Device Data Format

Data GPS yang dikirim dari edge device harus dalam format JSON:

```json
{
  "deviceId": "unique-device-id",
  "latitude": -6.2088,
  "longitude": 106.8456,
  "speed": 45.5,
  "battery": 85,
  "altitude": 10
}
```

### Required Fields
- `deviceId` (string): Unique identifier untuk device
- `latitude` (float): Koordinat latitude
- `longitude` (float): Koordinat longitude

### Optional Fields
- `speed` (float): Kecepatan dalam km/h
- `battery` (number): Level battery dalam persen
- `altitude` (number): Ketinggian dalam meter
- `timestamp` (number): Unix timestamp (opsional, otomatis diisi backend)

## Konfigurasi

### Environment Variables

Backend API dapat dikonfigurasi melalui environment variables:

| Variable | Default | Description |
|----------|---------|-------------|
| `MQTT_BROKER_URL` | `mqtt://localhost:1883` | URL MQTT broker |
| `MQTT_TOPIC` | `gps/coordinates` | MQTT topic untuk GPS data |
| `PORT` | `3000` | Port backend API |

### Volume Mounts

Data persisten disimpan di:
- `./docker/mosquitto/data` - Data MQTT (retained messages)
- `./docker/mosquitto/log` - Log MQTT broker

## Monitoring

### Check Service Status

```bash
# Status semua containers
docker-compose ps

# Logs MQTT broker
docker-compose logs mqtt-broker

# Logs backend API
docker-compose logs backend-api

# Logs frontend
docker-compose logs frontend-map
```

### Health Check

```bash
# Check backend health
curl http://localhost:3000/health

# Check MQTT broker (gunakan mosquitto clients)
mosquitto_sub -h localhost -p 1883 -t "test" -C 1
```

## Development

### Backend Development

```bash
cd server

# Install dependencies
npm install

# Start development server (with hot reload)
npm run dev
```

### Frontend Development

Edit file `docker/nginx/html/index.html`. Perubahan akan生效 setelah restart Nginx:

```bash
docker-compose restart frontend-map
```

## Production Deployment

### Using Docker Compose

```bash
# Production mode
docker-compose up -d

# With build
docker-compose up -d --build
```

### Environment Variables (Production)

Buat file `.env` di root directory:

```env
MQTT_BROKER_URL=mqtt://your-mqtt-broker:1883
MQTT_TOPIC=gps/coordinates
PORT=3000
```

## Troubleshooting

### MQTT Connection Issues

```bash
# Test MQTT connection
mosquitto_sub -h localhost -p 1883 -t "gps/coordinates" -v

# Check MQTT broker logs
docker-compose logs mqtt-broker
```

### Backend Not Receiving Data

1. Pastikan MQTT broker running: `docker-compose ps mqtt-broker`
2. Check backend logs: `docker-compose logs backend-api`
3. Verify MQTT topic di backend dan edge device sama

### Frontend Not Showing Data

1. Check browser console untuk errors
2. Verify Socket.IO connection: Lihat Network tab di Developer Tools
3. Test API endpoint: `curl http://localhost:3000/api/gps/stats`

## Tech Stack

- **MQTT**: Eclipse Mosquitto 2.0.18
- **Backend**: Node.js 18, Express, Socket.IO
- **Frontend**: HTML, CSS, JavaScript, Leaflet.js (OpenStreetMap)
- **Web Server**: Nginx Alpine
- **Containerization**: Docker & Docker Compose

## Libraries & Licensing

### Leaflet.js
- **License**: BSD-2-Clause (Free and Open Source)
- **Website**: https://leafletjs.com
- **Description**: Library JavaScript untuk menampilkan map interaktif. Sepenuhnya gratis untuk digunakan baik untuk komersil maupun non-komersial.

### OpenStreetMap
- **License**: Open Database License (ODbL)
- **Website**: https://www.openstreetmap.org
- **Description**: Sumber data map yang digunakan oleh Leaflet. Gratis digunakan dengan atribusi yang sesuai.

### Eclipse Mosquitto
- **License**: EPL / EDL
- **Website**: https://mosquitto.org
- **Description**: MQTT broker open source.

## License

MIT

## Edge Device Setup

### Hardware Requirements

- ESP32 Development Board
- Ublox NEO-6M GPS Module
- Antenna GPS
- Jumper wires
- Power supply (5V DC)

### Wiring Diagram

```
GPS Module    ->    ESP32
-----------------------------
TX            ->    GPIO 16 (RX2)
RX            ->    GPIO 17 (TX2)
VCC          ->    5V
GND          ->    GND
```

### Software Setup

1. Install VS Code: https://code.visualstudio.com/
2. Install PlatformIO Extension di VS Code
3. Clone repository ini
4. Buka folder `edge-device/esp32-gps-tracker` di VS Code
5. Install libraries (otomatis via PlatformIO)

### Configuration

Edit file `edge-device/esp32-gps-tracker/secrets.h`:

```cpp
const char* WIFI_SSID = "YourWiFiName";
const char* WIFI_PASSWORD = "YourWiFiPassword";
const char* MQTT_SERVER = "192.168.1.100"; // IP server MQTT lokal
const char* DEVICE_ID = "esp32-gps-001";
```

### Upload ke ESP32

1. Koneksi ESP32 via USB
2. Di VS Code, klik PlatformIO icon di sidebar
3. Pilih "Upload" atau tekan Ctrl+Alt+U
4. Buka Serial Monitor (Ctrl+Alt+S) untuk melihat output

### MQTT Configuration

**Untuk Testing (Public Broker):**
```cpp
const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
```

**Untuk Production (Local Broker):**
```cpp
const char* MQTT_SERVER = "192.168.1.100"; // IP docker host
const int MQTT_PORT = 1883;
```

### Monitor Output

Setelah upload, buka Serial Monitor:
- Baud rate: 115200
- Anda akan melihat:
  - WiFi connection status
  - GPS fix information
  - MQTT connection status
  - Published GPS data (setiap 5 detik)

### Data Format

ESP32 akan mengirim data JSON ke MQTT topic `gps/coordinates`:

```json
{
  "deviceId": "esp32-gps-001",
  "latitude": -6.2088,
  "longitude": 106.8456,
  "speed": 45.5,
  "altitude": 10,
  "satellites": 8,
  "hdop": 1.2,
  "timestamp": 3456789012,
  "battery": 100
}
```

### Troubleshooting Edge Device

**GPS tidak dapat fix:**
- Pastikan antenna GPS terhubung dengan baik
- GPS fix memerlukan waktu ~30 detik di outdoor
- Cek baud rate GPS (default: 9600)

**WiFi tidak connect:**
- Verifikasi SSID dan password
- Pastikan ESP32 dalam range WiFi
- Cek Serial Monitor untuk error messages

**MQTT tidak connect:**
- Untuk public broker: pastikan internet terhubung
- Untuk local broker: pastikan IP address benar
- Cek firewall di server mengizinkan port 1883

**Data tidak muncul di map:**
- Verifikasi MQTT topic sama antara ESP32 dan backend
- Cek backend logs: `docker-compose logs backend-api`
- Test dengan mosquitto_sub:
  ```bash
  mosquitto_sub -h localhost -p 1883 -t "gps/coordinates" -v
  ```

## License

MIT

## Author

Dendie - 2024
