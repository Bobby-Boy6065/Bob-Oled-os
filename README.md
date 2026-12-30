
# 🤖 BOB BOT

### A Mini Arduino-Powered Robot, Gaming Console & OLED Desktop Companion

BOB BOT is a small DIY robot built around an Arduino Nano and a 0.96-inch OLED display. It features animated robot eyes, mini-games, a DOOM-inspired 3D game, and an interactive menu system.

The goal of BOB BOT is to combine a little robot companion and a mini gaming console into one compact device.

---

## ✨ Features

- 🤖 **Robot Eyes** – Animated eyes with blinking, expressions, and automatic movements.
- 🔫 **DOOM** – A mini 3D raycasting shooter.
- 🎮 **Geometry Dash** – Jump over obstacles in a mini platform game.
- 🦖 **Chrome Dino** – A playable version of the classic dinosaur runner.
- 📋 **Main Menu** – Navigate between applications.
- ℹ️ **About BOB** – Information about the robot.
- 🎛️ **Controls Menu** – Displays the button controls.
- 💾 **Arduino Nano** – Runs directly on the microcontroller.
- 🖥️ **OLED Display** – Compact 128×64 graphics display.

---

## 🧰 Hardware

| Component | Description |
|---|---|
| Arduino Nano | Main controller |
| 0.96-inch OLED | 128×64 I2C display |
| 5 Push Buttons | User controls |
| Breadboard | Prototyping |
| Jumper Wires | Connections |
| USB Cable | Programming and power |

---

## 🔌 Wiring

### OLED Display

| OLED Pin | Arduino Nano |
|---|---|
| GND | GND |
| VCC | 5V* |
| SDA | A4 |
| SCL | A5 |

*Use the voltage supported by your OLED module.*

### Buttons

All buttons connect between the Arduino pin and GND.

| Button | Arduino Pin |
|---|---|
| Up | D2 |
| Fire / Select | D3 |
| Down | D4 |
| Left | D5 |
| Right | D6 |

The project uses Arduino's internal `INPUT_PULLUP` resistors.

**No joystick is required.**

---

## 🎮 Controls

| Button | Action |
|---|---|
| UP (D2) | Navigate up / Jump / Happy eyes |
| FIRE (D3) | Select / Exit |
| DOWN (D4) | Navigate down / Jump / Sleepy eyes |
| LEFT (D5) | Turn left in DOOM |
| RIGHT (D6) | Turn right in DOOM |

---

## 💻 Software Requirements

- Arduino IDE
- Arduino Nano
- Adafruit GFX Library
- Adafruit SSD1306 Library
- Wire Library (included with Arduino IDE)

### Installing the Libraries

1. Open Arduino IDE.
2. Go to **Sketch → Include Library → Manage Libraries**.
3. Search for `Adafruit SSD1306`.
4. Install it.
5. Search for `Adafruit GFX Library`.
6. Install it.

---

## 🚀 Installation

1. Download or clone this repository.
2. Open the BOB BOT `.ino` file in Arduino IDE.
3. Connect your Arduino Nano through USB.
4. Select **Arduino Nano** under Tools → Board.
5. Select the correct COM port.
6. Upload the sketch.
7. Power on BOB BOT and enjoy!

---

## 📁 Project Structure

```text
BOB-BOT/
│
├── BOB_BOT.ino
├── README.md
└── LICENSE
```

---

## 🛠️ Development

BOB BOT is an ongoing DIY electronics project.

Future improvements may include:

- More mini-games
- Improved DOOM graphics
- Better robot eye animations
- Custom boot animation
- More interactive applications
- Improved menu animations
- Additional sound effects

---

## 📸 Screenshots

Add pictures or videos of your BOB BOT here!

```text
![BOB BOT](images/bob-bot.jpg)
```

---

## 👨‍💻 Credits

**Project:** BOB BOT  
**Platform:** Arduino Nano  
**Display:** SSD1306 OLED 128×64  
**Programming Language:** C++ / Arduino

Created as a DIY robotics and gaming project.

---

## 📜 License

This project is open-source. You may use, modify, and improve it under the terms of the license included in this repository.

![Project](https://github.com/Bobby-Boy6065/Bob-Oled-os/blob/main/Images/IMG_0444.png)
