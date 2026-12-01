#pragma once
#include "cardlogger.h"

inline void depthping() {
  if (!state.sonarReady || !ping.update()) return;
  // Ping reports distance in millimetres; reject readings below historical confidence threshold.
  if (ping.confidence() < 10 || ping.distance() == 0) {
    state.depthReady = false; logFault(Fault::SonarConfidence, "Invalid/low confidence sonar reading"); return;
  }
  state.depthMm = ping.distance(); state.lastDepthSample = millis(); state.depthReady = true;
}
