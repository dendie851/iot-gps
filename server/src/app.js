require('dotenv').config();
const express = require('express');
const http = require('http');
const cors = require('cors');
const mqtt = require('mqtt');
const { Server } = require('socket.io');

const app = express();
const server = http.createServer(app);
const io = new Server(server, {
  cors: {
    origin: "*",
    methods: ["GET", "POST"]
  }
});

// Middleware
app.use(cors());
app.use(express.json());
app.use(express.static('public'));

// MQTT Configuration
const MQTT_BROKER_URL = process.env.MQTT_BROKER_URL || 'mqtt://localhost:1883';
const MQTT_TOPIC = process.env.MQTT_TOPIC || 'gps/coordinates';

// In-memory storage untuk data GPS terbaru
const latestGPSData = new Map();
const gpsHistory = [];

// Connect ke MQTT Broker
const mqttClient = mqtt.connect(MQTT_BROKER_URL, {
  clientId: `backend-server-${Math.random().toString(16).slice(2, 8)}`,
  clean: true,
  connectTimeout: 4000,
  reconnectPeriod: 1000
});

mqttClient.on('connect', () => {
  console.log('Connected to MQTT Broker:', MQTT_BROKER_URL);
  
  // Subscribe ke topic GPS
  mqttClient.subscribe(MQTT_TOPIC, (err) => {
    if (err) {
      console.error('Failed to subscribe to topic:', err);
    } else {
      console.log('Subscribed to topic:', MQTT_TOPIC);
    }
  });
});

mqttClient.on('message', (topic, message) => {
  try {
    const gpsData = JSON.parse(message.toString());
    console.log('Received GPS data:', gpsData);
    
    // Store data dengan device ID sebagai key
    if (gpsData.deviceId) {
      latestGPSData.set(gpsData.deviceId, {
        ...gpsData,
        timestamp: Date.now()
      });
      
      // Add to history (keep last 1000 records per device)
      gpsHistory.push({
        ...gpsData,
        timestamp: Date.now()
      });
      
      if (gpsHistory.length > 10000) {
        gpsHistory.shift();
      }
      
      // Broadcast ke semua client yang terhubung via WebSocket
      io.emit('gps_update', gpsData);
    }
  } catch (error) {
    console.error('Error parsing GPS data:', error);
  }
});

mqttClient.on('error', (err) => {
  console.error('MQTT Error:', err);
});

mqttClient.on('reconnect', () => {
  console.log('Reconnecting to MQTT Broker...');
});

// Socket.IO untuk real-time communication
io.on('connection', (socket) => {
  console.log('Client connected:', socket.id);
  
  // Kirim data GPS terbaru ke client yang baru terhubung
  socket.emit('gps_history', Array.from(latestGPSData.values()));
  
  socket.on('disconnect', () => {
    console.log('Client disconnected:', socket.id);
  });
});

// API Routes

// Health check
app.get('/health', (req, res) => {
  res.status(200).json({ 
    status: 'healthy', 
    timestamp: Date.now(),
    mqtt: mqttClient.connected ? 'connected' : 'disconnected'
  });
});

// Get all latest GPS data
app.get('/api/gps/latest', (req, res) => {
  const data = Array.from(latestGPSData.values());
  res.json({
    success: true,
    count: data.length,
    data: data
  });
});

// Get GPS data by device ID
app.get('/api/gps/device/:deviceId', (req, res) => {
  const { deviceId } = req.params;
  const data = latestGPSData.get(deviceId);
  
  if (data) {
    res.json({
      success: true,
      data: data
    });
  } else {
    res.status(404).json({
      success: false,
      message: 'Device not found'
    });
  }
});

// Get GPS history (optional: dengan limit dan pagination)
app.get('/api/gps/history', (req, res) => {
  const { deviceId, limit = 100, offset = 0 } = req.query;
  
  let history = gpsHistory;
  
  if (deviceId) {
    history = history.filter(record => record.deviceId === deviceId);
  }
  
  const paginatedHistory = history
    .slice(-parseInt(limit))
    .slice(parseInt(offset));
  
  res.json({
    success: true,
    count: paginatedHistory.length,
    data: paginatedHistory.reverse() // Most recent first
  });
});

// Publish GPS data (for testing purposes)
app.post('/api/gps/publish', (req, res) => {
  try {
    const gpsData = req.body;
    
    // Validate required fields
    if (!gpsData.deviceId || !gpsData.latitude || !gpsData.longitude) {
      return res.status(400).json({
        success: false,
        message: 'Missing required fields: deviceId, latitude, longitude'
      });
    }
    
    // Publish to MQTT broker
    const message = JSON.stringify(gpsData);
    mqttClient.publish(MQTT_TOPIC, message, (err) => {
      if (err) {
        console.error('Failed to publish MQTT message:', err);
        return res.status(500).json({
          success: false,
          message: 'Failed to publish to MQTT broker'
        });
      }
      
      console.log('Published GPS data via API:', gpsData);
      res.json({
        success: true,
        message: 'GPS data published successfully',
        data: gpsData
      });
    });
  } catch (error) {
    console.error('Error publishing GPS data:', error);
    res.status(500).json({
      success: false,
      message: 'Internal server error'
    });
  }
});

// Get statistics
app.get('/api/gps/stats', (req, res) => {
  const deviceCount = latestGPSData.size;
  const totalRecords = gpsHistory.length;
  
  res.json({
    success: true,
    data: {
      activeDevices: deviceCount,
      totalRecords: totalRecords,
      uptime: process.uptime()
    }
  });
});

// Start server
const PORT = process.env.PORT || 3000;
server.listen(PORT, () => {
  console.log(`Backend API running on port ${PORT}`);
  console.log(`MQTT Broker: ${MQTT_BROKER_URL}`);
  console.log(`MQTT Topic: ${MQTT_TOPIC}`);
});

// Graceful shutdown
process.on('SIGTERM', () => {
  console.log('SIGTERM signal received: closing HTTP server');
  server.close(() => {
    console.log('HTTP server closed');
    mqttClient.end();
    process.exit(0);
  });
});