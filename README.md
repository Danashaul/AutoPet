# AutoPet | Cloud-controlled pet feeder

AutoPet is a two-person electrical engineering project at Tel Aviv University. An Arduino UNO R4 WiFi drives a paddle-wheel dispenser and reports the food level in the hopper. A user can request a feed or set a recurring schedule through Arduino Cloud.

<img src="media/prototype-front.webp" alt="Assembled feeder with hopper, rotating dispenser and collection bowl" width="340">

**My contribution.** I selected components, built the circuit, developed the control firmware with AI assistance, configured the cloud interface, and integrated the mechanical and electrical assemblies. My teammate contributed to the dispenser redesign and functional testing. — Dana Shaul

## How a feeding command works

1. A dashboard command or active schedule window triggers a feeding routine. A flag limits scheduled activation to once per continuously observed window.
2. The controller records the command time, sets the activity indicator, and drives the motor through STEP and DIR. The repository sketch sends 200 pulses per command. Separate completed manual commands request additional nominal portions.
3. The VL53L0X measures the distance to the food surface. The controller maps that distance to a level estimate for the dashboard. Actual rotation, delivered mass and jams have no electronic feedback.

## System architecture

![Cloud communication, control, power and mechanical actuation](hardware/architecture.svg)

System architecture. The [electrical interface diagram and component notes](hardware/components.md) identify documented connections and gaps in the original wiring record.

## Design under constraints

We explored adapting a printable Archimedes screw to the stepper motor. When wartime disruption shortened the build schedule, we motorized a manual cereal dispenser and made a printed shaft adapter for its paddle wheel. Reusing the mechanism let us test the electronics and firmware on a physical prototype. Under load, the housing could flex and food could jam between the wheel and the wall, stalling the motor.

## Prototype demonstration

<img src="media/prototype-back.webp" alt="Rear of the physical prototype showing the controller, driver wiring and breadboard" width="300">

Rear view of the electronics during integration. The team demonstrated remote manual feeding, scheduled feeding and changes in the dashboard level indication. [Functional tests and their limits](docs/validation.md)

## Engineering details

| Topic | What to inspect |
| --- | --- |
| [Timing and control logic](docs/firmware.md) | STEP/DIR waveform, scheduling flag, sensor mapping and restart behavior |
| [Arduino sketch](firmware/AutoPet/AutoPet.ino) | Command handling, pulse generation and telemetry |
| [Dashboard and cloud variables](docs/cloud-configuration.md) | Original interface, English guide and configuration dependencies |
| [Hardware interfaces](hardware/components.md) | Motor power, decoupling, I²C and digital outputs |
