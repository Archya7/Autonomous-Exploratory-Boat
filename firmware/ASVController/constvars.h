#pragma once
#include <Arduino.h>
#include <SD.h>
#include <SPI.h>
#include <Wire.h>
#include <Servo.h>
#include <TinyGPSPlus.h>
#include <DFRobot_BMM150.h>
#include <ping1d.h>
#include <GravityTDS.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include "pindefinitions.h"
#include "control_math.h"
#include "sensor_config.h"
#include "sensor_math.h"

// Configuration: source values retained unless noted in docs/CHANGELOG.md.
constexpr int PWM_NEUTRAL = 1500;
constexpr int PWM_MAX = 1900;
constexpr int PWM_MIN = 1100;
constexpr double THROTTLE_LIMIT = 0.7;
constexpr int CRUISE_PWM = PWM_NEUTRAL + int((PWM_MAX - PWM_NEUTRAL) * THROTTLE_LIMIT);
constexpr double STEERING_GAIN = 2.0;
constexpr double HEADING_DEADBAND_DEG = 10.0;
constexpr double ARRIVAL_RADIUS_M = 5.0;
constexpr int PWM_STEP_US = 5;
constexpr uint32_t PWM_INTERVAL_MS = 10;
constexpr uint32_t GPS_MAX_AGE_MS = 2000;  // New conservative validity threshold.
constexpr uint32_t TELEMETRY_INTERVAL_MS = 1000;
constexpr uint32_t DEPTH_INTERVAL_MS = 30000;
constexpr uint8_t MAX_WAYPOINTS = 25;
constexpr double HEADING_OFFSET_DEG = 0.02; // Historical offset; calibration required.
// Optional sensor drivers are unverified; keep motor outputs inhibited.
constexpr bool PROPULSION_ENABLED = false;
constexpr bool OBSTACLE_SYSTEM_IMPLEMENTED = false; // Hardware validation not established.

struct Waypoint { double latitude; double longitude; };
struct State {
  bool sdReady = false, compassReady = false, sonarReady = false, temperatureReady = false;
  bool gpsReady = false, headingReady = false, depthReady = false, waterReady = false;
  bool autonomous = false, missionComplete = false;
  double latitude = 0, longitude = 0, heading = 0;
  double targetHeading = 0, headingDifference = 0, distanceM = 0;
  float temperatureC = NAN, tdsPpm = NAN;
  double obstacleCm[3] = {NAN, NAN, NAN};
  uint32_t obstacleSampleMs[3] = {};
  double flowLpm = NAN, portCurrentA = NAN, starboardCurrentA = NAN;
  uint32_t depthMm = 0;
  uint32_t lastDepthSample = 0;
  uint8_t waypointCount = 0, waypointIndex = 0;
  Waypoint waypoints[MAX_WAYPOINTS]{};
  int portPwm = PWM_NEUTRAL, starboardPwm = PWM_NEUTRAL;
  uint32_t lastPwmUpdate = 0, lastGoodHeading = 0;
  uint32_t lastTelemetry = 0, lastDepthLog = 0;
};
// This project uses header modules included by a single Arduino sketch.
State state;
TinyGPSPlus gps;
DFRobot_BMM150_I2C magnetometer(&Wire, I2C_ADDRESS_4);
Ping1D ping{Serial2};
GravityTDS gravityTds;
OneWire oneWire(TEMPERATURE_PIN);
DallasTemperature temperatureSensors(&oneWire);
DeviceAddress temperatureAddress;
Servo portMotor, starboardMotor;
