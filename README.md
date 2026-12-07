# AutoPet — IoT Smart Pet Feeder

An academic electrical engineering prototype integrating embedded motor control, optical distance sensing, Wi-Fi connectivity and a cloud dashboard to automate dry pet food dispensing.

**Platform:** Arduino UNO R4 WiFi · Arduino Cloud · NEMA 17 stepper motor · VL53L0X ToF sensor

<p align="center">
  <img src="media/prototype-front.webp" alt="Front view of the AutoPet prototype" width="38%" />
  <img src="media/prototype-back.webp" alt="Rear view showing the breadboard and controller" width="38%" />
</p>

## Implemented features

- Remote manual dispensing through Arduino Cloud.
- Recurring scheduled feeding, with a software flag to prevent repeated feeding within one active schedule window during uninterrupted operation.
- Adjustable number of nominal portions through separate, completed manual feeding commands. Mass per portion was not experimentally calibrated.
- Food-level indication based on optical distance measurements, updated approximately every three seconds when the sensor is available and a reading passes the implemented status check.
- Dashboard activity indicator and timestamp of the most recent feeding command.

Manual feeding, scheduled feeding and food-level updates were functionally demonstrated during the project. No quantitative accuracy or reliability claim is made.

## System architecture

```mermaid
flowchart TD
    U[Arduino Cloud dashboard] <-->|Commands and telemetry| C[Arduino Cloud]
    C <-->|Wi-Fi| M[Arduino UNO R4 WiFi]
    S[VL53L0X distance sensor] -->|Distance via I2C| M
    M -->|STEP D3 / DIR D2| D[Stepper driver]
    P[12 V motor supply per project report] --> D
    D --> N[NEMA 17 stepper motor]
    N --> A[3D-printed shaft adapter]
    A --> W[Paddle-wheel dispenser]
    W --> B[Food bowl]
```

Conceptual architecture; not a verified wiring schematic. Driver model and supply current rating require confirmation.

## Engineering design and iteration

The original concept used an Archimedes screw to convey dry food. Development included sourcing an existing printable screw model and exploring modifications to fit the selected stepper motor. Wartime schedule constraints prevented completing this mechanism. The team instead motorized a commercially available manual cereal dispenser and fabricated a 3D-printed shaft adapter to couple the motor to its rotary dispensing mechanism.

This reduced fabrication effort and enabled an integrated proof of concept. The adapted housing was not designed for motorized dispensing: food particles could become trapped between the wheel and housing, and housing deformation contributed to intermittent jams and motor stalls. These issues remained limitations of the prototype.

## Embedded control

The supplied final sketch generates 200 STEP pulses per feeding command, with nominal 5 ms HIGH and 5 ms LOW intervals (approximately 100 Hz, 50% duty cycle and two seconds of pulse generation). With full-step configuration and a 200-step/revolution motor, this corresponds to one nominal revolution; the actual driver configuration has not been verified. The system does not measure actual motor rotation or dispensed mass.

![Nominal STEP signal timing](docs/step-timing.svg)

Food level is estimated by linearly mapping 50–200 mm to 100–0% and clamping the result. This is a height-based estimate, not a direct measurement of food mass or volume.

See [firmware notes](docs/firmware.md) and [hardware notes](hardware/components.md).

## Cloud dashboard

<p align="center"><img src="media/cloud-dashboard.webp" alt="Original Hebrew Arduino Cloud dashboard with manual control, schedule, food level and last feeding timestamp" width="55%" /></p>

The original Hebrew interface includes manual feeding, a schedule, a food-level gauge, an activity indicator and the most recent feeding timestamp. The screenshot shows a daily schedule example. It does not show a full feeding history or a direct gram-entry control.

See [cloud configuration](docs/cloud-configuration.md).

## Validation and limitations

| Feature | Evidence / status |
| --- | --- |
| Manual feeding | Functionally demonstrated by the team |
| Scheduled feeding | Functionally demonstrated by the team |
| Food-level dashboard updates | Functionally demonstrated by the team |
| Portion mass calibration | Not performed; no measured grams-per-pulse value |
| Mechanical reliability | Intermittent food jams observed |
| Closed-loop motion or mass verification | Not implemented |

Possible next steps: a rigid purpose-built dispenser, clearance optimization, repeated gravimetric calibration, jam detection, non-blocking motor control, and more robust handling of restart and cloud synchronization.

## Project files

- [Final Arduino sketch](firmware/AutoPet/AutoPet.ino)
- [Hardware and component notes](hardware/components.md)
- [Cloud configuration and variables](docs/cloud-configuration.md)
- [Firmware behavior and limitations](docs/firmware.md)
- [Prototype and dashboard photographs](media/)

## Contributors

Academic team project, Tel Aviv University, electrical engineering, 2026.

Dana Shaul led the technical development and integration, including component selection, electronics, cloud setup, mechanical adaptation and firmware development with AI assistance. Her project partner contributed to the mechanical redesign concept and functional testing. Both collaborated on the prototype.

This repository is a documentation draft. The original Arduino Cloud generated configuration header and demonstration video are not included yet. The sketch has not been independently compiled or tested for this repository. Third-party CAD source attribution and permissions should be confirmed before adding any model files. Confirm contributor credit and permission before public release.
