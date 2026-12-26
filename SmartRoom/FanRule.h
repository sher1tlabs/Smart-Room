#pragma once
#include "Actuator.h"
#include "Rule.h"
#include "Sensor.h"
// On above 25 C, off below 23 C.
class FanRule : public Rule {
 public:
  FanRule(Sensor& temp, Actuator& fan);
  void apply() override;
 private:
  Sensor& temp_;
  Actuator& fan_;
};
