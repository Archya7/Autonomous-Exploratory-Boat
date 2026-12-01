/* Autonomous Exploratory Boat | IIT Guwahati research internship, 2024
 * Portfolio refactor of the supplied June 2024 Arduino/Teensy firmware.
 * See README and CHANGELOG for attribution status, limitations and changes.
 * This revision has NOT been tested on the vehicle. Propulsion is inhibited.
 */
#include "constvars.h"
#include "cardlogger.h"
#include "miscfuncs.h"
#include "navigation.h"
#include "automode.h"
#include "manualmode.h"
#include "depthping.h"
#include "watersensors.h"
#include "powersense.h"
#include "obstacles.h"
#include "flowsensor.h"

void setup() {
  Serial.begin(9600);
  pinMode(STATUS_LED, OUTPUT);
  // Initialize ESCs to neutral before attempting peripheral initialization.
  portMotor.attach(PORT_MOTOR_PIN); starboardMotor.attach(STARBOARD_MOTOR_PIN);
  stopThrust();
  pinMode(RC_THROTTLE_PIN, INPUT); pinMode(RC_STEERING_PIN, INPUT); pinMode(RC_MODE_PIN, INPUT);
  Serial1.begin(9600); Serial2.begin(9600); Wire.begin();
  state.sdReady = SD.begin(SD_CHIP_SELECT);
  if (!readcard()) logFault(Fault::Route, "No valid route loaded");
  state.compassReady = magnetometer.begin() == 0;
  if (state.compassReady) {
    magnetometer.setOperationMode(BMM150_POWERMODE_NORMAL);
    magnetometer.setPresetMode(BMM150_PRESETMODE_HIGHACCURACY);
    magnetometer.setRate(BMM150_DATA_RATE_10HZ);
    magnetometer.setMeasurementXYZ();
  } else logFault(Fault::Compass, "Magnetometer initialization failed");
  state.sonarReady = ping.initialize();
  if (!state.sonarReady) logFault(Fault::Sonar, "Sonar initialization failed");
  temp_setup();
  obstacleSetup(); flowSetup();
  Serial.println("ASV controller initialized (propulsion inhibited in this revision)");
}

void loop() {
  navigate(); depthping(); obstacleSample(); flowSample(); powersense();
  int mode = 0;
  const bool receiverValid = readChannel(RC_MODE_PIN, 0, 100, mode);
  const bool previousMode = state.autonomous;
  state.autonomous = receiverValid && mode <= 50; // Original mode-switch convention.
  if (state.autonomous && !previousMode) state.lastGoodHeading = millis();
  // Optional drivers do not establish hardware safety. The neutral interlock
  // remains active, and missing/stale obstacle readings fail closed.
  if (!receiverValid || !PROPULSION_ENABLED || !OBSTACLE_SYSTEM_IMPLEMENTED || !obstacleClear()) stopThrust();
  else if (state.autonomous) automode();
  else manualmode();
  digitalWrite(STATUS_LED, state.autonomous ? HIGH : LOW);
  // Sensor and SD operations may block; this is not a real-time safety controller.
  waterSample(); blackboxwrite(); pingwrite();
}
