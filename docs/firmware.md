# Control firmware

The [repository sketch](../firmware/AutoPet/AutoPet.ino) matches the control logic in the supplied Arduino Cloud sketch, `PetFeeder_V1_jan04a.ino`. Both send 200 STEP pulses per feeding command. The course-report appendix (p. 12) lists 400 pulses. Timing figures below describe the 200-pulse sketch.

## Control flow

![Software control flow](control.svg)

Setup configures the output pins, starts the cloud connection and initializes the distance sensor. A sensor initialization failure disables range updates. During normal operation the loop services Arduino Cloud. When the dashboard sets the manual feed command, its callback runs the feeding routine and then clears the command. Scheduled feeding uses a separate RAM flag: after the first feed returns, the flag stays set until the loop observes the schedule inactive. A restart clears the flag and could trigger another feed during the same window.

## Motor timing

![Nominal STEP and DIR timing](step-timing.svg)

The routine timestamps the command, sets the activity flag, services the cloud, sets DIR high and generates 200 STEP pulses. Each high and low interval requests a 5 ms delay. The nominal period is 10 ms, frequency is 1/0.010 s = 100 Hz, and duty cycle is 5/10 = 50%. The delay budget is 200 × 10 ms = 2 s. GPIO calls and loop overhead add time. These are code-derived values; no oscilloscope trace was recorded. The routine clears the activity flag after the pulse train and services the cloud again.

Pulses represent requested increments. Actual angle depends on motor step angle, driver microstep configuration and whether the rotor follows under load. A stalled motor can receive the full command while dispensing little or no food.

## Hopper-level estimation

![Hopper sensor orientation and level endpoints](sensor.svg)

The top-mounted time-of-flight sensor estimates distance using the round trip of emitted light. After more than 3 s since the previous update, the loop can take a reading. The sketch skips range status 4. For accepted readings it uses Arduino integer mapping, then constrains the output to [0, 100]. The underlying linear relation is 100 × (200 − distance_mm) / 150. At 125 mm the indication is 50%. Distance is a local measure of surface height; the shape of the pile affects the reading. The sketch uses one sample per update.

The motor loop blocks scheduled checks and sensor polling during pulse generation. Timestamp conversion assumes valid cloud time. Cloud calls inside the feeding routine and coincident triggers have not been independently tested.
