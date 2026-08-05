# IoT GPS Tracking and Monitoring System

Welcome to the **IoT GPS Tracking and Monitoring System** project! This project demonstrates an end-to-end IoT solution that captures real-time location data using an ESP32 microcontroller and a NEO-6M GPS module, transmits it securely, processes it on a backend server, and presents it through a dynamic web frontend dashboard.

---

## Table of Contents
- [IoT GPS Tracking and Monitoring System](#iot-gps-tracking-and-monitoring-system)
  - [Table of Contents](#table-of-contents)
  - [1. Introduction \& Storytelling](#1-introduction--storytelling)
    - [1.1 The Power and Benefits of GPS](#11-the-power-and-benefits-of-gps)
    - [1.2 Types of Satellites and GNSS Constellations](#12-types-of-satellites-and-gnss-constellations)
    - [1.3 GNSS Used in This Project](#13-gnss-used-in-this-project)
    - [1.4 The Hardware Duo: ESP32 \& NEO-6M GPS Module](#14-the-hardware-duo-esp32--neo-6m-gps-module)
  - [2. System Architecture](#2-system-architecture)
    - [2.1 High-Level Architecture](#21-high-level-architecture)
- [IoT GPS Tracking and Monitoring System](#iot-gps-tracking-and-monitoring-system-1)
  - [Table of Contents](#table-of-contents-1)
  - [1. Introduction \& Storytelling](#1-introduction--storytelling-1)
    - [1.1 The Power and Benefits of GPS](#11-the-power-and-benefits-of-gps-1)
    - [1.2 Types of Satellites and GNSS Constellations](#12-types-of-satellites-and-gnss-constellations-1)
    - [1.3 GNSS Used in This Project](#13-gnss-used-in-this-project-1)
    - [1.4 The Hardware Duo: ESP32 \& NEO-6M GPS Module](#14-the-hardware-duo-esp32--neo-6m-gps-module-1)
  - [2. System Architecture](#2-system-architecture-1)
    - [2.1 High-Level Architecture](#21-high-level-architecture-1)
    - [2.2 Architecture Breakdown](#22-architecture-breakdown)
    - [3.2 Detailed Module Explanation](#32-detailed-module-explanation)
  - [4. Implementation Evidence \& Screenshots](#4-implementation-evidence--screenshots)
    - [4.1 System Deployment (`ss/1-deployment.png`)](#41-system-deployment-ss1-deploymentpng)
    - [4.2 TinyGPS++ Library Integration (`ss/2-arduino-lib-tiny-gps-plus.png`)](#42-tinygps-library-integration-ss2-arduino-lib-tiny-gps-pluspng)
    - [4.3 Waiting for GPS Satellite Fix (`ss/3-arduino-waiting-posistion-gps-satelit-png.png`)](#43-waiting-for-gps-satellite-fix-ss3-arduino-waiting-posistion-gps-satelit-pngpng)
    - [4.4 Successful Satellite Position Acquisition (`ss/4-arduino-success-get-gps-satelit-png.png`)](#44-successful-satellite-position-acquisition-ss4-arduino-success-get-gps-satelit-pngpng)
    - [4.5 Telemetry Data MQTT Publishing (`ss/5-mqtt-publish.png`)](#45-telemetry-data-mqtt-publishing-ss5-mqtt-publishpng)
    - [4.6 Web Socket Real-Time Map Location (`ss/6-mapping-map-location-gps-with-show-websocket.png`)](#46-web-socket-real-time-map-location-ss6-mapping-map-location-gps-with-show-websocketpng)
    - [4.7 Interactive Map Interface (`ss/7-mapping-map-location-gps.png`)](#47-interactive-map-interface-ss7-mapping-map-location-gpspng)
    - [4.8 Physical GPS Prototype Setup (`ss/8-prototype-gps.jpg`)](#48-physical-gps-prototype-setup-ss8-prototype-gpsjpg)
    - [4.9 Postman API Test - Send Coordinates (`ss/9-postmant-test-via-send-publish-coordinate.png`)](#49-postman-api-test---send-coordinates-ss9-postmant-test-via-send-publish-coordinatepng)
    - [4.10 Postman API Test - Device Position History (`10-postmant-test-list-history-position-device.png`)](#410-postman-api-test---device-position-history-10-postmant-test-list-history-position-devicepng)
    - [4.11 Postman API Test - List All Registered Devices (`11-postmant-test-ist-all-device.png`)](#411-postman-api-test---list-all-registered-devices-11-postmant-test-ist-all-devicepng)

---

## 1. Introduction & Storytelling

### 1.1 The Power and Benefits of GPS
Imagine a world where you could never get lost, where logistics companies know the exact second a delivery truck will arrive, and where loved ones or valuable assets can be located instantly anywhere on Earth. This is the magic of the **Global Positioning System (GPS)**.

GPS has revolutionized modern life. It powers emergency response systems (EMS) to find people in distress, enables precision agriculture to optimize crop yield, helps fleet managers track thousands of vehicles in real time, and allows everyday people to navigate unfamiliar cities effortlessly. By combining low-cost microcontrollers with GPS technology, we can build custom tracking devices for personal vehicles, pet collars, logistics containers, or smart wearables.

### 1.2 Types of Satellites and GNSS Constellations
GPS is part of a broader umbrella term known as **GNSS (Global Navigation Satellite System)**. Around the Earth, several satellite constellations orbit in Medium Earth Orbit (MEO) to provide global positioning coverage:

1. **GPS (USA):** The pioneer system operated by the United States Space Force, consisting of 30+ operational satellites broadcasting microwave signals globally.
2. **GLONASS (Russia):** Russia's global navigation satellite system providing full global coverage.
3. **Galileo (European Union):** The EU's highly precise civilian-operated satellite navigation network.
4. **BeiDou (China):** China's satellite navigation system featuring global coverage with high positioning accuracy.
5. **QZSS (Japan) & NavIC (India):** Regional satellite navigation systems designed to boost accuracy in specific geographical zones.

### 1.3 GNSS Used in This Project
This project utilizes the **GPS (Navstar)** constellation supported by the u-blox NEO-6M module. The module receives signals from visible orbiting GPS satellites, measures the time delay of radio signals sent from at least 4 satellites, and calculates its exact latitude, longitude, altitude, and UTC timestamp using 3D trilateration.

### 1.4 The Hardware Duo: ESP32 & NEO-6M GPS Module
To bring this project to life, two key hardware components work together seamlessly:

- **u-blox NEO-6M GPS Module:** A compact, low-cost, high-performance GPS receiver equipped with an onboard EEPROM and ceramic patch antenna. It parses NMEA sentence strings (e.g., `$GPRMC`, `$GPGGA`) over UART serial interface at a baud rate of 9600.
- **ESP32 Microcontroller:** A powerful, dual-core 32-bit Wi-Fi and Bluetooth-enabled microcontroller. The ESP32 reads raw NMEA data from the NEO-6M via UART, parses the latitude/longitude using libraries (such as TinyGPS++), formats the spatial data into JSON payloads, and transmits it wirelessly over Wi-Fi/MQTT.

---

## 2. System Architecture

### 2.1 High-Level Architecture
The complete system flow and structural design are documented in `design/architecture.png`.


# IoT GPS Tracking and Monitoring System

Welcome to the **IoT GPS Tracking and Monitoring System** project! This project demonstrates an end-to-end IoT solution that captures real-time location data using an ESP32 microcontroller and a NEO-6M GPS module, transmits it securely, processes it on a backend server, and presents it through a dynamic web frontend dashboard.

---

## Table of Contents
- [IoT GPS Tracking and Monitoring System](#iot-gps-tracking-and-monitoring-system)
  - [Table of Contents](#table-of-contents)
  - [1. Introduction \& Storytelling](#1-introduction--storytelling)
    - [1.1 The Power and Benefits of GPS](#11-the-power-and-benefits-of-gps)
    - [1.2 Types of Satellites and GNSS Constellations](#12-types-of-satellites-and-gnss-constellations)
    - [1.3 GNSS Used in This Project](#13-gnss-used-in-this-project)
    - [1.4 The Hardware Duo: ESP32 \& NEO-6M GPS Module](#14-the-hardware-duo-esp32--neo-6m-gps-module)
  - [2. System Architecture](#2-system-architecture)
    - [2.1 High-Level Architecture](#21-high-level-architecture)
- [IoT GPS Tracking and Monitoring System](#iot-gps-tracking-and-monitoring-system-1)
  - [Table of Contents](#table-of-contents-1)
  - [1. Introduction \& Storytelling](#1-introduction--storytelling-1)
    - [1.1 The Power and Benefits of GPS](#11-the-power-and-benefits-of-gps-1)
    - [1.2 Types of Satellites and GNSS Constellations](#12-types-of-satellites-and-gnss-constellations-1)
    - [1.3 GNSS Used in This Project](#13-gnss-used-in-this-project-1)
    - [1.4 The Hardware Duo: ESP32 \& NEO-6M GPS Module](#14-the-hardware-duo-esp32--neo-6m-gps-module-1)
  - [2. System Architecture](#2-system-architecture-1)
    - [2.1 High-Level Architecture](#21-high-level-architecture-1)
    - [2.2 Architecture Breakdown](#22-architecture-breakdown)
    - [3.2 Detailed Module Explanation](#32-detailed-module-explanation)
  - [4. Implementation Evidence \& Screenshots](#4-implementation-evidence--screenshots)
    - [4.1 System Deployment (`ss/1-deployment.png`)](#41-system-deployment-ss1-deploymentpng)
    - [4.2 TinyGPS++ Library Integration (`ss/2-arduino-lib-tiny-gps-plus.png`)](#42-tinygps-library-integration-ss2-arduino-lib-tiny-gps-pluspng)
    - [4.3 Waiting for GPS Satellite Fix (`ss/3-arduino-waiting-posistion-gps-satelit-png.png`)](#43-waiting-for-gps-satellite-fix-ss3-arduino-waiting-posistion-gps-satelit-pngpng)
    - [4.4 Successful Satellite Position Acquisition (`ss/4-arduino-success-get-gps-satelit-png.png`)](#44-successful-satellite-position-acquisition-ss4-arduino-success-get-gps-satelit-pngpng)
    - [4.5 Telemetry Data MQTT Publishing (`ss/5-mqtt-publish.png`)](#45-telemetry-data-mqtt-publishing-ss5-mqtt-publishpng)
    - [4.6 Web Socket Real-Time Map Location (`ss/6-mapping-map-location-gps-with-show-websocket.png`)](#46-web-socket-real-time-map-location-ss6-mapping-map-location-gps-with-show-websocketpng)
    - [4.7 Interactive Map Interface (`ss/7-mapping-map-location-gps.png`)](#47-interactive-map-interface-ss7-mapping-map-location-gpspng)
    - [4.8 Physical GPS Prototype Setup (`ss/8-prototype-gps.jpg`)](#48-physical-gps-prototype-setup-ss8-prototype-gpsjpg)
    - [4.9 Postman API Test - Send Coordinates (`ss/9-postmant-test-via-send-publish-coordinate.png`)](#49-postman-api-test---send-coordinates-ss9-postmant-test-via-send-publish-coordinatepng)
    - [4.10 Postman API Test - Device Position History (`10-postmant-test-list-history-position-device.png`)](#410-postman-api-test---device-position-history-10-postmant-test-list-history-position-devicepng)
    - [4.11 Postman API Test - List All Registered Devices (`11-postmant-test-ist-all-device.png`)](#411-postman-api-test---list-all-registered-devices-11-postmant-test-ist-all-devicepng)

---

## 1. Introduction & Storytelling

### 1.1 The Power and Benefits of GPS
Imagine a world where you could never get lost, where logistics companies know the exact second a delivery truck will arrive, and where loved ones or valuable assets can be located instantly anywhere on Earth. This is the magic of the **Global Positioning System (GPS)**.

GPS has revolutionized modern life. It powers emergency response systems (EMS) to find people in distress, enables precision agriculture to optimize crop yield, helps fleet managers track thousands of vehicles in real time, and allows everyday people to navigate unfamiliar cities effortlessly. By combining low-cost microcontrollers with GPS technology, we can build custom tracking devices for personal vehicles, pet collars, logistics containers, or smart wearables.

### 1.2 Types of Satellites and GNSS Constellations
GPS is part of a broader umbrella term known as **GNSS (Global Navigation Satellite System)**. Around the Earth, several satellite constellations orbit in Medium Earth Orbit (MEO) to provide global positioning coverage:

1. **GPS (USA):** The pioneer system operated by the United States Space Force, consisting of 30+ operational satellites broadcasting microwave signals globally.
2. **GLONASS (Russia):** Russia's global navigation satellite system providing full global coverage.
3. **Galileo (European Union):** The EU's highly precise civilian-operated satellite navigation network.
4. **BeiDou (China):** China's satellite navigation system featuring global coverage with high positioning accuracy.
5. **QZSS (Japan) & NavIC (India):** Regional satellite navigation systems designed to boost accuracy in specific geographical zones.

### 1.3 GNSS Used in This Project
This project utilizes the **GPS (Navstar)** constellation supported by the u-blox NEO-6M module. The module receives signals from visible orbiting GPS satellites, measures the time delay of radio signals sent from at least 4 satellites, and calculates its exact latitude, longitude, altitude, and UTC timestamp using 3D trilateration.

### 1.4 The Hardware Duo: ESP32 & NEO-6M GPS Module
To bring this project to life, two key hardware components work together seamlessly:

- **u-blox NEO-6M GPS Module:** A compact, low-cost, high-performance GPS receiver equipped with an onboard EEPROM and ceramic patch antenna. It parses NMEA sentence strings (e.g., `$GPRMC`, `$GPGGA`) over UART serial interface at a baud rate of 9600.
- **ESP32 Microcontroller:** A powerful, dual-core 32-bit Wi-Fi and Bluetooth-enabled microcontroller. The ESP32 reads raw NMEA data from the NEO-6M via UART, parses the latitude/longitude using libraries (such as TinyGPS++), formats the spatial data into JSON payloads, and transmits it wirelessly over Wi-Fi/MQTT.

---

## 2. System Architecture

### 2.1 High-Level Architecture
The complete system flow and structural design are documented in `design/architecture.png`.

(`design/architecture.png`)

### 2.2 Architecture Breakdown
1. **Edge Sensing Layer:** The **NEO-6M GPS Module** continuously captures RF signals from GPS satellites in orbit and calculates geographic coordinates.
2. **Processing & Gateway Layer:** The **ESP32** reads the NMEA strings from serial UART, processes the geographic values (latitude, longitude, speed, satellite count), connects to Wi-Fi, and publishes the data as JSON topics to an MQTT broker.
3. **Message Broker Layer:** An **Eclipse Mosquitto MQTT Broker** hosted inside Docker acts as the central message queue, efficiently routing real-time telemetry messages.
4. **Application Server Layer:** A **Node.js (Express)** application subscribes to the MQTT topics, processes incoming location updates, exposes RESTful API endpoints for historical logs, and manages live web sockets.
5. **Reverse Proxy & Web Dashboard Layer:** **Nginx** acts as a reverse proxy with SSL support, ser

### 3.2 Detailed Module Explanation

- **`docker/`**: Contains configuration files and assets for containerized infrastructure services managed via Docker Compose.
  - **`docker/mosquitto/`**: Configuration directory for the Eclipse Mosquitto MQTT message broker, handling client credentials and pub/sub message policies.
  - **`docker/nginx/`**: Configurations for the Nginx web server and reverse proxy.
    - **`docker/nginx/html/index.html`**: The web dashboard frontend that displays real-time map tracking and GPS telemetry to end users.
    - **`docker/nginx/ssl/`**: SSL/TLS certificate storage for secure HTTPS and WSS (WebSocket Secure) communications.
    - **`docker/nginx/nginx.conf`**: Nginx core routing rules, reverse proxy settings, and HTTP to HTTPS redirects.

- **`microcontroller/`**: Contains C/C++ firmware source code (`.ino` or ESP-IDF) compiled and flashed onto the ESP32 microcontroller using Arduino IDE or PlatformIO. It handles GPS UART communication, Wi-Fi reconnection, and MQTT client publishing.

- **`postman/`**:
  - **`IoT GPS Monitoring API.postman_collection.json`**: Postman API collection containing pre-configured HTTP/REST requests to test backend endpoints, query location history, check system health, and test webhook integrations.

- **`server/`**: The backend server application directory built with Node.js and Express.
  - **`server/src/app.js`**: Main entry point for the backend application. Handles Express server setup, MQTT client subscription, WebSocket live streaming to the frontend, and REST API definitions.
  - **`server/Dockerfile`**: Docker container containerization recipe for building and deploying the Node.js backend environment seamlessly.
  - **`server/package.json`**: Node.js project manifest file defining dependencies (Express, MQTT, Socket.io, etc.) and run scripts.

- **`video/`**: Storage folder for project demonstration videos, hardware testing clips, and UI walkthrough recordings.

- **`docker-compose.yml`**: Central orchestration file that launches and connects all containerized services (Mosquitto Broker, Express Backend, Nginx Web Server) in isolated networks with simple execution (`docker-compose up -d`).

---

## 4. Implementation Evidence & Screenshots

To ensure transparency and facilitate complete project validation, all execution evidence, hardware setup photos, serial logs, and API test captures are stored in the `ss/` directory.

### 4.1 System Deployment (`ss/1-deployment.png`)
![System Deployment](ss/1-deployment.png)
This evidence captures the successful deployment of containerized services using Docker Compose. It verifies that the Mosquitto MQTT Broker, Node.js Express Application Server, and Nginx Web Reverse Proxy containers are built, network-linked, and running healthy without runtime errors or memory leaks.

### 4.2 TinyGPS++ Library Integration (`ss/2-arduino-lib-tiny-gps-plus.png`)
![Arduino TinyGPS++ Library](ss/2-arduino-lib-tiny-gps-plus.png)
This screenshot displays the Arduino IDE library manager setup and source code header inclusion of the `TinyGPS++` library. This library parses incoming NMEA sentence streams from the u-blox NEO-6M GPS module into accessible data structures such as latitude, longitude, altitude, speed, HDOP, and UTC date/time.

### 4.3 Waiting for GPS Satellite Fix (`ss/3-arduino-waiting-posistion-gps-satelit-png.png`)
![Waiting for GPS Satellite Fix](ss/3-arduino-waiting-posistion-gps-satelit-png.png)
This serial monitor output shows the cold-start phase of the GPS receiver. The ESP32 continuously polls serial streams while waiting for the NEO-6M module to lock onto a minimum of four satellite signals. During this phase, diagnostic logging indicates satellite search status and HDOP degradation feedback.

### 4.4 Successful Satellite Position Acquisition (`ss/4-arduino-success-get-gps-satelit-png.png`)
![Successful Satellite Lock](ss/4-arduino-success-get-gps-satelit-png.png)
This serial log demonstrates a successful 3D position fix lock with active satellite constellations. The ESP32 extracts precise coordinates (`Latitude`, `Longitude`), movement speed, and satellite count (e.g., 8+ visible satellites), confirming valid signal processing on the edge hardware layer.

### 4.5 Telemetry Data MQTT Publishing (`ss/5-mqtt-publish.png`)
![MQTT Data Publishing](ss/5-mqtt-publish.png)
This evidence shows the Wi-Fi client and MQTT publishing sequence executed by the ESP32. Upon validating geographic coordinates, the firmware formats the telemetry payload into structured JSON and publishes it to the designated MQTT topic (e.g., `iot/gps/telemetry`) hosted on the Mosquitto broker.

### 4.6 Web Socket Real-Time Map Location (`ss/6-mapping-map-location-gps-with-show-websocket.png`)
![WebSocket Map Tracking](ss/6-mapping-map-location-gps-with-show-websocket.png)
This screenshot presents the web dashboard during active WebSocket communication. As soon as new MQTT packets arrive at the backend server, they are streamed over WebSockets to the web interface, dynamically updating map markers without needing manual page refreshes.

### 4.7 Interactive Map Interface (`ss/7-mapping-map-location-gps.png`)
![Interactive Web Dashboard](ss/7-mapping-map-location-gps.png)
This image showcases the production frontend interface rendered inside the browser via Nginx. It features custom map tile overlays (Leaflet / OpenStreetMap), live telemetry cards displaying speed and coordinates, status indicators, and full navigation controls for user tracking.

### 4.8 Physical GPS Prototype Setup (`ss/8-prototype-gps.jpg`)
![Physical GPS Prototype Setup](ss/8-prototype-gps.jpg)
This photograph illustrates the physical breadboard hardware setup. It details the wiring connections between the ESP32 development board and the u-blox NEO-6M module (VCC, GND, UART RX2/TX2 pins), including the onboard ceramic antenna oriented upward for optimal sky access.

### 4.9 Postman API Test - Send Coordinates (`ss/9-postmant-test-via-send-publish-coordinate.png`)
![Postman Test Send Coordinates](ss/9-postmant-test-via-send-publish-coordinate.png)
This screenshot documents API testing via Postman to test coordinate publishing endpoints directly (`POST /api/v1/location/publish`). It validates backend routing, JSON schema validation, HTTP status `200 OK` response rates, and backend database insertion.

### 4.10 Postman API Test - Device Position History (`10-postmant-test-list-history-position-device.png`)
![Postman Test History Log](ss/10-postmant-test-list-history-position-device.png)
This evidence captures the RESTful GET endpoint test (`GET /api/v1/location/history/:deviceId`). It confirms that historical trajectory logs containing timestamps, latitude, longitude, and movement speed are correctly retrieved in clean, sorted JSON arrays for historical route analysis.

### 4.11 Postman API Test - List All Registered Devices (`11-postmant-test-ist-all-device.png`)
![Postman Test List All Devices](ss/11-postmant-test-ist-all-device.png)
This screenshot highlights testing for the main fleet device directory endpoint (`GET /api/v1/devices`). The API returns a full array of active and inactive tracking devices, their last reported online status, unique hardware IDs, and most recent spatial coordinates.