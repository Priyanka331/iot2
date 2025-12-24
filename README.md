
# 🔐 ESP32 Door Lock System with Keypad, LCD, and Servo

This project implements a secure door lock mechanism using an ESP32 microcontroller, a 4x4 keypad for password input, a 16x2 I2C LCD for user feedback, and a servo motor to physically lock/unlock the door. The system verifies a preset password and unlocks the door for a limited time when the correct code is entered.


## 📦 Features

- 🔢 4-digit password input via keypad  
- 📟 Real-time status display on LCD  
- 🔄 Automatic door re-lock after timeout  
- 🔧 Servo motor control for physical locking  
- ❌ Incorrect password feedback  
- 🔁 Password reset with `#` key

## 🧰 Hardware Components

| Component         | Quantity | Description                          |
|------------------|----------|--------------------------------------|
| ESP32 Dev Board   | 1        | Microcontroller                      |
| 4x4 Keypad        | 1        | For password input                   |
| 16x2 I2C LCD      | 1        | For displaying status messages       |
| Servo Motor       | 1        | Controls door lock mechanism         |
| Jumper Wires      | —        | For connections                      |
| Breadboard        | Optional | For prototyping                      |


## 🔌 Pin Configuration

| Peripheral | ESP32 GPIO Pins |
|-----------|------------------|
| Servo     | GPIO 15          |
| Keypad Rows | GPIO 23, 19, 18, 5 |
| Keypad Columns | GPIO 17, 16, 4, 2 |
| LCD (I2C) | SDA/SCL via I2C (default address `0x27`) |


## 🧠 How It Works

1. **Startup**: LCD displays welcome message and system status.
2. **Password Entry**: User enters a 4-digit password using the keypad.
3. **Validation**:
   - Press `*` to submit.
   - If correct (`1234`), the servo unlocks the door for 5 seconds.
   - If incorrect, LCD shows an error message.
4. **Reset**: Press `#` to clear input and try again.
5. **Auto Lock**: After 5 seconds, the door re-locks automatically.


## 🛠️ Setup Instructions

1. Connect all components as per the pin configuration.
2. Upload the code to your ESP32 using Arduino IDE or Wokwi.
3. Open Serial Monitor at 115200 baud for debugging.
4. Enter `1234` followed by `*` to unlock the door.


## 🧪 Simulation

You can simulate this project using [Wokwi](https://wokwi.com/) with virtual components:
- ESP32
- Keypad
- LCD
- Servo


## 🧾 Libraries Used

- `ESP32Servo` – for servo control  
- `LiquidCrystal_I2C` – for LCD display  
- `Keypad` – for keypad input  
- `Password` – for password handling


## 🚀 Future Enhancements

- EEPROM-based password storage  
- Admin mode for password change  
- Buzzer for incorrect attempts  
- Wi-Fi integration for remote access
