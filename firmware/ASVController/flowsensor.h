#pragma once
#include "constvars.h"

// Generic pulse-output flowmeter; the actual sensor transfer function was not supplied.
// The interrupt counts pulses only. Conversion runs in the normal loop.
volatile uint32_t flowPulses = 0;
uint32_t flowWindowStart = 0;
inline void countFlowPulse() { ++flowPulses; }
inline bool flowConfigured() {
  return ENABLE_FLOW && FLOW_PIN >= 0 && FLOW_PULSES_PER_LITRE > 0;
}
inline void flowSetup() {
  if (!flowConfigured()) return;
  pinMode(FLOW_PIN, INPUT_PULLUP);
  flowWindowStart = millis();
  attachInterrupt(digitalPinToInterrupt(FLOW_PIN), countFlowPulse, FALLING);
}
inline void flowSample() {
  if (!flowConfigured()) { state.flowLpm = NAN; return; }
  const uint32_t now = millis();
  const uint32_t elapsed = now-flowWindowStart;
  if (elapsed < 1000) return;
  // Atomic copy/reset prevents a concurrent interrupt from losing a pulse.
  noInterrupts(); const uint32_t pulses = flowPulses; flowPulses = 0; interrupts();
  flowWindowStart = now;
  state.flowLpm = asv::flowLitresPerMinute(pulses, elapsed, FLOW_PULSES_PER_LITRE);
  // L/min through the sensor is not river velocity; that requires a separate calibration.
}
