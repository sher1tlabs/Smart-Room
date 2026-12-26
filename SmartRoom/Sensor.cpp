#include "Sensor.h"
#include <sstream>
#include "DeviceError.h"
int Sensor::count_ = 0;
Sensor::Sensor(const std::string& name, float min, float max)
    : name_(name), min_(min), max_(max) { ++count_; }
Sensor::~Sensor() { --count_; }
int Sensor::decimals() const { return 0; }
const std::string& Sensor::name() const { return name_; }
int Sensor::count() { return count_; }
Reading Sensor::take() {
  const float v = read();
  if (!(v >= min_ && v <= max_)) {
    std::ostringstream msg;
    msg << "sensor '" << name_ << "' value out of range: " << v;
    throw DeviceError(name_, msg.str());
  }
  return Reading(name_, v, decimals());
}
