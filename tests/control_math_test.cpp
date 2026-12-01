#include "../firmware/ASVController/control_math.h"
#include <cassert>
#include <iostream>

int main() {
  using namespace asv;
  assert(wrapHeading(-10) == 350);
  assert(wrapHeading(360) == 0);
  assert(headingError(350, 10) == -20);
  assert(headingError(10, 350) == 20);
  assert(headingError(180, 0) == -180);
  auto t = headingMix(0, 1500, 1780, 2, 10);
  assert(t.port == 1780 && t.starboard == 1780);
  t = headingMix(20, 1500, 1780, 2, 10);
  assert(t.port < t.starboard);
  t = headingMix(-20, 1500, 1780, 2, 10);
  assert(t.port > t.starboard);
  for (int e = -180; e <= 180; ++e) {
    t = headingMix(e, 1500, 1780, 2, 10);
    assert(t.port >= 1500 && t.port <= 1780);
    assert(t.starboard >= 1500 && t.starboard <= 1780);
  }
  t = manualMix(0, 100, 1500, 1780);
  assert(t.port == 1500 && t.starboard == 1500);
  t = manualMix(100, 0, 1500, 1780);
  assert(t.port == 1780 && t.starboard == 1780);
  t = manualMix(-100, 0, 1500, 1780);
  assert(t.port == 1220 && t.starboard == 1220);
  for (int throttle = -100; throttle <= 100; ++throttle) {
    for (int steering = -100; steering <= 100; ++steering) {
      t = manualMix(throttle, steering, 1500, 1780);
      assert(t.port >= 1220 && t.port <= 1780);
      assert(t.starboard >= 1220 && t.starboard <= 1780);
      const int bound = std::abs(throttle) * 280 / 100;
      assert(std::abs(t.port - 1500) <= bound);
      assert(std::abs(t.starboard - 1500) <= bound);
    }
  }
  assert(stepToward(1500, 1700, 5) == 1505);
  assert(stepToward(1700, 1500, 5) == 1695);
  assert(stepToward(1500, 1502, 5) == 1502);
  std::cout << "PASS: angle wrapping, heading correction, thrust limits, manual mixing and PWM rate steps.\n";
}
