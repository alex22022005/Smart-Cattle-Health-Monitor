# Smart Cattle Health Monitoring System 🐄📡

## Overview
This IoT-based system monitors the vital health parameters of cattle in real-time. It utilizes a Master-Slave architecture where an **Arduino** collects sensor data (Temperature, Heart Rate, and Fall Detection) and transmits it via Serial communication to an **ESP8266**, which syncs the data to the **Blynk IoT Cloud**.

The system is designed to trigger alerts if abnormalities (high temperature + fall detected + high pulse) are detected.

## 🚀 Features
- **Real-time Vitals Monitoring:** Tracks Body Temperature and Heart Rate (BPM).
- **Fall Detection:** Uses an MPU6050 accelerometer to detect if the cattle has fallen or is distressed.
- **Cloud Integration:** Syncs data to the Blynk Mobile App/Dashboard.
- **Critical Alerts:** Triggers a specific "Abnormal" event notification when health parameters exceed safe thresholds.

## 🛠️ Hardware Requirements
1. **Microcontrollers:**
   - Arduino Uno/Nano (Sensor Node)
   - ESP8266 NodeMCU (Wi-Fi Gateway)
2. **Sensors:**
   - **DS18B20** - Waterproof Temperature Sensor
   - **MPU6050** - Accelerometer/Gyroscope (for Fall Detection)
   - **Pulse Sensor** - Analog Heart Rate Sensor
3. **Connectivity:**
   - Jumper Wires
   - 4.7kΩ Resistor (for DS18B20 pull-up)

## 🔌 Pin Configuration & Wiring

### **1. Sensor Node (Arduino)**
| Component | Arduino Pin |
|-----------|-------------|
| DS18B20 (Temp) | Pin 5 |
| Pulse Sensor | A0 |
| MPU6050 (SDA) | A4 (or SDA) |
| MPU6050 (SCL) | A5 (or SCL) |
| **Serial Tx** | **To ESP8266 GPIO 13 (D7)** |
| **Serial Rx** | **To ESP8266 GPIO 15 (D8)** |

### **2. Wi-Fi Node (ESP8266)**
| Component | ESP8266 Pin |
|-----------|-------------|
| **SoftwareSerial RX** | GPIO 13 (D7) |
| **SoftwareSerial TX** | GPIO 15 (D8) |

*> **Note:** Ensure the GND of both the Arduino and ESP8266 are connected together for common ground communication.*

## 💻 Software & Libraries
You will need the Arduino IDE and the following libraries:

1. **Blynk** (`BlynkSimpleEsp8266`)
2. **DallasTemperature** & **OneWire** (For DS18B20)
3. **PulseSensorPlayground** (For Heart Rate)
4. **Wire** (For I2C communication)

## ☁️ Blynk Configuration
To visualize the data, set up a Template in Blynk with the following Datastreams:

| Datastream | Virtual Pin | Data Type | Min/Max |
|------------|-------------|-----------|---------|
| Temperature| V0          | Integer   | 0 - 100 |
| Fall Status| V1          | Integer   | 0 - 1   |
| Pulse Rate | V2          | Integer   | 0 - 200 |

**Events:**
- Create an event named `abnormal` for critical alerts.
