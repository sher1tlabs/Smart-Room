#pragma once
#include "Actuator.h"
// Brightness 0-100.
class PwmActuator : public Actuator {
 public:
  explicit PwmActuator(const std::string& name);
  void set(float value) override;
  std::string state() const override;
  float onValue() const override;
 protected:
  virtual void write(int percent) = 0;
 private:
  int percent_ = 0;
};
