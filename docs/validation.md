# Testing

## What we tested on the prototype

- **Manual feeding** from the dashboard - worked
- **Scheduled feeding** - worked
- **Food level** - the percentage on the dashboard changed when we added or removed food
- **Jams** - sometimes food got stuck between the wheel and the housing and the motor stalled

We didn't weigh portions or measure the sensor accuracy, so there are no numbers for grams per feed or error in mm.

## Build

The code compiles for the UNO R4 WiFi with Arduino CLI:

```sh
arduino-cli compile --fqbn arduino:renesas_uno:unor4wifi firmware/AutoPet
```

Versions: Arduino CLI 1.6.0, core `arduino:renesas_uno@1.6.0`, ArduinoIoTCloud 2.10.0, Adafruit_VL53L0X 1.2.5.
It uses 188,968 bytes of flash and 18,304 bytes of RAM.

## What I would improve

| Problem | Fix |
| --- | --- |
| Food jams in the housing | Design a rigid dispenser for a motor and test different gaps between the wheel and the wall |
| No way to know if the motor stalled | Add an encoder or a sensor that detects food falling |
| Unknown portion size | Weigh several feeds at different food levels |
| Motor loop blocks the code | Generate the pulses with a timer instead of delays |
| Can feed twice after a restart | Save the last served schedule window in memory |
| One sensor reading per update | Average a few readings and ignore bad ones |
