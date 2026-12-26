#pragma once
#include "MovingAverage.h"
#include "Sensor.h"
// MQ2 analog output, raw ADC value 0-4095.
class SmokeSensor : public Sensor {
 public:
  explicit SmokeSensor(int pin);
  float read() override;
  std::string unit() const override;
 private:
  int pin_;
  MovingAverage<int, 8> average_;
};
