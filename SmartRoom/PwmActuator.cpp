#include "PwmActuator.h"
PwmActuator::PwmActuator(const std::string& name) : Actuator(name) {}
void PwmActuator::set(float value) {
  if (!(value >= 0 && value <= 100)) reject(value);
  percent_ = static_cast<int>(value);
  write(percent_);
}
std::string PwmActuator::state() const { return std::to_string(percent_); }
float PwmActuator::onValue() const { return 100; }
