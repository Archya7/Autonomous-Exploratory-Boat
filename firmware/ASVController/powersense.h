#pragma once
#include "constvars.h"

// Generic linear analog current measurement. Both channels require calibration
// and verified 3.3 V-compatible analog circuitry. Not an overcurrent protector.
inline double sampleCurrent(int pin, double zeroV, double gain) {
  if (!(gain > 0)) return NAN;
  uint32_t sum = 0;
  for (int i=0; i<20; ++i) sum += analogRead(pin);
  const double volts = (sum/20.0)*3.3/1023.0; // 10-bit ADC, as configured in temp_setup().
  if (volts <= 0 || volts >= 3.3) return NAN; // Reject saturated ADC readings.
  return asv::currentAmps(volts, zeroV, gain);
}
inline void powersense() {
  if (!ENABLE_CURRENT) return;
  state.portCurrentA = sampleCurrent(PORT_CURRENT_PIN, PORT_ZERO_V, PORT_V_PER_A);
  state.starboardCurrentA = sampleCurrent(STARBOARD_CURRENT_PIN, STARBOARD_ZERO_V, STARBOARD_V_PER_A);
}
