# ⌚ Tap-Based Smart Health Care Communication Device

## 📌 Overview

The **Tap-Based Smart Health Care Communication Device** is a wearable IoT system that enables users (e.g., patients) to communicate needs using simple tap gestures. It integrates **tap detection**, **heart-rate monitoring (MAX30102)**, and **real-time alerting via Telegram and Twilio (SMS/Call)**.

The system executes actions in a **deterministic, sequential workflow**, ensuring reliable and ordered notifications during normal and emergency scenarios.

---

## 🚀 Features

* Multi-tap gesture recognition (1/2/3 taps)
* Real-time alerts via Telegram 🤖
* SMS & Call alerts via Twilio 📞
* **Ordered (sequential) alert execution**
* Heart-rate monitoring using MAX30102 ❤️
* LCD display for live feedback 📟
* Displays tap count and system status
* Audio/voice alert support 🔊
* Buzzer and LED indicators
* WiFi connectivity (ESP32/ESP8266)

---

## 🛠️ Tech Stack

* **Language:** C++
* **MCU:** ESP32 / ESP8266
* **Sensors/Modules:**

  * MAX30102 (Heart-rate / SpO₂ capable)
  * I2C LCD Display
* **Libraries:**

  * WiFi / WiFiClientSecure
  * UniversalTelegramBot
  * WebServer
  * Base64

---

## 📂 Project Structure

```id="y2s8a1"
Tap.cpp    # Main firmware
```

---

## ⚙️ Setup Instructions

### 1) Clone

```id="k1m4c7"
git clone https://github.com/your-username/TAP-Project.git
cd TAP-Project
```

### 2) Configure Credentials

Edit `Tap.cpp`:

```cpp id="x8p3q2"
const char* ssid = "YOUR_WIFI";
const char* password = "YOUR_PASSWORD";

#define BOT_TOKEN "YOUR_BOT_TOKEN"
#define CHAT_ID "YOUR_CHAT_ID"

String accountSid = "YOUR_TWILIO_SID";
String authToken = "YOUR_TWILIO_AUTH_TOKEN";
String fromNumber = "YOUR_TWILIO_NUMBER";
String toNumber = "YOUR_PHONE_NUMBER";
```

---

## ▶️ System Operation

1. Connects to WiFi
2. Continuously monitors:

   * Tap input (within a time window)
   * Heart rate via MAX30102
3. Updates LCD with:

   * Tap count
   * Selected request
   * Heart-rate data
4. Triggers alert workflow based on tap count

---

## 🔄 Alert Workflow & Message Pattern

### 📲 User Prompt

```id="a7d2n9"
Choose request:
1 tap → Water
2 taps → Bathroom
3 taps → Assistance
```

### 🎯 Tap Mapping

| Taps | Action                  |
| ---- | ----------------------- |
| 1    | 💧 Water Request        |
| 2    | 🚻 Bathroom Request     |
| 3    | 🚨 Emergency Assistance |

### ⚠️ Validation

* No taps in window → ❌ "No valid request received"
* System re-prompts

### 🚨 Emergency Sequence (3 taps)

1. 🚨 Send Telegram alert
2. 🔊 Send voice/audio
3. 📞 Place call via Twilio
4. ✅ Confirm: "Emergency call placed successfully"

### 💬 Example Messages

* 💧 `Request: Water needed`
* 🚨 `EMERGENCY! Immediate help needed!`
* ⚠️ `No valid request received`
* 📞 `Emergency call being placed...`

---

## ❤️ Health Monitoring (MAX30102)

* Real-time heart-rate measurement
* Extendable to SpO₂
* Suitable for patient monitoring use-cases

---

## 📟 LCD Display

Acts as a simple UI:

* Shows tap count in real time
* Displays selected request
* Shows system status and heart rate

---

## 🔌 Hardware Connections

| Component    | Interface / Pin |
| ------------ | --------------- |
| Touch Sensor | GPIO 4          |
| Buzzer       | GPIO 26         |
| LED          | GPIO 25         |
| MAX30102     | I2C (SDA/SCL)   |
| LCD Display  | I2C (SDA/SCL)   |

---

## 📸 Demo

### TELEGRAM ALERT
![Telegram Screenshot](images/telegram.png)

### HARDWARE COMPONENTS
![Modules](images/Modules.png)

### AI DEMO VEDIO
![Demo](images/Demo.mp4)
---

## ⚠️ Security Note

Never commit real credentials:

* WiFi password
* API tokens
* Phone numbers

Use placeholders before pushing.

---

## 📈 Future Work

* Mobile companion app
* Cloud dashboard (health + alerts)
* Multi-recipient alerts
* Continuous health anomaly detection
* Power optimization for wearable usage

---

## 👨‍💻 Author

**Your Name**
GitHub: https://github.com/your-username
