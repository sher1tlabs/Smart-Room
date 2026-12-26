#pragma once
#include "Actuator.h"
#include "Rule.h"
#include "Sensor.h"
// LED is on above 23 C and off otherwise.
class TempLedRule : public Rule {
 public:
  TempLedRule(Sensor& temp, Actuator& led);
  void apply() override;
 private:
  Sensor& temp_;
  Actuator& led_;
};
