# System overview – Unmanned Smart Charging Station

## Architecture

- **2 charging bays** (sockets + electromagnetic locks)
- **Authentication:** 6-digit PIN via web application and USSD
- **Controller:** ESP32-based custom PCB (Rev 2.1)
- **Power:** 220 V AC mains → 12 V DC adapter (prototype; solar omitted for cost)
- **Sensing:** ZMCT103C current sensors per bay
- **Local UI:** Keypad, I²C LCD, buzzer
- **Cloud:** Web app at https://iotcharging.vercel.app/

## User flow

1. User requests a session / receives a PIN (web or USSD).
2. User enters PIN at the station keypad (or is authorised remotely).
3. Controller releases the bay lock and closes the AC relay for that bay.
4. Current sensor confirms load; session is monitored.
5. Session ends on timeout, user stop, or fault; lock re-engages and socket is de-energised.

## Hardware status (project memory)

Hardware ~80% complete on breadboard with ESP32, relays, ACS712 (later updated to ZMCT103C on the PCB), and multiplexer experiments. The KiCad design in this repo is the corrected production board matching the firmware pin map.
