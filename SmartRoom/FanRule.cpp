#include "FanRule.h"
FanRule::FanRule(Sensor& temp, Actuator& fan) : temp_(temp), fan_(fan) {}
void FanRule::apply() {
  const float t = temp_.take().value();
  if (t > 25) fan_.set(1);
  else if (t < 23) fan_.set(0);
}
