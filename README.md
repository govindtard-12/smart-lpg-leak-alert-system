# 🔥 Smart LPG Leak Alert System

An Arduino-based embedded safety system that detects LPG gas leaks in real time and alerts the user both **locally** (buzzer + LCD) and **remotely** (SMS via GSM), helping prevent fire hazards, explosions, and accidents in homes, kitchens, and gas storage areas.

> Built as part of Seminar 2, B.Tech ECE, Central University of Rajasthan, Ajmer (May 2025)
> **Author:** Govind Tard (2022BTECE005) | **Guide:** Dr. Milan Sasmal

---

## 📋 Overview

The system continuously monitors ambient gas concentration using an **MQ-135 gas sensor**. When LPG levels cross a safety threshold, the **Arduino UNO**:

1. 🔔 Sounds a **buzzer** for an immediate local alarm
2. 📟 Displays a warning message on a **16x2 I2C LCD**
3. 📱 Sends an **SMS alert** to a predefined mobile number via a **SIM800L GSM module**

This multi-layered alert mechanism ensures the user is informed instantly — whether they're in the room or away from home.

---

## 🧰 Components Used

| Component | Purpose |
|---|---|
| Arduino UNO | Main microcontroller |
| MQ-135 Gas Sensor | Detects LPG and other gases |
| SIM800L GSM Module | Sends SMS alerts |
| 16x2 LCD + I2C Module | Displays real-time gas levels / status |
| Buzzer | Local audible alarm |
| 1N4007 Diode | Voltage drop protection for GSM VCC |
| Resistors (10kΩ, 20kΩ) | Voltage divider for GSM RX pin |
| Breadboard, Jumper Wires | Prototyping |
| SIM Card | Enables GSM SMS functionality |
| 5V / 12V Power Supply | Powers the circuit |

---

## ⚙️ Circuit Diagram

![Circuit Schematic](images/circuit_page.png)

![Assembled Circuit](images/assembled_page.png)

**Key wiring notes:**
- MQ-135 analog output → Arduino `A0`
- LCD (I2C) → SDA (`A4`), SCL (`A5`)
- Buzzer → Arduino `D8`
- GSM module (SIM800L) → SoftwareSerial on `D9` (RX), `D10` (TX)
- A **1N4007 diode** drops the Arduino's 5V to ~4.3V for safe GSM power delivery
- A **10kΩ/20kΩ resistor voltage divider** steps down the Arduino's 5V TX signal to 3.3V for the GSM RX pin

---

## 💻 How It Works

1. Arduino continuously reads the MQ-135 sensor value on `A0`.
2. The LCD displays the live gas concentration reading.
3. If the reading exceeds the threshold (`gasThreshold = 300`, tune based on calibration):
   - Buzzer turns ON
   - LCD shows **"Gas Level High! / SMS Sent"**
   - GSM module sends an SMS via AT commands to a predefined number
4. If gas levels are normal, the system shows **"Gas Level Normal"** and keeps monitoring.

See [`smart_lpg_leak_alert.ino`](smart_lpg_leak_alert.ino) for the full source code.

> ⚠️ **Note:** Replace the placeholder phone number `+91XXXXXXXXXX` in the `SendMessage()` function with your actual number before uploading. The threshold value should be calibrated against your specific MQ-135 sensor and environment.

---

## 🏠 Applications

- Home kitchens
- LPG storage/refill stations
- School and college laboratories
- LPG-powered vehicles
- Hospitals and medical facilities

## ✅ Advantages

- Early, real-time gas leak detection
- Dual alert mechanism (local + remote)
- Low-cost, widely available components
- Easy to customize/extend (e.g., add flame or temperature sensors)
- Compact, energy-efficient design

---

## 🔌 Getting Started

1. Install the required Arduino libraries:
   - `LiquidCrystal_I2C`
   - `SoftwareSerial` (built-in)
2. Wire the circuit as shown in the schematic above.
3. Open `smart_lpg_leak_alert.ino` in the Arduino IDE.
4. Update the mobile number inside `SendMessage()`.
5. Upload to your Arduino UNO and power the circuit.

---

## 📚 References

- Arduino UNO Official Documentation — Arduino
- MQ-135 Gas Sensor Datasheet — Hanwei Electronics Co., Ltd.
- SIM800 Series Hardware Design — SIMCom Wireless Solutions
- Arduino Project Hub — I2C LCD with Arduino
- Dhanashree, R., & Waghmare, M. (2018). *LPG Gas Leakage Detection and Alert System using Arduino*, IJSRST, Vol. 4, Issue 8.

---

## 📄 Full Project Report

The complete seminar report (with detailed component explanations, circuit theory, and conclusion) is available in this repo: [`Smart_LPG_Leak_Alert_System_Report.pdf`](Smart_LPG_Leak_Alert_System_Report.pdf)
