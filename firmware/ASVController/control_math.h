#pragma once
#include <cmath>

// Pure control calculations, independent of Arduino hardware, for host tests.
namespace asv {
inline int clampInt(int value, int low, int high) {
  return value < low ? low : (value > high ? high : value);
}
inline double wrapHeading(double degrees) {
  double value = std::fmod(degrees, 360.0);
  return value < 0 ? value + 360.0 : value;
}
// Positive error means current heading exceeds target heading. Use the shortest turn.
inline double headingError(double current, double target) {
  return wrapHeading(current - target + 180.0) - 180.0;
}
struct Thrust { int port; int starboard; };  // Logical PWM, before motor polarity mapping.
inline Thrust headingMix(double error, int neutral, int cruise, double gain, double deadband) {
  if (std::fabs(error) < deadband) return {cruise, cruise};
  const int reduction = static_cast<int>(gain * std::fabs(error) / 90.0 * (cruise - neutral));
  const int reduced = clampInt(cruise - reduction, neutral, cruise);
  return error >= 0 ? Thrust{reduced, cruise} : Thrust{cruise, reduced};
}
// Preserve the original forward/reverse and differential-steering convention,
// but cap both channels at the requested throttle rather than extrapolating map().
inline Thrust manualMix(int throttle, int steering, int neutral, int maxForward) {
  throttle = clampInt(throttle, -100, 100);
  steering = clampInt(steering, -100, 100);
  if (std::abs(throttle) < 10) throttle = 0;
  if (std::abs(steering) < 10) steering = 0;
  if (throttle < 0) steering = -steering;
  const int span = (maxForward - neutral) * std::abs(throttle) / 100;
  const int left = neutral + span * (100 + (steering < 0 ? steering : 0)) / 100;
  const int right = neutral + span * (100 - (steering > 0 ? steering : 0)) / 100;
  return throttle >= 0 ? Thrust{left, right} : Thrust{2 * neutral - right, 2 * neutral - left};
}
inline int stepToward(int previous, int target, int step) {
  return previous + clampInt(target - previous, -step, step);
}
}  // namespace asv
