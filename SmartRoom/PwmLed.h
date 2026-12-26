#pragma once
#include "PwmActuator.h"
class PwmLed : public PwmActuator {
 public:
  PwmLed(const std::string& name, int pin);
 protected:
  void write(int percent) override;
 private:
  int pin_;
};
