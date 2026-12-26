#include "DigitalActuator.h"
DigitalActuator::DigitalActuator(const std::string& name, unsigned long warnAfterMs)
    : Actuator(name), warnAfter_(warnAfterMs) {}
void DigitalActuator::set(float value) {
  if (value != 0 && value != 1) reject(value);
  on_ = value == 1;
  if (!on_) timing_ = late_ = false;
  write(on_);
}
std::string DigitalActuator::state() const { return on_ ? "ON" : "OFF"; }
float DigitalActuator::onValue() const { return 1; }
void DigitalActuator::update(unsigned long now) {
  if (!on_ || warnAfter_ == 0) return;
  if (!timing_) { timing_ = true; since_ = now; }
  if (now - since_ >= warnAfter_) late_ = true;
}
std::string DigitalActuator::warning() const {
  return late_ ? name() + " not acknowledged" : "";
}
