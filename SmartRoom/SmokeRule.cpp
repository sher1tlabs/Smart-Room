#include "SmokeRule.h"
SmokeRule::SmokeRule(Sensor& smoke, Actuator& buzzer, Actuator& led, float limit)
    : smoke_(smoke), buzzer_(buzzer), led_(led), limit_(limit) {}
void SmokeRule::apply() {
  const float on = smoke_.take().value() >= limit_ ? 1 : 0;
  buzzer_.set(on);
  led_.set(on);
}
