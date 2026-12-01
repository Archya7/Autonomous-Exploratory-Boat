#pragma once
#include "cardlogger.h"

inline void temp_setup() {
  temperatureSensors.begin();
  state.temperatureReady = temperatureSensors.getAddress(temperatureAddress, 0);
  if (state.temperatureReady) temperatureSensors.setResolution(temperatureAddress, 9);
  else logFault(Fault::Temperature, "Temperature sensor not found");
  gravityTds.setPin(TDS_PIN);
  // Teensy 4.1 analog inputs are 3.3 V. The original 5 V setting was for a different ADC assumption.
  // Confirm sensor output voltage and calibration before connecting hardware.
  analogReadResolution(10);
  gravityTds.setAref(3.3);
  gravityTds.setAdcRange(1024);
  gravityTds.begin();
}
inline void waterSample() {
  state.waterReady = false;
  if (!state.temperatureReady) return;
  temperatureSensors.requestTemperatures();
  const float value = temperatureSensors.getTempC(temperatureAddress);
  if (value == DEVICE_DISCONNECTED_C || !isfinite(value)) {
    state.temperatureC = NAN; logFault(Fault::Temperature, "Invalid temperature reading"); return;
  }
  state.temperatureC = value;
  // Correct the TDS calculation for measured water temperature using the library.
  gravityTds.setTemperature(value); gravityTds.update();
  state.tdsPpm = gravityTds.getTdsValue();
  state.waterReady = isfinite(state.tdsPpm) && state.tdsPpm >= 0;
}
