#pragma once
#include "Actuator.h"
#include "Rule.h"
#include "Sensor.h"
// Motion: lamp 100. No motion: lamp 0.
class LightRule : public Rule {
 public:
  LightRule(Sensor& motion, Sensor& light, Actuator& lamp, const unsigned long& now);
  void apply() override;
 private:
  Sensor& motion_;
  Sensor& light_;
  Actuator& lamp_;
  const unsigned long& now_;
  unsigned long lastMotion_ = 0;
};
