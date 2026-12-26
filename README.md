# Arduino & ESP32 Projects

A collection of hands-on **Arduino**, **ESP32**, **FreeRTOS**, **LoRa**, **robotics**, and **sensor-interfacing** projects developed in **Arduino IDE** and **Wokwi Simulator** by **Giritharan R. (`@gt-jack`)**.

## Featured Projects

### 1. [Offline Disaster Communication (LoRa)](OFFLINE_DISASTER_COMMUNICATION) *(Group College Project)*
- Two-way off-grid emergency messaging using dual **ESP32** nodes, **RA-02 / SX1278 LoRa (`433 MHz`)**, and calibrated **ILI9341 `320×240` TFT + XPT2046 touchscreens**.
- Patient node (`patient.ino`) supports one-tap **EMERGENCY**, **NEED FOOD**, **SAFE**, and custom on-screen keyboard messaging.
- Caregiver / rescue node (`caregiver.ino`) features a color-coded alert dashboard, alert counter, live **RSSI**, and quick replies (**HELP COMING**, **RECEIVED**, **WAIT**, Custom Reply).
- **Hardware Note**: Custom PCB design was completed in **KiCad**; the home PCB fabrication attempt failed, so the working demo runs on wired hardware.
- **LinkedIn**: [View Post](https://lnkd.in/p/diaUEsy9)

### 2. [RTOS Health Monitoring System](rtos_health_monitoring) *(Group College Project)*
- Multitasking **ESP32 + FreeRTOS** system running **3 concurrent tasks**:
  - `sensorTask` (`1000 ms`) — DHT11 room temp/humidity, body temperature, and pulse sensor
  - `displayTask` (`2000 ms`) — Live readout on a `0.96″` **SSD1306 I2C OLED (`128×64`)**
  - `voiceTask` (`50 ms`) — Offline **VC02 voice recognition module** (`UART2`, `GPIO 16/17`) controlling light, fan, and emergency buzzer relays
- **Team Members**: Giritharan R, Gokul S, Bharani Dharan, Guruprasath G
- **Hardware**: Assembled and soldered on a **Zero PCB (perfboard)**.
- **LinkedIn**: [View Post](https://lnkd.in/p/dHGM2Dix)

### 3. [Obstacle Avoiding Robot](OBSTACLE_AVOIDING)
- **ESP32** autonomous robot with an **HC-SR04** ultrasonic sensor (`TRIG 32`, `ECHO 34`) mounted on a scanning servo (`GPIO 18`).
- Stops when an obstacle is within `20 cm`, scans `150°` left and `30°` right, and steers toward the clearer path using **LEDC PWM** motor control (`ENA 25`, `ENB 33`).

### 4. [Line Follower Robot](LINE_FOLLOWER)
- **ESP32** autonomous line-following robot with dual IR sensors (`GPIO 34`, `35`) and **ESP32 Core 3.x `ledcAttach` PWM** speed control (`ENA 25`, `ENB 33`).
- **LinkedIn**: [View Post](https://lnkd.in/p/dHNEvBVU)

### 5. [Bluetooth RC Car (`GT-RC`)](BLUETOOTH_RC)
- Smartphone-controlled **ESP32** RC car using `BluetoothSerial` (`"GT-RC"`) with single-character commands (`F` / `G` / `L` / `R` / `S`) driving dual DC motors (`GPIO 12, 14, 27, 26`).
- **LinkedIn**: [View Post](https://lnkd.in/p/dAau8m4P)

## Other Modules & Test Sketches

This repository also includes standalone tests and mini-builds: `1_7segment`, `AUTOMATED_STREET_LIGHT`, `BLE_EMBD_FRIDAY`, `BLYNK_IOT_TEST`, `BPM_CHECKING`, `DF_PLAYER_TEST`, `DHT11_test`, `FRIDAY_SMART_HOME`, `JARVIS_LED_ON_OFF`, `JARVIS_RELAYLIGHT_ON_OFF`, `LCD_I2C`, `LED_BLINK`, `ORIENTATION_CHECKING`, `PIR_DF_PLAYER`, `PULSE_CHECKING`, `REED_LIGHT`, `RELAY_ON_OFF`, `RTC`, `SERVO_TEST`, `SOUND_SENSOR_TEST`, `STREETLIGHT`, `ULTRASONIC_SENSOR_DISTANCE_MEASURING`, `esp32-wifi_test`, and `temp_threshold`.

## Tools & Platforms

- **Arduino IDE** & **ESP32 Arduino Core**
- **Wokwi Simulator**
- **KiCad** (PCB Design)
- **Zero PCB (Perfboard)** soldering & bench debugging

## Author

- **Giritharan R.** (`@gt-jack`)