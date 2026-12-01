#include "../firmware/ASVController/sensor_math.h"
#include <cassert>
#include <iostream>
int main() {
  using namespace asv;
  assert(std::isnan(echoDistanceCm(0)));
  assert(std::fabs(echoDistanceCm(1000)-17.15)<1e-9);
  assert(std::isnan(flowLitresPerMinute(10,1000,0)));
  assert(std::isnan(flowLitresPerMinute(10,0,450)));
  assert(flowLitresPerMinute(0,1000,450)==0);
  assert(flowLitresPerMinute(450,60000,450)==1);
  assert(std::isnan(currentAmps(1.6,1.5,0)));
  assert(std::fabs(currentAmps(1.6,1.5,0.1)-1)<1e-9);
  assert(!clearObstacle(NAN,0,30,500));
  assert(!clearObstacle(29,0,30,500));
  assert(!clearObstacle(50,501,30,500));
  assert(clearObstacle(50,499,30,500));
  std::cout << "PASS: echo conversion, pulse-flow calculation, current calibration, stale/invalid obstacle rejection.\n";
}
