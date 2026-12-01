#pragma once
#include "miscfuncs.h"

inline void automode() {
  if (!state.gpsReady || !state.headingReady || state.missionComplete ||
      state.waypointIndex >= state.waypointCount) { stopThrust(); return; }
  const Waypoint target = state.waypoints[state.waypointIndex];
  state.distanceM = TinyGPSPlus::distanceBetween(state.latitude, state.longitude, target.latitude, target.longitude);
  // Advance on arrival; finish the mission in neutral rather than circling the final point.
  if (state.distanceM < ARRIVAL_RADIUS_M) {
    ++state.waypointIndex;
    state.missionComplete = state.waypointIndex >= state.waypointCount;
    stopThrust(); return;
  }
  // TinyGPSPlus computes the geographic bearing; project logic turns it into a thrust command.
  state.targetHeading = TinyGPSPlus::courseTo(state.latitude, state.longitude, target.latitude, target.longitude);
  state.headingDifference = asv::headingError(state.heading, state.targetHeading);
  if (fabs(state.headingDifference) < HEADING_DEADBAND_DEG) state.lastGoodHeading = millis();
  if (millis() - state.lastGoodHeading > 60000UL) logFault(Fault::Heading, "Target heading not reached");
  adjustpwm(asv::headingMix(state.headingDifference, PWM_NEUTRAL, CRUISE_PWM, STEERING_GAIN, HEADING_DEADBAND_DEG));
}
