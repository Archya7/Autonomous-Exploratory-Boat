#pragma once
// Optional generic drivers for later bench integration, NOT recovered 2024 firmware.
// No ultrasonic/flow wiring or calibration data were present in the supplied files.
// -1 denotes an unassigned digital pin. Check every assignment for conflicts.
// Teensy 4.1 GPIO and ADC inputs must not be exposed to 5 V signals.
constexpr bool ENABLE_ULTRASONIC = false;
constexpr int ULTRASONIC_TRIGGER[3] = {-1,-1,-1};
constexpr int ULTRASONIC_ECHO[3] = {-1,-1,-1};
constexpr double OBSTACLE_MIN_CM = 30.0; // Original numeric threshold; cm is an assumption.
constexpr uint32_t OBSTACLE_MAX_AGE_MS = 500;
constexpr uint32_t ULTRASONIC_PERIOD_MS = 60; // Sequential sampling to reduce acoustic crosstalk.
constexpr bool ENABLE_FLOW = false;
constexpr int FLOW_PIN = -1;
constexpr double FLOW_PULSES_PER_LITRE = 0.0; // Replace with measured calibration.
constexpr bool ENABLE_CURRENT = false;
constexpr int PORT_CURRENT_PIN = A11; // Original source assignments.
constexpr int STARBOARD_CURRENT_PIN = A10;
constexpr double PORT_ZERO_V = 0.0; // Measure at zero current.
constexpr double STARBOARD_ZERO_V = 0.0;
constexpr double PORT_V_PER_A = 0.0; // Measure gain before enabling.
constexpr double STARBOARD_V_PER_A = 0.0;
