#include "AlarmRule.h"
AlarmRule::AlarmRule(Sensor& temp, Actuator& alarm) : temp_(temp), alarm_(alarm) {}
void AlarmRule::apply() {
  alarm_.set(temp_.take().value() > 25 ? 1 : 0);
}
