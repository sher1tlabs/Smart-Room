#pragma once
#include <DHT.h>
#include <memory>
#include "Sensor.h"
class HumiditySensor : public Sensor {
 public:
  explicit HumiditySensor(std::shared_ptr<DHT> dht);
  float read() override;
  std::string unit() const override;
 private:
  std::shared_ptr<DHT> dht_;
};
