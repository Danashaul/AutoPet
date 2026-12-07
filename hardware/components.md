# Hardware notes

| Component | Purpose | Evidence / status |
| --- | --- | --- |
| Arduino UNO R4 WiFi | Embedded controller and cloud connection | Project report and prototype |
| NEMA 17 stepper motor | Rotary dispenser actuation | Project report; exact model unconfirmed |
| Stepper driver | STEP/DIR interface and motor current drive | A4988 stated in report; purchase list also mentions DRV8825; exact model unconfirmed |
| VL53L0X ToF sensor (Grove) | Optical distance sensing | Project report, parts list and firmware |
| 12 V DC adapter | Motor power supply | Report lists 2 A; parts list lists 3 A; rating unconfirmed |
| 100 µF electrolytic capacitor | Motor supply decoupling | Report and parts list |
| Breadboard and jumper cables | Prototype interconnections | Prototype photograph and report |
| Manual cereal dispenser | Adapted rotary dispensing mechanism | Prototype photographs and team account |
| 3D-printed shaft adapter | Mechanical coupling | Team account; CAD not currently available |

## Electrical interfaces

![Controller signals, sensor interface and motor supply](interfaces.svg)

| Interface | Documented connection |
| --- | --- |
| Direction | Arduino D2 to driver DIR |
| Step command | Arduino D3 to driver STEP |
| Range sensor | I²C data and clock (SDA and SCL) |
| Motor supply | The course report places a 100 µF capacitor across the driver’s 12 V motor supply. |

This conceptual diagram shows signal and power paths. A pin-level schematic still requires the original driver pinout, logic supply and ground connections, winding pairs and microstep settings.
