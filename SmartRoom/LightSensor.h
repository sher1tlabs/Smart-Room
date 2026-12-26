#pragma once
#include "MovingAverage.h"
#include "Sensor.h"
class LightSensor : public Sensor {
 public:
  LightSensor(int pin, int rawDark, int rawBright);
  float read() override;
  std::string unit() const override;
 private:
  int pin_, dark_, bright_;
  MovingAverage<int, 8> average_;
};
