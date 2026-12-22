# Smart Charging Station Controller – KiCad Project Rev 2.1

**Board size:** 150 × 100 mm  
**MCU:** ESP32 DevKit V1 (30-pin DOIT style)  
**Sensors:** 2 × ZMCT103C AC current modules  
**Relays:** 4 × SRD-12VDC-SL-C (or equivalent Songle 12 V SPDT)  
**Revision:** 2.1 – Fully corrected pin map + detailed footprints + visual PNG  
**Date:** 2026-12-10

## Authoritative Pin Map (from ESP32 firmware)

| Function              | GPIO | Net name          |
|-----------------------|------|-------------------|
| Socket 1 Relay        | 26   | GPIO26_SOCKET1    |
| Socket 2 Relay        | 25   | GPIO25_SOCKET2    |
| Lock / Solenoid 1     | 33   | GPIO33_LOCK1      |
| Lock / Solenoid 2     | 32   | GPIO32_LOCK2      |
| Buzzer                | 27   | GPIO27_BUZZER     |
| Current Sensor 1 OUT  | 34   | GPIO34_CUR1       |
| Current Sensor 2 OUT  | 35   | GPIO35_CUR2       |
| LCD SDA               | 21   | SDA               |
| LCD SCL               | 22   | SCL               |
| Keypad R1 / R2 / R3 / R4 | 13 / 14 / 12 / 18 | KEY_R1…R4 |
| Keypad C1 / C2 / C3   | 19 / 23 / 15     | KEY_C1…C3 |

## Major Corrections in this Revision

1. **Pin map** taken directly from the working ESP32 firmware – no more schematic vs code mismatch.
2. **Current sensors** are explicitly **ZMCT103C** modules (headers labelled GND / OUT / 3V3 / 5V).
3. **Four relays** clearly identified and driven:
   - K1 = Socket 1 (AC) – GPIO26
   - K2 = Socket 2 (AC) – GPIO25
   - K3 = Lock 1 (12 V) – GPIO33
   - K4 = Lock 2 (12 V) – GPIO32
4. **Buzzer** has complete NPN driver (Q5 + R5) + dedicated header.
5. Freewheel diodes (1N4007) on every relay coil.
6. RC filters (1 kΩ + 100 nF) on both current-sensor ADC lines.
7. Power architecture: 12 V in → Buck → 5 V for ESP32 / sensors / LCD / buzzer. 12 V also feeds relay coils.

## Files in this package

- `SmartChargingStation.kicad_pro`
- `SmartChargingStation.kicad_sch` – schematic with clear blocks and net labels
- `SmartChargingStation.kicad_pcb` – board with footprints placed
- `BOM.csv`
- `PCB_Top_View.png` – rendered top view of the corrected board
- `README.md` (this file)

## How to open & finish

1. Unzip and open `SmartChargingStation.kicad_pro` in **KiCad 8 or 9**.
2. Assign / verify footprints (most common ones are already referenced).
3. Run **Update PCB from Schematic**.
4. Complete any remaining routing and copper pours.
5. Generate Gerbers / drill files for manufacturing.

## Safety

- 230 VAC side must be fused and enclosed.
- Mains traces should be tinned; use an insulated enclosure.
