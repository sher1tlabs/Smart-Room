#include "Actuator.h"
#include <sstream>
#include "DeviceError.h"
int Actuator::count_ = 0;
Actuator::Actuator(const std::string& name) : name_(name) { ++count_; }
Actuator::~Actuator() { --count_; }
void Actuator::update(unsigned long) {}
std::string Actuator::warning() const { return ""; }
const std::string& Actuator::name() const { return name_; }
int Actuator::count() { return count_; }
void Actuator::reject(float value) const {
  std::ostringstream msg;
  msg << "value out of range: " << value;
  throw DeviceError(name_, msg.str());
}
