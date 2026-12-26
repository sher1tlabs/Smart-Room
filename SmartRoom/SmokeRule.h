#pragma once
#include "Actuator.h"
#include "Rule.h"
#include "Sensor.h"
// Buzzer and LED on while smoke is at or above the limit.
class SmokeRule : public Rule {
 public:
  SmokeRule(Sensor& smoke, Actuator& buzzer, Actuator& led, float limit);
  void apply() override;
 private:
  Sensor& smoke_;
  Actuator& buzzer_;
  Actuator& led_;
  float limit_;
};
