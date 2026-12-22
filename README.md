# Unmanned Smart Charging Station (2-Bay Prototype)

**Authors:** Oluwatunmise Adegbuji & Joel  
**Project:** Unmanned Charge Station – student prototype  
**Web application:** https://iotcharging.vercel.app/  
**Hardware revision:** Controller PCB Rev 2.1 (2026-12-10)

---

## Overview

This repository contains the digital design resources for a **2-bay unmanned EV/device charging station**. Users authenticate with a **6-digit PIN** via a web app or USSD, after which the station unlocks the selected bay and energises the corresponding AC socket. Current sensing monitors load and supports session control.

The prototype is powered from a **220 V AC → 12 V DC** adapter (solar was omitted for cost reasons on this build). The controller is built around an **ESP32** with relays, current sensors, keypad, LCD, and buzzer.

### System behaviour (high level)

1. User obtains or enters a 6-digit PIN (web app or USSD).
2. On the station, PIN is entered on the keypad (or validated via the cloud).
3. On success, the bay lock solenoid is released and the AC socket is switched on via relay.
4. ZMCT103C current sensors measure load; session can be ended by timeout, user action, or fault.
5. Buzzer and LCD provide local feedback; status is also visible on the web app.

---

## Repository structure

```
├── README.md                 ← this file
├── hardware/
│   ├── kicad/                ← KiCad 8/9 project (schematic + PCB Rev 2.1)
│   └── gerbers/              ← Production Gerber + drill files + BOM notes
├── firmware/                 ← ESP32 firmware (placeholder – add source here)
├── mechanical/               ← 3D enclosure / mechanical CAD (placeholder)
└── docs/                     ← Additional documentation
```

---

## Hardware – Controller board (Rev 2.1)

| Item | Detail |
|------|--------|
| Board size | 150 × 100 mm, 2-layer FR4 |
| MCU | ESP32 DevKit V1 (30-pin DOIT style) |
| Current sensors | 2 × ZMCT103C AC current modules |
| Relays | 4 × SRD-12VDC-SL-C (or Songle equivalent) – 2 sockets + 2 locks |
| Power | 12 V input → buck → 5 V for logic; 12 V for relay coils |
| Local UI | I²C LCD (0x27), 4×3 keypad, buzzer |

### Authoritative GPIO map (matches firmware)

| Function | GPIO |
|----------|------|
| Socket 1 relay | 26 |
| Socket 2 relay | 25 |
| Lock / solenoid 1 | 33 |
| Lock / solenoid 2 | 32 |
| Buzzer | 27 |
| Current sensor 1 | 34 |
| Current sensor 2 | 35 |
| LCD SDA / SCL | 21 / 22 |
| Keypad rows | 13, 14, 12, 18 |
| Keypad columns | 19, 23, 15 |

### Files

- **KiCad project:** `hardware/kicad/`  
  Open `SmartChargingStation.kicad_pro` in KiCad 8 or 9.
- **Gerbers for manufacture:** `hardware/gerbers/`  
  Includes F_Cu, B_Cu, masks, silkscreen, edge cuts, PTH & NPTH drills.  
  See `hardware/gerbers/README.txt` for stack-up notes and pre-power checklist.
- **BOM:** `hardware/kicad/BOM.csv` (and a shorter copy under gerbers).
- **Top-view render:** `hardware/kicad/PCB_Top_View.png`

**Safety notes:** 230 VAC side must be fused and enclosed in an insulated enclosure. Verify relay NO/NC jumpers and ESP32 header spacing before powering.

---

## Firmware

The production firmware runs on the ESP32 and coordinates:

- Keypad / PIN validation (local + cloud)
- Relay and lock control
- Current sensing (ZMCT103C → ADC)
- LCD status and buzzer feedback
- Communication with the web backend

**Source code is not yet committed** in this repository. Place the Arduino / PlatformIO / ESP-IDF project under `firmware/` and update this section.

Web app (live): https://iotcharging.vercel.app/

---

## Mechanical / 3D design

Enclosure and mechanical CAD files (STEP, STL, etc.) should be placed under `mechanical/`. None are present in this initial upload.

---

## How to manufacture the PCB

1. Download the contents of `hardware/gerbers/`.
2. Upload the Gerber set to your preferred PCB house (JLCPCB, PCBWay, etc.).
3. Suggested: 1.6 mm FR4, 1 oz copper (2 oz preferred on the mains side), HASL or ENIG.
4. Populate according to `BOM.csv`. Observe high-voltage clearances and fuse the AC input.

---

## Sharing with the department

This repository is public under the account **Tumex-Baba**.  
To share with the department’s GitHub organisation or account, either:

- Invite the department account as a collaborator (Settings → Collaborators), or  
- Transfer / fork the repository into the department organisation.

If you provide the exact GitHub username or organisation name of the department, the repository owner can complete the invite.

---

## Licence / academic use

Intended for academic evaluation of the Unmanned Charge Station project. Contact the authors before commercial reuse.

---

*Generated and maintained as part of the Unmanned Charge Station student project.*
