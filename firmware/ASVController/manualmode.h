#pragma once
#include "miscfuncs.h"

inline void manualmode() {
  int throttle = 0, steering = 0;
  // Receiver convention: throttle is inverted, steering is not (as in the source).
  if (!readChannel(RC_THROTTLE_PIN, 100, -100, throttle) ||
      !readChannel(RC_STEERING_PIN, -100, 100, steering)) {
    stopThrust(); logFault(Fault::Rc, "Invalid RC input"); return;
  }
  writeThrust(asv::manualMix(throttle, steering, PWM_NEUTRAL, CRUISE_PWM));
}
