#pragma once
#include "Sensor.h"
// Stands in for a PIR: 1 while something is closer than the limit.
class UltrasonicMotionSensor : public Sensor {
 public:
  UltrasonicMotionSensor(int trig, int echo, float limitCm);
  float read() override;
  std::string unit() const override;
 private:
  int trig_, echo_;
  float limit_;
};
