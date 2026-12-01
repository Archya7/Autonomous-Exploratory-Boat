# Autonomous Exploratory Boat (ASV)

**IIT Guwahati · Research internship, 2024**  
Embedded firmware for a small autonomous surface vehicle developed for bathymetric surveying, water-quality monitoring, and mechatronics education.

The research project was carried out by Archya Roy under the supervision of Prof. U. S. Dixit, with guidance and collaboration from the research team. This repository is a later, AI-assisted documentation and code-quality refactor of the supplied June 2024 firmware snapshot. It is not a verbatim copy of the firmware used in the field trials, and is not a claim that all original functions or libraries were independently authored by the researcher.

## Project overview

The vehicle uses a foam hull, aluminum support frame, twin thrusters, and an onboard Teensy-based controller. Its software integrates GNSS positioning, magnetic heading measurement, differential thrust control, sonar depth acquisition, and water-temperature and total dissolved solids (TDS) measurements. The research also involved iterative prototype development and lake/river field trials. See the publication below for experimental context; those results do not validate this later refactor.

| Subsystem | Implementation in the supplied snapshot |
|---|---|
| Position and navigation | GPS, TinyGPSPlus, SD-card waypoints |
| Heading | BMM150 magnetometer, planar heading calculation |
| Propulsion | Two PWM-driven ESCs, differential thrust, RC/manual mode |
| Bathymetry | Ping single-beam sonar, GPS-tagged depth logging |
| Water quality | GravityTDS and OneWire temperature sensing |
| Diagnostics | SD-card telemetry and event logging |

## Status and limitations

**Documentation/bench revision only. Propulsion outputs are deliberately held at neutral.** The supplied snapshot did not contain the implementation for its three ultrasonic obstacle inputs, water-flow measurement, or active current monitoring. This extended revision adds optional generic sensor drivers for bench integration, but the original sensor wiring, models and calibration are unknown. All three drivers are disabled by default; the historical missing code has not been recovered. The new version has not been compiled against the actual Teensy toolchain or tested on hardware. Host-side tests cover only the pure control calculations.

Do not use this revision for autonomous operation. Keep propulsion hardware disconnected during any firmware inspection or bench evaluation. The code does not provide a verified safety controller, emergency-stop system, or collision-avoidance system.

## Software architecture

```mermaid
flowchart LR
    GPS[GPS / TinyGPSPlus] --> NAV[Position and heading]
    MAG[BMM150 magnetometer] --> NAV
    SD[SD route file] --> AUTO[Waypoint controller]
    NAV --> AUTO
    RC[RC receiver] --> MAN[Manual controller]
    RC --> MODE[Mode selection]
    AUTO --> MIX[Thrust mixer and PWM ramp]
    MAN --> MIX
    MODE --> MIX
    MIX --> GATE[Propulsion inhibited]
    GATE --> ESC[Neutral ESC output]
    SONAR[Ping sonar] --> LOG[SD data logger]
    TDS[TDS and temperature] --> LOG
    NAV --> LOG
    MIX --> LOG
```

The navigation approach uses a library-derived geographic bearing and a proportional heading-error correction that reduces one thruster command relative to the other. The original snapshot used a 5 m waypoint arrival radius, a 10-degree heading deadband, and scheduled PWM adjustments. These values describe code configuration, not demonstrated navigation accuracy.

## Repository layout

```text
firmware/ASVController/    Arduino sketch and documented modules
  ASVController.ino        Initialization and main control loop
  constvars.h              Configuration, runtime state, hardware objects
  pindefinitions.h         Hardware pin assignments
  control_math.h           Hardware-independent control calculations
  navigation.h             GPS and compass processing
  automode.h               Waypoint navigation
  manualmode.h             RC control
  miscfuncs.h              Route parsing, PWM and RC utilities
  depthping.h              Sonar acquisition
  watersensors.h           Temperature and TDS measurement
  cardlogger.h             CSV telemetry and event logs
  powersense.h             Optional calibrated analog current measurement
  obstacles.h              Optional sequential ultrasonic ranging
  flowsensor.h             Optional pulse-count flow measurement
  sensor_config.h          Unverified hardware assignments/calibration
  sensor_math.h            Host-testable conversion and validity functions
examples/                  Synthetic route-file example (not a field route)
docs/                      Architecture, change history, attribution notes
tests/                     Host-side C++ control-math tests
```

## Firmware dependencies

The intended board is **Teensy 4.1**, using Arduino IDE with Teensy board support. Exact dependency versions used in 2024 were not supplied. Install and verify the following libraries against the intended board before attempting a compile:

| Library | Purpose |
|---|---|
| [TinyGPSPlus](https://github.com/mikalhart/TinyGPSPlus) | NMEA parsing, distance and course calculation |
| [DFRobot BMM150](https://github.com/DFRobot/DFRobot_BMM150) | Magnetometer interface |
| [Blue Robotics Ping Arduino](https://github.com/bluerobotics/ping-arduino) | Sonar interface (`ping1d.h`) |
| [GravityTDS](https://github.com/DFRobot/GravityTDS) | TDS measurement and compensation |
| OneWire and DallasTemperature | Temperature sensor interface |
| Servo, SD, SPI, Wire | Board/core-compatible peripheral libraries |

Open `firmware/ASVController/ASVController.ino` in Arduino IDE and select Teensy 4.1. A successful hardware-target build has not yet been established. The source assumes a 3.3 V analog input reference, which differs from the original 5 V setting; confirm the actual sensor circuit and calibration. See `docs/CHANGELOG.md` for other changes.

## Data and route formats

The refactor defines a bounded, explicit `COORDS.txt` format: a line containing the waypoint count followed by latitude and longitude on separate lines for each point. This format replaces the ambiguous original parser. The example contains synthetic coordinates solely to illustrate the file format; it is not a navigable mission. No original field coordinates or telemetry have been included.

The SD logs use CSV with column names: `telemetry_v2.csv` for telemetry and `depthlog.csv` for georeferenced sonar samples. `errorlog.txt` records diagnostic messages. The configured intervals are 1 s and 30 s respectively (actual sampling is limited by loop timing). Invalid data are omitted or marked rather than reported as valid zero readings.

## Host-side checks

From the repository root, with a C++11-compatible compiler:

```sh
g++ -std=c++11 -Wall -Wextra -Werror -pedantic tests/control_math_test.cpp -o /tmp/asv-control-test
/tmp/asv-control-test
```

Run the additional sensor math tests with `g++ -std=c++11 -Wall -Wextra -Werror -pedantic tests/sensor_math_test.cpp -o /tmp/asv-sensor-test && /tmp/asv-sensor-test`.

These tests exercise angle wrapping, shortest-turn error, thrust mixing, output bounds and PWM rate limiting. They do not simulate boat dynamics, verify electrical polarity, or validate the Arduino/Teensy build.

## Optional sensor extensions (later development)

The new modules are generic implementations, not reconstructed 2024 research code. See `docs/SENSOR_INTEGRATION.md` for required electrical and calibration information. Disabled/unconfigured channels are logged as blank, not zero. No overcurrent safety system or obstacle-avoidance maneuver is claimed. The obstacle gate stops commands on invalid, stale or near readings in the control loop; it is not a verified collision-prevention system. Propulsion is locked at neutral independently of sensor settings.

## Publication

Roy, A., Dhulekar, A., Sharma, F., & Dixit, U. S. (2026). *Experiential Learning in Mechatronics Through an Internship on an Autonomous Exploratory Boat Project*. Lecture Notes in Mechanical Engineering, pp. 53–66. Springer Nature. [DOI: 10.1007/978-981-95-9268-5_4](https://doi.org/10.1007/978-981-95-9268-5_4).

## Attribution and publication permissions

The source snapshot incorporates third-party libraries and may include adapted code. See `docs/ATTRIBUTION.md`. Confirm the origin and redistribution rights of adapted sections and obtain any necessary institutional approval before making the repository public. No open-source license has been assigned to this project pending confirmation; third-party libraries retain their respective licenses.
