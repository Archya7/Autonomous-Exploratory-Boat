#pragma once
#include <Arduino.h>
#include <SD.h>

// Teensy 4.1 assignments from the June 2024 firmware snapshot.
// Serial1: GPS (RX1 pin 0, TX1 pin 1); Serial2: Ping sonar (RX2 pin 7, TX2 pin 8).
// Wire: BMM150 magnetometer. Confirm actual wiring against the board pinout.
constexpr uint8_t PORT_MOTOR_PIN = 4;
constexpr uint8_t STARBOARD_MOTOR_PIN = 3;
constexpr uint8_t RC_THROTTLE_PIN = 20;
constexpr uint8_t RC_STEERING_PIN = 16;
constexpr uint8_t RC_MODE_PIN = 17;
constexpr uint8_t TDS_PIN = A12;
constexpr uint8_t TEMPERATURE_PIN = 28;
constexpr uint8_t STATUS_LED = 13;
constexpr int SD_CHIP_SELECT = BUILTIN_SDCARD;
