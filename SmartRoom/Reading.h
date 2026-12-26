#pragma once
#include <ostream>
#include <string>
// One named value, printed as name=value.
class Reading {
 public:
  Reading(const std::string& name, float value, int decimals);
  float value() const;
  friend std::ostream& operator<<(std::ostream& out, const Reading& r);
 private:
  std::string name_;
  float value_;
  int decimals_;
};
