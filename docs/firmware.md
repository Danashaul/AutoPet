# Firmware behavior

The supplied final sketch is retained with English comments and formatting adjustments only; executable logic has not been intentionally changed. The sketch requires the original Arduino Cloud generated `thingProperties.h`, Arduino Cloud dependencies, and the Adafruit VL53L0X library. The header is intentionally absent pending retrieval and sanitization. No independent compilation or hardware testing has been performed.

## Motor control

`performFeeding()` sets DIR HIGH, issues 200 STEP pulses and toggles the cloud activity indicator. Each pulse is nominally 5 ms HIGH and 5 ms LOW, giving about 100 Hz and two seconds of pulse generation (plus overhead). Mass per command is not calibrated. Multiple separately completed commands increase the requested number of pulses in increments of 200; food delivery may vary with jams and other mechanical effects.

## Scheduling and sensing

The boolean `feedOnlyOnce` prevents repeated scheduled commands during a continuously observed active window. It is volatile; restarting during that window may cause another feed. Manual commands are separate and reset `manual_feed` after operation.

The VL53L0X is initialized once at startup. If initialization fails, sensing is disabled while other logic can continue. The code rejects range status 4 and maps other readings to a clamped linear percentage. It does not implement averaging, retry initialization, stale-data indication or comprehensive status validation. The food-level percentage is an estimate of height.

## Known software limitations

- Motor pulses are generated in a blocking loop.
- The latest feeding timestamp is set before motor motion, not after verified delivery.
- Cloud synchronization is called during feeding; reentrancy and coincident triggers have not been validated.
- No full event log, jam feedback or persistence across restart is implemented.
- The timestamp conversion assumes valid cloud time.
