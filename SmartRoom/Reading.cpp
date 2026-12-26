#include "Reading.h"
#include <iomanip>
Reading::Reading(const std::string& name, float value, int decimals)
    : name_(name), value_(value), decimals_(decimals) {}
float Reading::value() const { return value_; }
std::ostream& operator<<(std::ostream& out, const Reading& r) {
  return out << r.name_ << '=' << std::fixed << std::setprecision(r.decimals_) << r.value_;
}
