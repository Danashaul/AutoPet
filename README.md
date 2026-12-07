# AutoPet | Cloud-controlled pet feeder

AutoPet is a two-person electrical engineering project at Tel Aviv University. An Arduino UNO R4 WiFi drives a paddle-wheel dispenser and reports the food level in the hopper. A user can request a feed or set a recurring schedule through Arduino Cloud.

| Physical prototype | Remote control |
| :---: | :---: |
| <img src="media/prototype-front.webp" width="280" alt="Assembled feeder with a hopper and collection bowl"> | <img src="media/cloud-dashboard.webp" width="280" alt="Arduino Cloud dashboard with manual feed, schedule and level gauge"> |
| A stepper motor turns the paddle wheel. | The dashboard sends feed commands and displays the hopper level. |

## How a feeding command works

1. A dashboard command or active schedule window triggers a feeding routine. A flag limits scheduled activation to once per continuously observed window.
2. The controller records the command time, sets the activity indicator, and drives the motor through STEP and DIR. The repository sketch sends 200 pulses per command. Each additional manual command starts another pulse train once the previous command has finished.
3. The VL53L0X measures the distance to the food surface. The controller maps that distance to a level estimate for the dashboard. The prototype has no sensor for shaft rotation, dispensed mass or jams.

## System architecture

![Cloud communication, control, power and mechanical actuation](hardware/architecture.svg)

See the [hardware interfaces](hardware/components.md) for pin assignments, motor power and wiring details.

## Design under constraints

We explored adapting a printable Archimedes screw to the stepper motor. When wartime disruption shortened the build schedule, we motorized a manual cereal dispenser and made a printed shaft adapter for its paddle wheel. Reusing the mechanism let us test the electronics and firmware on a physical prototype. Under load, the housing could flex and food could jam between the wheel and the wall, stalling the motor.

## Prototype demonstration

<img src="media/prototype-back.webp" alt="Rear of the physical prototype showing the controller, driver wiring and breadboard" width="300">

Rear view of the controller and breadboard. During testing, the team operated the feeder both manually and on a schedule and observed the level indicator respond to changes in the hopper. [Functional tests and their limits](docs/validation.md)

## Engineering details

| Topic | What to inspect |
| --- | --- |
| [Timing and control logic](docs/firmware.md) | STEP/DIR waveform, scheduling flag, sensor mapping and restart behavior |
| [Arduino sketch](firmware/AutoPet/AutoPet.ino) | Command handling, pulse generation and telemetry |
| [Dashboard and cloud variables](docs/cloud-configuration.md) | Original interface, English guide and configuration dependencies |
| [Hardware interfaces](hardware/components.md) | Motor power, decoupling, I²C and digital outputs |
