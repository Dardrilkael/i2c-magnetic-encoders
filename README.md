# ESP32 Dual Magnetic Encoder Reader (MT6701 + AS5600)

This example reads absolute angular position from two magnetic encoders — the **MT6701** (14-bit) and **AS5600** (12-bit) — using the ESP32 with a secondary I2C bus (`Wire2`).

Both sensors share the same I2C bus lines.

---

## 🔌 Wiring (ESP32)

| Encoder | Pin | ESP32 Pin |
|--------|-----|-----------|
| BOTH   | SDA | 14        |
| BOTH   | SCL | 26        |
| BOTH   | VCC | 3V3       |
| BOTH   | GND | GND       |

---

## 📡 I2C Addresses

| Device  | Address |
|---------|---------|
| MT6701  | `0x06`  |
| AS5600  | `0x36`  |

---

## 📦 What the Code Does

- Initializes `Wire2` on custom I2C pins (GPIO 14 SDA, GPIO 26 SCL)
- Reads raw angle values from:
  - MT6701 (14-bit resolution → 0–16383)
  - AS5600 (12-bit resolution → 0–4095)
- Converts raw counts to **degrees (0–360°)**
- Prints angles over Serial (115200 baud)

---

## ▶️ Running

1. Copy the `.ino` file into Arduino IDE
2. Select ESP32 board
3. Upload
4. Open Serial Monitor at **115200 baud**

Expected example output:
