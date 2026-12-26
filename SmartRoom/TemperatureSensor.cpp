#include "TemperatureSensor.h"
#include <cmath>
#include "DeviceError.h"
TemperatureSensor::TemperatureSensor(std::shared_ptr<DHT> dht)
    : Sensor("temp", -40, 80), dht_(dht) {}
float TemperatureSensor::read() {
  const float t = dht_->readTemperature();
  if (std::isnan(t)) throw DeviceError(name(), "sensor 'temp' not responding");
  return average_.add(t);
}
std::string TemperatureSensor::unit() const { return "C"; }
int TemperatureSensor::decimals() const { return 1; }
