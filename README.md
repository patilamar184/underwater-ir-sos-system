# Underwater IR SOS Communication System

An Arduino-based optical communication system designed to transmit emergency SOS alerts underwater using modulated infrared (IR) signals and real-time OLED feedback.

## Overview

Radio frequency (RF) signals like Wi-Fi and Bluetooth attenuate rapidly underwater. This project uses 38kHz modulated infrared light encoded with the **NEC protocol** to transmit three distinct distress signals between a diver-held **Transmitter** unit and a **Receiver** unit. Both units feature 0.96" SSD1306 I2C OLED displays for live status updates.

## Repository Structure

```text
underwater-ir-sos-system/
├── README.md
├── .gitignore
├── transmitter/
│   └── transmitter.ino    # Diver unit: 3 SOS pushbuttons, IR LED, and status OLED
└── receiver/
    └── receiver.ino       # Base/Buddy unit: IR receiver module and alert OLED
```

## Hardware Components

### Transmitter Unit
* 1x Arduino Uno / Nano
* 1x 0.96" SSD1306 I2C OLED Display (128x64)
* 1x High-power IR LED (940nm) + current-limiting resistor (or NPN transistor driver)
* 3x Tactile Pushbuttons

### Receiver Unit
* 1x Arduino Uno / Nano
* 1x 0.96" SSD1306 I2C OLED Display (128x64)
* 1x IR Receiver Module (e.g., TSOP38238 / VS1838B)

## Pinout & Wiring

### Transmitter Wiring

| Component | Pin on Component | Arduino Pin | Notes |
| :--- | :--- | :--- | :--- |
| **IR LED** | Anode (+) | `D3` | Use a resistor / transistor driver |
| **Button 1 (Help)** | Signal | `D5` | Internal `INPUT_PULLUP` enabled |
| **Button 2 (Medical)** | Signal | `D6` | Internal `INPUT_PULLUP` enabled |
| **Button 3 (Emergency)**| Signal | `D7` | Internal `INPUT_PULLUP` enabled |
| **OLED Display** | SDA / SCL | `A4` / `A5` | Standard I2C pins (Uno/Nano) |

### Receiver Wiring

| Component | Pin on Component | Arduino Pin | Notes |
| :--- | :--- | :--- | :--- |
| **IR Receiver** | OUT / Signal | `D2` | Connect VCC to 5V, GND to GND |
| **OLED Display** | SDA / SCL | `A4` / `A5` | Standard I2C pins (Uno/Nano) |

## Communication Protocol

Both boards communicate over the **NEC IR protocol** using device address `0x00`:

| Button | NEC Address | NEC Command | Transmitter Display | Receiver Alert |
| :--- | :--- | :--- | :--- | :--- |
| **Button 1** | `0x00` | `0x10` | `SOS 1: Sending HELP...` | `SOS 1 RECEIVED! HELP NEEDED` |
| **Button 2** | `0x00` | `0x20` | `SOS 2: Sending MEDICAL...` | `SOS 2 RECEIVED! MEDICAL HELP` |
| **Button 3** | `0x00` | `0x30` | `SOS 3: Sending EMERGENCY...` | `SOS 3 RECEIVED! EMERGENCY` |

## Setup & Installation

1. **Clone the repository:**
   ```bash
   git clone https://github.com<your-username>/underwater-ir-sos-system.git
   ```
2. **Install required libraries** in the Arduino IDE (`Sketch` -> `Include Library` -> `Manage Libraries...`):
   * **U8g2** by *oliver*
   * **IRremote** by *Armin Joachimsmeyer*
3. **Upload the sketches:**
   * Open `transmitter/transmitter.ino` and upload it to the transmitter Arduino.
   * Open `receiver/receiver.ino` and upload it to the receiver Arduino.
4. **Monitor (Optional):** Open the Serial Monitor at `9600` baud on either board to view debug logs.

## Future Improvements
* Add an active buzzer or vibration motor on the receiver for non-visual alerts.
* Switch to a high-power blue-green LED (450–520nm) modulated at 38kHz for longer underwater range.
* Add automatic screen timeout reset on the receiver.
