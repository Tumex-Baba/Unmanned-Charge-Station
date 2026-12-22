# Firmware (ESP32)

This folder is reserved for the ESP32 firmware that controls the 2-bay charging station.

Expected contents (to be added by the team):

- Arduino sketch or PlatformIO / ESP-IDF project
- PIN authentication logic (local keypad + cloud / USSD integration)
- Relay and lock drivers (GPIO 26, 25, 33, 32)
- ZMCT103C current sensing on ADC pins 34 & 35
- I²C LCD and buzzer feedback
- Wi-Fi / backend communication used by https://iotcharging.vercel.app/

Until the source is committed, refer to the pin map in the root README and in `hardware/kicad/README.md`.
