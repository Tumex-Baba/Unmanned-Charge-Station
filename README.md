# Unmanned Smart Charging Station (2-Bay)

**Authors:** Oluwatunmise Adegbuji & Joel  
**Live web app:** https://iotcharging.vercel.app/  
**Hardware:** ESP32 controller, 2 AC sockets + 2 lock solenoids, ZMCT103C current sensing, keypad + I2C LCD

## Repository contents

| Path | Description |
|------|-------------|
| `firmware/main.ino` | ESP32 firmware (Arduino) – OTP, relays, current sense, Firebase billing |
| `webapp/index.html` | User & admin web dashboard UI |
| `webapp/core.js` | Firebase client logic (OTP, credit, slots) |
| `hardware/kicad-ss/` | Single-sided KiCad project + Gerbers + docs (see its README) |
| `schematic/` | Original hand-drawn schematic PDF |
| `docs/` | Additional documentation |

## How the system works

1. User registers / logs in on the web app and recharges credit (demo payment: ₦100 = 1000 Wh).
2. User selects a free slot and generates a 6-digit OTP (valid ~60 s for unlock; a second copy is kept for pickup).
3. At the station, user presses `*` then enters the OTP on the keypad and confirms with `#`.
4. Controller unlocks the bay solenoid, then (after `*` confirm) energises the AC socket.
5. Current sensors measure load; energy is integrated and billed to Firebase credit every 60 s.
6. When credit runs out, power stops but the bay stays occupied until a pickup OTP is entered.
7. Pickup OTP unlocks the bay, final energy is billed, and the slot returns to available.

### GPIO map (matches firmware and PCB)

| Function | GPIO |
|----------|------|
| Socket 1 relay | 26 |
| Socket 2 relay | 25 |
| Lock 1 | 33 |
| Lock 2 | 32 |
| Buzzer | 27 |
| Current 1 / 2 | 34 / 35 |
| LCD SDA / SCL | 21 / 22 |
| Keypad rows | 13, 14, 12, 18 |
| Keypad cols | 19, 23, 15 |

## Hardware manufacturing

See `hardware/kicad-ss/README.md` and the Gerbers under `hardware/kicad-ss/fab/gerbers/`.  
A complete single-sided project zip is also provided as `SmartChargingStation_SingleSided.zip` (upload as a GitHub Release asset if not already expanded in the tree).

**Safety:** 230 VAC side must be fused and enclosed. Observe creepage/clearance rules in the KiCad DRC file.

## Firmware notes

- Requires `station_core.h` + `secrets.h` (Firebase credentials) for full cloud mode; otherwise runs in limited local mode.
- Libraries: LiquidCrystal_I2C, Keypad, WiFi, FirebaseESP32.

## Web app notes

- Deploy `index.html` + `core.js` + a `config.js` containing `firebaseConfig` and `ADMIN_PASSWORD`.
- Live instance: https://iotcharging.vercel.app/

## Sharing with the department

This repository is public: https://github.com/Tumex-Baba/Unmanned-Charge-Station  

Invite the department GitHub account as a collaborator (Settings → Collaborators) or transfer the repo to the department organisation. Provide the department username/org if you need help completing the invite.
