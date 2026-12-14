# AutoPet - Wi-Fi pet feeder

A pet feeder we built as a two-person project in Electrical Engineering at Tel Aviv University (2026).
You can feed the pet from a phone or tablet, set a daily feeding schedule, and see how much food is left in the container.

| The feeder | The dashboard |
| :---: | :---: |
| <img src="media/prototype-front.webp" width="280" alt="Assembled feeder with a food container and bowl"> | <img src="media/cloud-dashboard.webp" width="280" alt="Arduino Cloud dashboard with manual feed, schedule and food level"> |

## Demo

<img src="media/manual-feed.webp" width="320" alt="Pressing the feed button on the tablet next to the feeder">

Pressing "feed" on the tablet turns the motor and food drops into the bowl.
[Back side with the electronics](media/prototype-back.webp)

## Hardware

- **Arduino UNO R4 WiFi** - runs the code and connects to Arduino Cloud
- **NEMA 17 stepper motor + A4988 driver** - turns the dispenser wheel
- **VL53L0X distance sensor** - mounted above the food, measures how far the food surface is
- **12 V adapter** for the motor, with a 100 µF capacitor on the supply
- A manual cereal dispenser + a 3D-printed adapter that connects the motor shaft to its wheel

![System diagram](hardware/architecture.svg)

More details: [hardware and wiring](hardware/components.md)

## How it works

1. A feed starts from the dashboard button or when the schedule becomes active.
2. The Arduino sends 200 step pulses to the driver (5 ms high, 5 ms low, so 100 Hz for about 2 seconds).
   With a 1.8° motor in full-step mode this is one full turn of the wheel.
3. Every 3 seconds the sensor measures the distance to the food and the code converts it to a percentage
   (50 mm = full, 200 mm = empty) and sends it to the dashboard.

More details: [firmware](docs/firmware.md), [Arduino Cloud setup](docs/cloud-configuration.md), [code](firmware/AutoPet/AutoPet.ino)

## What changed along the way

The first idea was an Archimedes screw that pushes the food forward. We found a 3D model and started adapting it to the motor, but the war shortened our schedule and we didn't have time to finish it.
Instead we took a regular manual cereal dispenser and printed an adapter so the motor could turn its wheel. This let us get a working prototype in time and test the electronics and code on real hardware.

## What worked and what didn't

Manual feeding, scheduled feeding and the food level on the dashboard all worked on the prototype.
The main problem was mechanical: the dispenser housing wasn't built for a motor, so food sometimes got stuck between the wheel and the wall and the motor stalled.
We also didn't weigh the portions, so we don't know how many grams one feed gives.

More in [testing and next steps](docs/validation.md).
