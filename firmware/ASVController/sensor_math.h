#pragma once
#include <cmath>
#include <cstdint>

namespace asv {
// A zero-duration echo is a timeout, not a valid zero-distance measurement.
inline double echoDistanceCm(uint32_t durationUs) {
  return durationUs ? durationUs * 0.0343 / 2.0 : NAN;
}
// A pulse count can represent volumetric flow only after calibration in pulses/L.
inline double flowLitresPerMinute(uint32_t pulses, uint32_t elapsedMs, double pulsesPerLitre) {
  if (!elapsedMs || !std::isfinite(pulsesPerLitre) || pulsesPerLitre <= 0) return NAN;
  return 60000.0 * pulses / (elapsedMs * pulsesPerLitre);
}
// Generic linear analog current sensor calibration: signed current in amperes.
inline double currentAmps(double voltage, double zeroVoltage, double voltsPerAmp) {
  if (!std::isfinite(voltage) || !std::isfinite(zeroVoltage) ||
      !std::isfinite(voltsPerAmp) || voltsPerAmp <= 0) return NAN;
  return (voltage - zeroVoltage) / voltsPerAmp;
}
inline bool clearObstacle(double cm, uint32_t ageMs, double minimumCm, uint32_t maxAgeMs) {
  return std::isfinite(cm) && cm >= minimumCm && ageMs <= maxAgeMs;
}
}
