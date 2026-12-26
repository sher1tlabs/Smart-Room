#pragma once
#include "DigitalActuator.h"
class DigitalOutput : public DigitalActuator {
 public:
  DigitalOutput(const std::string& name, int pin, bool activeLow, unsigned long warnAfterMs = 0);
 protected:
  void write(bool on) override;
 private:
  int pin_;
  bool activeLow_;
};
