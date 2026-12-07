# Functional testing and validation

| Team-reported observation | What the observation supports |
| --- | --- |
| Remote manual feeding operated on the physical prototype | End-to-end command from dashboard to feeder |
| Scheduled feeding operated | Actuation through the schedule path |
| Dashboard level changed with the hopper condition | Qualitative response of the sensor-to-cloud path |
| Food jammed at the wheel-to-wall clearance and the motor could stall | Mechanical delivery could fail despite a complete command |

The team did not weigh portions. There is no measured mass per pulse, sensor accuracy figure, success rate or timing trace for this prototype.

## Board build

The repository sketch and original Cloud property declarations compiled successfully for the UNO R4 WiFi with Arduino CLI 1.6.0, board core `arduino:renesas_uno@1.6.0`, ArduinoIoTCloud 2.10.0 and Adafruit_VL53L0X 1.2.5.

```sh
arduino-cli compile --fqbn arduino:renesas_uno:unor4wifi firmware/AutoPet
```

The build used 188,968 bytes of program storage and 18,304 bytes of RAM for global variables. This was an offline build check. Upload, cloud connectivity and physical operation were outside its scope.

## Improvements for a subsequent design

| Limitation | Proposed change |
| --- | --- |
| Housing flex and variable clearance | Build a rigid housing and test different wheel clearances under load |
| Undetected stall or empty discharge | Add rotation feedback and a separate delivery sensor; test both failure cases |
| Unknown portion mass | Weigh repeated dispenses across fill levels before defining a portion size |
| Blocking pulses delay other work | Schedule pulse edges with a timer and continue servicing other tasks |
| Same window may retrigger after restart | Persist the identity of the last served schedule window |
| Single readings and stale data | Validate sensor statuses, flag stale readings and characterize surface variability |
| Only latest command is retained | Log time-stamped command and delivery events separately |
