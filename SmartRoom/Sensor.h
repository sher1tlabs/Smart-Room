#pragma once
#include <string>
#include "Reading.h"
class Sensor {
 public:
  Sensor(const std::string& name, float min, float max);
  virtual ~Sensor();
  virtual float read() = 0;               // throws DeviceError if no response
  virtual std::string unit() const = 0;
  virtual int decimals() const;
  const std::string& name() const;
  Reading take();                         // read() plus range check
  static int count();
 private:
  std::string name_;
  float min_, max_;
  static int count_;
};
