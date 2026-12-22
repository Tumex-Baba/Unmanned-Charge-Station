SMART CHARGING STATION CONTROLLER - 2-layer PCB, 150 x 100 mm, 1.6 mm FR4, 1 oz (2 oz recommended for the mains side)
Files: F_Cu/B_Cu (.gtl/.gbl), F_Mask/B_Mask (.gts/.gbs), F_Silkscreen (.gto), Edge_Cuts (.gm1, includes 4 mains slots),
       PTH.drl (plated, 0.4 mm vias), NPTH.drl (4 x 3.2 mm mounting holes).  Units mm.

ESP32 DevKit (30-pin DOIT) PIN MAP, taken from the firmware
 GPIO26 -> R1 -> Q1 -> K1  Socket 1 relay        GPIO25 -> R2 -> Q2 -> K2  Socket 2 relay
 GPIO33 -> R3 -> Q3 -> K3  Lock 1 relay          GPIO32 -> R4 -> Q4 -> K4  Lock 2 relay
 GPIO27 -> R5 -> Q5 -> J12 buzzer (-)            GPIO34 <- J10 current sensor 1 (via R6 1k + C1 100nF)
 GPIO35 <- J11 current sensor 2 (via R7 + C2)    GPIO21 SDA / GPIO22 SCL -> J8 LCD I2C (0x27)
 Keypad J9: R1=GPIO13 R2=GPIO14 R3=GPIO12 R4=GPIO18  C1=GPIO19 C2=GPIO23 C3=GPIO15
 Power: +5V from buck module (J13) -> ESP32 VIN pin ; 3V3 from ESP32 -> sensor headers.

BEFORE POWERING:
 1. Relay NO/NC: bridge the OUT pin of SJ1..SJ4 to the pin that is NORMALLY OPEN on your relay (meter: COM-to-pin open with coil off).
 2. Verify ESP32 header row spacing is 22.86 mm (0.9 in) on your module.
 3. Mains side: 230 VAC. Tin the thick mains traces, fit in an insulated enclosure, fuse the AC input.
