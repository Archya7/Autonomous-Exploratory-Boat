# Firmware design notes

## Control and navigation

`navigation.h` obtains the current position from the GPS parser and estimates planar heading using the magnetometer's horizontal axes. `automode.h` requests the target course from TinyGPSPlus and computes the signed shortest angular error using `control_math.h`. The proportional thrust mixer applies a symmetric steering correction, a heading deadband, and saturation. The PWM rate limiter bounds each requested change. The original electrical reversal of the starboard output is represented in `miscfuncs.h`.

`manualmode.h` maps RC throttle and steering into logical motor commands, with deadbands and signal validity checks. Mode changes are read from a receiver channel. Both modes share a neutral output interlock; the current revision is not an operational controller.

## Hardware interfaces

| Function | Interface in supplied source |
|---|---|
| GPS | Serial1, 9600 baud |
| Ping sonar | Serial2, 9600 baud |
| BMM150 | Wire (I2C), address constant I2C_ADDRESS_4 |
| Port / starboard PWM | Digital 4 / 3 |
| RC throttle / steering / mode | Digital 20 / 16 / 17 |
| Temperature | OneWire, pin 28 |
| TDS | A12 |
| SD card | BUILTIN_SDCARD |

These are firmware assignments, not a verified electrical schematic. The original power-monitor inputs A10/A11 are reserved for optional calibrated measurement, disabled by default. The photos and paper provide separate physical and experimental documentation.

## Logging

Telemetry is logged as elapsed time, mode, GPS validity, position, heading, waypoint index, logical motor command, TDS and temperature. A separate bathymetry CSV stores fresh depth samples with GPS coordinates. Diagnostic events are printed and optionally recorded to SD. The prototype's water-flow measurements and obstacle sensing were not represented in the supplied functional source. Later optional generic drivers add pulse counting and sequential ultrasonic ranging, and the new telemetry schema includes their readings and optional analog current measurements.

## Verification boundary

The pure math is independently testable, but the code still uses potentially blocking peripheral calls and has not been compiled against the real target toolchain. No hardware-in-the-loop, field or safety validation of this revision is asserted.
