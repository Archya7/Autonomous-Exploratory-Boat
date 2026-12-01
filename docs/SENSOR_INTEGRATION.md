# Optional sensor interfaces — bench development only

These are newly written generic implementations, not the source used for the published 2024 research. The supplied files establish original current pin names A10/A11, but not the current transducer model or calibration. No ultrasonic or flow signal pins were supplied.

| Module | Required information | Default behavior |
|---|---|---|
| Ultrasonic | Confirm trigger/echo interface, three pin pairs, electrical levels, useful range and mounting | Disabled; range invalid; obstacle gate closed |
| Flow | Confirm pulse-output model, signal pin and polarity, electrical levels, pulses per litre calibration | Disabled; flow invalid |
| Current | Confirm linear analog sensor, zero voltage and volts per amp for each channel, ADC voltage range and wiring | Disabled; current invalid |

A volumetric flow reading in L/min is not an ambient water speed in m/s. Conversion to water speed requires a calibrated relationship for the sensor and mounting arrangement. No historical calibration is assumed.

The ultrasonic module assumes a generic separate trigger/echo sensor with a nominal sound speed of 343 m/s, a provisional valid distance range of 2–400 cm, and a provisional 30 cm threshold. Actual environmental conditions and hardware may differ. The generic pulse-input flow driver uses falling edges and an internal pull-up. Do not enable an incompatible interface. Teensy inputs require voltage-compatible signals; verify the board and sensor electrical specifications.

Keep all propulsion disconnected during bench evaluation. Check the pin map for conflicts, establish calibration against reference instruments, verify each data channel independently, then review the full embedded build and timing behavior. The propulsion interlock remains disabled in this repository even if optional sensor acquisition is enabled. Blocking sensor/SD operations, receiver behavior and environmental conditions preclude any claim of real-time or safety validation. Independent physical safety mechanisms are required for a working vehicle.
