#pragma once
#include "constvars.h"

inline bool obstacleConfigured() {
  if (!ENABLE_ULTRASONIC) return false;
  for (int i=0; i<3; ++i) {
    if (ULTRASONIC_TRIGGER[i] < 0 || ULTRASONIC_ECHO[i] < 0) return false;
  }
  return true;
}
inline void obstacleSetup() {
  if (!obstacleConfigured()) return;
  for (int i=0; i<3; ++i) {
    pinMode(ULTRASONIC_TRIGGER[i], OUTPUT);
    digitalWrite(ULTRASONIC_TRIGGER[i], LOW);
    pinMode(ULTRASONIC_ECHO[i], INPUT);
  }
}
// Generic trigger/echo ultrasonic interface. Read one channel per interval to
// avoid simultaneous transmissions. Timeout or out-of-range data remain invalid.
inline void obstacleSample() {
  if (!obstacleConfigured()) return;
  static uint8_t index = 0;
  static uint32_t previous = 0;
  if (millis()-previous < ULTRASONIC_PERIOD_MS) return;
  previous = millis();
  const int trigger = ULTRASONIC_TRIGGER[index];
  digitalWrite(trigger, LOW); delayMicroseconds(2);
  digitalWrite(trigger, HIGH); delayMicroseconds(10); digitalWrite(trigger, LOW);
  const auto echo = pulseIn(ULTRASONIC_ECHO[index], HIGH, 25000UL);
  const double cm = asv::echoDistanceCm(echo);
  state.obstacleCm[index] = (cm >= 2 && cm <= 400) ? cm : NAN;
  state.obstacleSampleMs[index] = millis();
  index = (index+1)%3;
}
// Fail closed: all three samples must be recent, valid and clear.
inline bool obstacleClear() {
  if (!obstacleConfigured()) return false;
  for (int i=0; i<3; ++i) {
    if (!asv::clearObstacle(state.obstacleCm[i], millis()-state.obstacleSampleMs[i],
                            OBSTACLE_MIN_CM, OBSTACLE_MAX_AGE_MS)) return false;
  }
  return true;
}
