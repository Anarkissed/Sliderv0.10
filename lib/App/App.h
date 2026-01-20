#pragma once

#include <Arduino.h>

#include <BMPCC.h>
#include <AS5600.h>
#include <Display.h>
#include <Input.h>
#include <Motor.h>
#include <Prefs.h>
#include <UIRenderer.h>
#include <UIState.h>

class App {
public:
  void begin();
  void tick();

private:
  // Persistent
  Prefs _prefs;
  Settings _settings;
  HomingData _home;

  // Hardware
  Input _input;
  AS5600 _as5600;
  Display _display;
  Motor _motor;

  // UI + BLE
  UIRenderer _renderer;
  UIState _ui;
  BMPCC _bmpcc;

  // Runtime
  uint32_t _lastRenderMs = 0;
  bool _running = false;
  int32_t _runTotalSteps = 0;
  int32_t _runDoneSteps = 0;
  bool _runForward = true;

  void handleInput(const InputFrame& in);
  void handleMain(const InputFrame& in);
  void handleSettings(const InputFrame& in);

  void startTestJog();
  void tickTestJog();

  void goMain();
  void saveSettings();
};
