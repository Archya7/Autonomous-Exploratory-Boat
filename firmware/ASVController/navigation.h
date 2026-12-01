#pragma once
#include "constvars.h"
#include "cardlogger.h"

inline void navigate() {
  // Feed the NMEA parser; use fix age instead of treating any old fix as valid.
  while (Serial1.available()) gps.encode(Serial1.read());
  state.gpsReady = gps.location.isValid() && gps.location.age() <= GPS_MAX_AGE_MS;
  if (state.gpsReady) {
    state.latitude = gps.location.lat(); state.longitude = gps.location.lng();
  } else logFault(Fault::Gps, "GPS fix absent or stale");
  state.headingReady = false;
  if (!state.compassReady) return;
  const auto magnetic = magnetometer.getGeomagneticData();
  if (!isfinite(magnetic.x) || !isfinite(magnetic.y) || (magnetic.x == 0 && magnetic.y == 0)) return;
  // Planar magnetometer heading; mounting orientation and magnetic calibration matter.
  state.heading = asv::wrapHeading(atan2(-magnetic.y, magnetic.x) * 180.0 / PI + HEADING_OFFSET_DEG);
  state.headingReady = true;
}
