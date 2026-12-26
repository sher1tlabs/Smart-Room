#include "HumiditySensor.h"
#include <cmath>
#include "DeviceError.h"
HumiditySensor::HumiditySensor(std::shared_ptr<DHT> dht) : Sensor("humidity", 0, 100), dht_(dht) {}
float HumiditySensor::read() {
  const float h = dht_->readHumidity();
  if (std::isnan(h)) throw DeviceError(name(), "sensor 'humidity' not responding");
  return h;
}
std::string HumiditySensor::unit() const { return "%"; }
