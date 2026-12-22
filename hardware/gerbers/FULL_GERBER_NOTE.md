# Full Gerber set

This folder currently contains manufacturing notes, BOM, edge cuts, drills, and solder-mask layers.

The complete production Gerber package (including F_Cu, B_Cu, and F_Silkscreen) is available as:

- `SmartChargingStation_KiCad_v2.1.zip` in the project artifacts / release package
- Or can be regenerated from the KiCad project under `hardware/kicad/` once the schematic and PCB source files are fully present.

Recommended board specs:
- 150 × 100 mm, 2-layer FR4, 1.6 mm
- 1 oz copper (2 oz preferred on the AC mains side)
- HASL or ENIG finish
- Include PTH and NPTH drill files

Always follow the safety checklist in `README.txt` before powering the assembled board.
