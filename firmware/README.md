# ESP32 Firmware

Main sketch: `main.ino`

Pin definitions, OTP flow, current sensing, energy billing and Firebase integration are implemented here.

Optional companion headers (not in this repo – keep secrets private):
- `station_core.h` – Firebase helpers
- `secrets.h` – Firebase API keys / auth

Without those headers the firmware compiles in LIMITED MODE (no cloud).
