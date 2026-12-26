#pragma once
#include <DHT.h>
#include <memory>
#include "MovingAverage.h"
#include "Sensor.h"
class TemperatureSensor : public Sensor {
 public:
  explicit TemperatureSensor(std::shared_ptr<DHT> dht);
  float read() override;
  std::string unit() const override;
  int decimals() const override;
 private:
  std::shared_ptr<DHT> dht_;
  MovingAverage<float, 3> average_;
};
