#include "LightSensor.h"
#include <Arduino.h>
LightSensor::LightSensor(int pin, int rawDark, int rawBright)
    : Sensor("light", 0, 100), pin_(pin), dark_(rawDark), bright_(rawBright) {}
float LightSensor::read() {
  const int raw = average_.add(analogRead(pin_));
  return (raw - dark_) * 100.0f / (bright_ - dark_);
}
std::string LightSensor::unit() const { return "%"; }
