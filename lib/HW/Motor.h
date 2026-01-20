#pragma once

#include <Arduino.h>

#include "pins.h"
#include "config_defaults.h"
#include <Prefs.h>  // Settings, HomingData

// Forward-declare so anything including Motor.h does NOT need TMCStepper headers.
class TMC2209Stepper;

struct HomeResult {
  bool ok = false;
  int32_t travelSteps = 0;
};

// Motor wrapper for TMC2209 (STEP/DIR + UART config)
class Motor {
public:
  void begin(const Settings& s);

  // Active-LOW enable on most TMC modules
  void enable(bool on);

  void setDirection(bool forward);

  // Single STEP pulse (hi then low). Defaults are conservative.
  void stepPulse(uint16_t hiUs = 2, uint16_t loUs = 2);

  // Simple jog: emit one step in dir at the given delay.
  void jogSteps(int dir, uint32_t stepDelayUs);

  // StallGuard homing to both ends.
  HomeResult homeBothEnds(uint8_t sgThrs = cfg::DEFAULT_SGTHRS,
                          int sgResultStall = cfg::DEFAULT_STALL_SG_RESULT);

  void setMicrosteps(uint16_t microsteps);
  void setRMSCurrentmA(uint16_t mA);
  void setInvertDir(bool inv);

  // Access underlying driver if needed
  TMC2209Stepper* driver() { return _driver; }

private:
  void applyStallConfig(uint8_t sgThrs);

  HardwareSerial _tmcSerial = HardwareSerial(cfg::TMC_UART_PORT);
  TMC2209Stepper* _driver = nullptr;

  uint16_t _microsteps = cfg::DEFAULT_MICROSTEPS;
  uint16_t _rmsCurrentmA = cfg::DEFAULT_RMS_CURRENT_MA;
  bool _invertDir = false;
};
