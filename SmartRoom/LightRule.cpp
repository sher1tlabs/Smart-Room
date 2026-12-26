#include "LightRule.h"
LightRule::LightRule(Sensor& motion, Sensor& light, Actuator& lamp, const unsigned long& now)
    : motion_(motion), light_(light), lamp_(lamp), now_(now) {}
void LightRule::apply() {
  lamp_.set(motion_.take().value() == 1 ? 100 : 0);
}
