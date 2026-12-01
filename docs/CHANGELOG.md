# Extended bench revision (post-research)

- Added optional generic trigger/echo obstacle ranging, pulse-output flow measurement and calibrated analog current monitoring. Sensor types, wiring and calibration are not established; defaults are disabled.
- Added validity and freshness checks, telemetry columns, and host tests. New CSV filename avoids mixing incompatible schemas.
- Maintained the neutral propulsion interlock. No field operation or overcurrent protection has been validated.

# Changes from the June 2024 snapshot

The preceding revision was a documentation and quality refactor, not a historical firmware release. Original uploads remain unchanged. No new field results are claimed.

| Area | Original snapshot | Refactored revision |
|---|---|---|
| Structure | Shared globals and header definitions | Named constants, structured runtime state and focused modules |
| Navigation | GPS validity only; approximate pi and wrap handling | GPS freshness check, normalized heading and tested angle math |
| Waypoints | Ambiguous metadata slot, no bounds/EOF handling | Explicit count-first format, bounds and parse validation; stops at final waypoint |
| Thrust | Differential thrust with manual map extrapolation | Equivalent steering convention with capped commands; neutral output interlock |
| RC | Blocking pulse read; missing pulse can select auto | Bounded read time and invalid signal handling |
| Obstacle inputs | Three distances default to zero and are not updated | Propulsion remains inhibited; no obstacle implementation invented |
| Sonar | Low-confidence measurements still recorded | Rejects invalid/low-confidence measurements and stale depths |
| Temperature/TDS | Sensor errors could propagate to compensation; 5 V ADC assumption | Rejects invalid temperature; explicit 3.3 V/10-bit ADC assumption for Teensy 4.1 (must verify) |
| Data logging | Unlabelled text rows, disabled current fields as zeros | Named CSV columns and validity checks; removes unmeasured current fields |
| Error timing | Signed timers and duplicate diagnostic cases | Unsigned timing and event throttling |
| Power sensing | Commented-out experiments | Explicitly marked unimplemented |
| Documentation | Limited comments | Module comments, README, architecture and host-side tests |

Original configuration values of 5 m arrival radius, 10-degree heading deadband, 1 s telemetry, 30 s depth logging and 0.7 throttle factor were retained. The GPS freshness limit, log freshness limit, fault rate limit, RC timeout, route format and ADC reference are later refactor decisions and not historical experimental parameters. The new manual mixer also caps requested throttle and final-waypoint behavior now stops rather than continuing.

## Outstanding verification (still applicable)

- Confirm original firmware version used during field trials and original waypoint-file format.
- Verify board toolchain and dependency versions; compile with actual hardware libraries.
- Confirm motor polarity, receiver channels, magnetic calibration and ADC calibration with original hardware documentation.
- Obtain the missing obstacle sensing and flow sensing source, if available. Current sensing is also unfinished.
- Keep this revision non-operational until a separately reviewed safety implementation and hardware validation exist.
- Verify original code provenance before any public release.
