# 🏠 Smart 4-Channel Home Automation System

![Arduino](https://img.shields.io/badge/Arduino-Uno-blue)
![Bluetooth](https://img.shields.io/badge/Bluetooth-HC--05-0082FC)
![Android](https://img.shields.io/badge/Android-APK-3DDC84)
![Language](https://img.shields.io/badge/Language-C++-00599C)
![License](https://img.shields.io/badge/License-MIT-green)

> A **professional-grade 4-channel Home Automation System** built using **Arduino Uno**, **HC-05 Bluetooth Module**, and a **custom Android Bluetooth application (APK)**.

The system allows users to control electrical appliances in **two different ways**:

- 📱 Android Bluetooth App (APK)
- 🔘 Manual Push Buttons / Wall Switches

Both control methods remain perfectly synchronized, allowing appliances to be controlled from the mobile application or manually without any conflicts.

Designed with a **100% Non-Blocking Architecture**, **EEPROM Memory**, **Watchdog Protection**, **Safe Startup**, and **Production-Grade Programming Practices**.

---

# 📱 Project Demo

> **Add your screenshots here**

| Android App | Hardware |
|-------------|----------|
| ![](images/app.png) | ![](images/hardware.jpg) |

---

# ✨ Features

## 📱 Android Bluetooth Application

- Custom Android APK
- Easy-to-use User Interface
- One-Tap Relay Control
- Connect directly to HC-05
- No Internet Required
- Fast Bluetooth Communication

---

## 🔵 Bluetooth Control

Supports commands like:

```
1ON
1OFF
1TOGGLE

2ON
2OFF

3ON
3OFF

4ON
4OFF

ALLON
ALLOFF

STATUS
PING
HELP
```

---

## 🔘 Manual Push Button Control

Each relay can also be controlled using physical buttons.

Features:

- Manual Switching
- Software Debouncing
- Instant Response
- Reliable Operation

---

## 🔄 Synchronized Controls

The biggest advantage of this project is synchronization.

Whether you control appliances using:

- Mobile App
- Manual Button

The relay state remains synchronized.

Example:

- Turn ON using App
- Turn OFF using Button

Everything stays updated internally.

---

## ⚡ 4 Relay Channels

Supports controlling

- Lights
- Fans
- Sockets
- Pumps
- Other AC Loads

---

## 💾 EEPROM Memory

Relay states are automatically saved.

After power failure,

the system restores the previous ON/OFF states automatically.

---

## 🚀 Safe Boot

During startup

- No relay flickering
- No accidental switching
- Safe initialization

---

## ⚡ Staggered Startup

Instead of turning every relay ON simultaneously,

saved relay states are restored one by one.

Advantages

- Reduces inrush current
- Prevents voltage drop
- Protects power supply

---

## ❤️ Heartbeat LED

Built-in LED continuously blinks to indicate

- Arduino is alive
- Main loop is running
- Firmware hasn't frozen

---

## 🛡️ Watchdog Protection

If firmware ever hangs,

the Watchdog automatically resets the controller.

Perfect for

- Long-term installations
- Industrial systems
- 24×7 operation

---

## ⏱ 100% Non-Blocking Code

The entire firmware is written using

```
millis()
```

No

```
delay()
```

Advantages

- Faster response
- Smooth multitasking
- Expandable
- Professional embedded software

---

## 🔒 Emergency Shutdown

Hold **any push button**

for **1.5 seconds**

↓

All relays immediately turn OFF.

Useful during emergencies.

---

# 🛠 Hardware Used

| Component | Quantity |
|------------|---------:|
| Arduino Uno | 1 |
| HC-05 Bluetooth Module | 1 |
| 4 Channel Relay Module | 1 |
| Push Buttons | 4 |
| LEDs | 4 |
| 220Ω Resistors | 4 |
| 1k + 2k Voltage Divider | 1 |
| Jumper Wires | As Required |
| 5V Power Supply | 1 |

---

# 🔌 Wiring

## HC-05

| HC-05 | Arduino UNO |
|---------|-------------|
| VCC | 5V |
| GND | GND |
| TX | D0 |
| RX | D1 (via Voltage Divider) |

---

## Relay Module

| Relay | Arduino |
|--------|----------|
| IN1 | D6 |
| IN2 | D7 |
| IN3 | D8 |
| IN4 | D9 |

> Active LOW Relay Module

---

## Manual Buttons

| Button | Arduino |
|----------|----------|
| Button 1 | D2 |
| Button 2 | D3 |
| Button 3 | D4 |
| Button 4 | D5 |

Using Internal Pull-Up.

---

## LEDs

| LED | Arduino |
|------|----------|
| LED1 | A0 |
| LED2 | A1 |
| LED3 | A2 |
| LED4 | A3 |

---

## Heartbeat LED

```
Arduino Pin 13
```

---

# 📱 Android Application

The project includes a custom Android Bluetooth application.

## Features

- Scan Bluetooth Devices
- Connect to HC-05
- ON/OFF Individual Relays
- Toggle Relays
- ALL ON
- ALL OFF
- View Relay Status
- Easy Interface
- Fast Response
- Offline Operation

---

# 📡 Communication Flow

```
Android APK
      │
 Bluetooth
      │
    HC-05
      │
 Arduino UNO
      │
Relay Module
      │
Electrical Appliances
```

---

# 📖 Bluetooth Commands

| Command | Action |
|----------|---------|
| 1ON | Relay 1 ON |
| 1OFF | Relay 1 OFF |
| 1TOGGLE | Toggle Relay 1 |
| 2ON | Relay 2 ON |
| 2OFF | Relay 2 OFF |
| 3ON | Relay 3 ON |
| 3OFF | Relay 3 OFF |
| 4ON | Relay 4 ON |
| 4OFF | Relay 4 OFF |
| ALLON | Turn ON All |
| ALLOFF | Turn OFF All |
| STATUS | Display Relay Status |
| PING | Check Connection |
| HELP | List Commands |

---

# 📂 Project Structure

```
4-Channel-Home-Automation
│
├── Arduino_Code/
│   └── HomeAutomation.ino
│
├── Android_APK/
│   └── HomeAutomation.apk
│
├── Circuit_Diagram/
│   └── wiring.png
│
├── Images/
│   ├── app.png
│   ├── hardware.jpg
│   └── circuit.png
│
├── README.md
│
└── LICENSE
```

---

# ⚙ Software Architecture

```
Setup()

│
├── Enable Watchdog
├── Initialize Pins
├── Read EEPROM
├── Safe Relay Initialization
└── Start Startup Timer

↓

Loop()

│
├── Handle Startup
├── Handle Buttons
├── Handle Bluetooth
├── Handle Heartbeat
└── Watchdog Reset
```

---

# 🚀 Future Improvements

- ESP32 Version
- WiFi Control
- MQTT Support
- Home Assistant
- Alexa Integration
- Google Home
- Blynk Dashboard
- Web Dashboard
- OTA Firmware Update
- Voice Commands
- Timer Scheduling
- Energy Monitoring
- Firebase Integration

---

# 📚 Technologies Used

- Arduino C++
- Embedded Systems
- HC-05 Bluetooth
- EEPROM
- AVR Watchdog
- millis() Programming
- Relay Control
- GPIO
- Bluetooth Communication

---

# 📷 Gallery

```
images/

├── app.png
├── hardware.jpg
├── relay.jpg
├── circuit.png
├── pcb.png
└── demo.gif
```

---

# 🎯 Applications

- Smart Home
- Home Automation
- Office Automation
- Laboratory Projects
- College Projects
- Embedded Systems Learning
- IoT Fundamentals
- Automation Prototypes

---

# ⭐ Why This Project?

Unlike basic Arduino relay projects, this project includes

✅ Custom Android Bluetooth Application

✅ Manual Push Button Control

✅ Synchronized Controls

✅ EEPROM Memory

✅ Safe Boot

✅ Watchdog Timer

✅ Emergency Shutdown

✅ Heartbeat Monitoring

✅ Debounce Handling

✅ Staggered Startup

✅ Production-Ready Code

✅ Expandable Architecture

✅ Beginner Friendly

---

# 🤝 Contributing

Contributions are welcome!

If you have ideas for improvements, bug fixes, or new features, feel free to:

- Fork this repository
- Create a new branch
- Commit your changes
- Open a Pull Request

---

# 📄 License

This project is licensed under the **MIT License**.

---

# 👨‍💻 Author

## **Surya Mani Bajpai**

**Electronics Engineer**

**Embedded Systems • IoT • Robotics • PCB Design**



🌐 GitHub: https://github.com/Surya-8948

---

## ⭐ If you like this project, don't forget to Star ⭐ the repository!
