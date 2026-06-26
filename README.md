# SSS Tactile Feedback System (ESP32)

## Project Overview
This repository contains the firmware for a wireless vibrotactile feedback module designed specifically for patients with Sensitive Skin Syndrome (SSS). The system utilizes an ESP32 microcontroller to deliver precise, hardware-level Pulse-Width Modulated (PWM) signals to a Linear Resonant Actuator (LRA), avoiding the sudden mechanical shear stress that triggers allodynia.

## Features
* **BLE Integration:** Fully controllable via Bluetooth Low Energy (BLE) using the nRF Connect mobile application.
* **Hardware PWM (LEDC):** Utilizes the ESP32's native LEDC peripheral for smooth "fade-in" and "fade-out" vibration envelopes.
* **Pre-programmed Tactile Patterns:**
  * `1` - Heartbeat (Dynamic pacing)
  * `2` - Alert Bursts (Rapid, distinct pulses)
  * `3` - Smooth Wave (Gentle, rolling vibration for maximum comfort)

## Hardware Architecture
* **Microcontroller:** ESP32 (32-bit, built-in BLE/Wi-Fi)
* **Actuator:** LRA (Linear Resonant Actuator)
* **Switching:** PN2222 NPN Transistor (Low-side switching topology)
* **Power:** 5V DC via Micro USB for stable amplitude consistency.

## Usage Instructions
1. Flash the `.ino` firmware to the ESP32 via the Arduino IDE.
2. Open a BLE scanner (e.g., nRF Connect) on your smartphone.
3. Connect to the device named **"SSS_Tactile_Module"**.
4. Send numerical values (`1`, `2`, or `3`) to the custom characteristic to trigger the respective tactile pattern.
