# Two-Bay Unmanned Smart Charging Station Controller (Rev 2.1 / Single-Sided)

See the full documentation in this folder for pin map, manufacturing notes, DRC, and safety.

The complete single-sided KiCad project (schematic, PCB, Gerbers, footprints, libraries, 1:1 artwork PDFs) is in the archive:

**SmartChargingStation_SingleSided.zip**

Extract it into this directory (or open the zip as the project root). Key files inside the zip:

- `SmartChargingStation_SingleSided.kicad_pro` / `.kicad_sch` / `.kicad_pcb`
- `fab/gerbers/` – production Gerbers and drill file
- `SmartCharger.kicad_sym` and `SmartCharger.pretty/` – project libraries
- `docs/` – copper artwork and placement PDFs

GPIO map matches the ESP32 firmware (`firmware/main.ino`).

Upload the zip as a GitHub Release asset for easy download by the department.
