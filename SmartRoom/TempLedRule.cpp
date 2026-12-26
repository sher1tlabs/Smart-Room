#include "TempLedRule.h"
TempLedRule::TempLedRule(Sensor& temp, Actuator& led) : temp_(temp), led_(led) {}
void TempLedRule::apply() {
  led_.set(temp_.take().value() > 23 ? 1 : 0);
}
