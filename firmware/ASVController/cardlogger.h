#pragma once
#include "constvars.h"

// Rate-limit repeated diagnostics to avoid filling the card with identical messages.
enum class Fault : uint8_t { Gps, Heading, Compass, Sonar, SonarConfidence, Route, Rc, Temperature, Count };
inline void logFault(Fault fault, const char* message) {
  static uint32_t last[static_cast<int>(Fault::Count)]{};
  static bool seen[static_cast<int>(Fault::Count)]{};
  const auto index = static_cast<int>(fault);
  const uint32_t now = millis();
  if (seen[index] && now - last[index] < 5000) return;
  last[index] = now; seen[index] = true;
  Serial.println(message);
  if (!state.sdReady) return;
  File file = SD.open("errorlog.txt", FILE_WRITE);
  if (!file) return;
  file.print(now / 1000); file.print(", "); file.println(message); file.close();
}
inline void blackboxwrite() {
  const uint32_t now = millis();
  if (!state.sdReady || now - state.lastTelemetry < TELEMETRY_INTERVAL_MS) return;
  state.lastTelemetry = now;
  File f = SD.open("telemetry_v2.csv", FILE_WRITE);
  if (!f) return;
  if (f.size() == 0) f.println("time_s,auto,gps_valid,latitude_deg,longitude_deg,heading_deg,waypoint_index,port_pwm_us,starboard_pwm_us,tds_ppm,temp_c,flow_lpm,port_current_a,starboard_current_a,obstacle_1_cm,obstacle_2_cm,obstacle_3_cm");
  f.print(now / 1000); f.print(','); f.print(state.autonomous);
  f.print(',');
  f.print(state.gpsReady);
  f.print(',');
  if (state.gpsReady) f.print(state.latitude, 6);
  f.print(',');
  if (state.gpsReady) f.print(state.longitude, 6);
  f.print(',');
  if (state.headingReady) f.print(state.heading, 2);
  f.print(',');
  f.print(state.waypointIndex); f.print(','); f.print(state.portPwm);
  f.print(',');
  f.print(state.starboardPwm);
  f.print(',');
  if (state.waterReady) f.print(state.tdsPpm, 2);
  f.print(',');
  if (state.temperatureReady && isfinite(state.temperatureC)) f.print(state.temperatureC, 2);
  f.print(','); if (isfinite(state.flowLpm)) f.print(state.flowLpm, 3);
  f.print(','); if (isfinite(state.portCurrentA)) f.print(state.portCurrentA, 3);
  f.print(','); if (isfinite(state.starboardCurrentA)) f.print(state.starboardCurrentA, 3);
  for (int i=0;i<3;++i) {
    f.print(',');
    if (isfinite(state.obstacleCm[i]) && now-state.obstacleSampleMs[i] <= OBSTACLE_MAX_AGE_MS)
      f.print(state.obstacleCm[i], 1);
  }
  f.println(); f.close();
}
inline void pingwrite() {
  const uint32_t now = millis();
  // Only record a recent valid depth measurement alongside a valid GPS fix.
  if (!state.sdReady || !state.gpsReady || !state.depthReady ||
      now - state.lastDepthSample > 2000 || now - state.lastDepthLog < DEPTH_INTERVAL_MS) return;
  state.lastDepthLog = now;
  File f = SD.open("depthlog.csv", FILE_WRITE);
  if (!f) return;
  if (f.size() == 0) f.println("time_s,latitude_deg,longitude_deg,depth_mm");
  f.print(now / 1000); f.print(','); f.print(state.latitude, 6);
  f.print(',');
  f.print(state.longitude, 6); f.print(','); f.println(state.depthMm); f.close();
}
