#pragma once
#include "Actuator.h"
#include "Rule.h"
#include "Sensor.h"
// Alarm is on above 25 C and off otherwise (AUTO mode).
class AlarmRule : public Rule {
 public:
  AlarmRule(Sensor& temp, Actuator& alarm);
  void apply() override;
 private:
  Sensor& temp_;
  Actuator& alarm_;
};
