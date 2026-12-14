# Hardware

## Parts

| Part | Used for |
| --- | --- |
| Arduino UNO R4 WiFi | Controller and Wi-Fi connection |
| NEMA 17 stepper motor (1.8°, 200 steps/turn) | Turns the dispenser wheel |
| A4988 stepper driver | Drives the motor from STEP/DIR signals |
| VL53L0X time-of-flight sensor (Grove) | Measures the distance to the food |
| 12 V DC adapter | Motor power |
| 100 µF electrolytic capacitor | Across the 12 V motor supply |
| Breadboard and jumper wires | Connections |
| Manual cereal dispenser | The feeding mechanism |
| 3D-printed shaft adapter | Connects the motor shaft to the dispenser wheel |

## Connections

![Connections](interfaces.svg)

| Arduino | Connected to |
| --- | --- |
| D2 | A4988 DIR |
| D3 | A4988 STEP |
| SDA / SCL | VL53L0X (I²C) |

The motor gets 12 V through the A4988, with the 100 µF capacitor across the supply.
This is a block diagram, not a full wiring schematic.
