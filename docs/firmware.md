# Firmware

The code is in [AutoPet.ino](../firmware/AutoPet/AutoPet.ino). It was written in the Arduino Cloud editor, and `thingProperties.h` is the file Arduino Cloud generates for the cloud variables.

## Program flow

![Program flow](control.svg)

In `setup()` the code sets the motor pins, connects to Arduino Cloud and starts the distance sensor. If the sensor doesn't start, the rest of the system keeps working without the food level.

In `loop()`:
- `ArduinoCloud.update()` keeps the connection with the dashboard.
- If the schedule is active, the feeder feeds once. A flag (`feedOnlyOnce`) makes sure it doesn't feed again until the schedule window ends.
- Every 3 seconds the food level is updated.

Manual feeding is handled in the `onManualFeedChange()` callback, which feeds and then sets `manual_feed` back to false.

## Motor

![STEP and DIR timing](step-timing.svg)

`performFeeding()` saves the time, turns on the status light, sets DIR high and sends 200 pulses on STEP:

- 5 ms high + 5 ms low = 10 ms period, so 100 Hz with 50% duty cycle
- 200 × 10 ms = about 2 seconds per feed
- 1.8° motor in full-step: 200 steps = one turn

These numbers come from the code. I didn't measure the signal on a scope.

## Food level

![Sensor position](sensor.svg)

The VL53L0X sits at the top of the container and measures the distance down to the food.
The code maps 50 mm to 100% and 200 mm to 0% using `map()` and `constrain()`, so 125 mm shows 50%.
Readings with range status 4 (out of range) are skipped.

It measures one point, so if the food is piled unevenly the percentage is only a rough estimate.

## Known issues

- The motor loop uses `delayMicroseconds()`, so nothing else runs during the 2 seconds of feeding.
- `feedOnlyOnce` is only in RAM. If the board restarts during the schedule window it can feed again.
- `last_Fed` is saved before the motor turns, not after food actually came out.
