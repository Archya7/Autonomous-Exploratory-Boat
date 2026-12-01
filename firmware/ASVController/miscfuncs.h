#pragma once
#include "constvars.h"
#include "cardlogger.h"
#include <cstdlib>
#include <cctype>

// Read one nonempty numeric line; reject overflow, malformed input and EOF.
inline bool readNumber(File& file, double& number) {
  char line[40]; size_t length = 0;
  while (file.available()) {
    const int c = file.read();
    if (c == '\r') continue;
    if (c == '\n') { if (length) break; else continue; }
    if (c < 0 || length >= sizeof(line) - 1) return false;
    line[length++] = static_cast<char>(c);
  }
  if (!length) return false;
  line[length] = '\0'; char* end = nullptr;
  number = std::strtod(line, &end);
  if (end == line || !isfinite(number)) return false;
  while (*end && isspace(static_cast<unsigned char>(*end))) ++end;
  return *end == '\0';
}
// Documented route format: count, then alternating latitude/longitude lines.
// The original reader's metadata slot was ambiguous; no old route file was supplied.
inline bool readcard() {
  state.waypointCount = 0; state.waypointIndex = 0;
  if (!state.sdReady) return false;
  File f = SD.open("COORDS.txt", FILE_READ);
  if (!f) return false;
  double count = 0;
  if (!readNumber(f, count) || count < 1 || count > MAX_WAYPOINTS || floor(count) != count) {
    f.close(); return false;
  }
  for (uint8_t n = 0; n < static_cast<uint8_t>(count); ++n) {
    double lat, lon;
    if (!readNumber(f, lat) || !readNumber(f, lon) || fabs(lat) > 90 || fabs(lon) > 180) {
      f.close(); return false;
    }
    state.waypoints[n] = {lat, lon};
  }
  while (f.available()) {
    const int c = f.read();
    if (c >= 0 && !isspace(static_cast<unsigned char>(c))) { f.close(); return false; }
  }
  f.close(); state.waypointCount = static_cast<uint8_t>(count); return true;
}
// Convert logical PWM to electrical PWM. The starboard motor is reversed in the source.
inline void writeThrust(asv::Thrust command) {
  if (!PROPULSION_ENABLED || !OBSTACLE_SYSTEM_IMPLEMENTED) command = {PWM_NEUTRAL, PWM_NEUTRAL};
  state.portPwm = asv::clampInt(command.port, PWM_MIN, PWM_MAX);
  state.starboardPwm = asv::clampInt(command.starboard, PWM_MIN, PWM_MAX);
  portMotor.writeMicroseconds(state.portPwm);
  starboardMotor.writeMicroseconds(2 * PWM_NEUTRAL - state.starboardPwm);
}
inline void stopThrust() { writeThrust({PWM_NEUTRAL, PWM_NEUTRAL}); }
inline void adjustpwm(asv::Thrust target) {
  const uint32_t now = millis();
  if (now - state.lastPwmUpdate < PWM_INTERVAL_MS) return;
  state.lastPwmUpdate = now;
  writeThrust({asv::stepToward(state.portPwm, target.port, PWM_STEP_US),
               asv::stepToward(state.starboardPwm, target.starboard, PWM_STEP_US)});
}
// Bound pulseIn waiting time; invalid receiver input must never select auto mode.
inline bool readChannel(uint8_t pin, int low, int high, int& value) {
  const unsigned long pulse = pulseIn(pin, HIGH, 25000UL);
  if (pulse < 900 || pulse > 2100) return false;
  value = map(asv::clampInt(static_cast<int>(pulse), 1100, 1900), 1100, 1900, low, high);
  return true;
}
