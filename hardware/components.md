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

The original purchase list also includes a 2N2222 transistor, 1 kΩ resistors, a tactile button, and a barrel-jack terminal adapter. Their precise roles in the final circuit are not verified; no schematic is inferred from the purchase list.

## Confirmed firmware pin assignments

| Arduino pin | Function |
| --- | --- |
| D2 | DIR |
| D3 | STEP |

The sensor uses the library's I2C interface. Actual wiring, driver current-limit setting, power rails, common ground, driver microstep settings and protection components should be confirmed before publishing a wiring diagram or reproducing the circuit. This document is not a wiring guide.

## Conceptual electrical interfaces

![Controller signals, sensor interface and motor supply](interfaces.svg)

D2 and D3 are taken directly from the sketch. The UNO and sensor communicate on SDA/SCL. The course report describes a 12 V motor supply with a 100 µF capacitor across its rails. The capacitor provides local charge storage at the driver. The logic-supply wiring, ground routing, winding pin order, driver configuration pins and additional protection remain undocumented. This diagram describes interfaces and cannot serve as an assembly drawing.
