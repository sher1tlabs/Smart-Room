#include "SmokeSensor.h"
#include <Arduino.h>
SmokeSensor::SmokeSensor(int pin) : Sensor("smoke", 0, 4095), pin_(pin) {}
float SmokeSensor::read() { return average_.add(analogRead(pin_)); }
std::string SmokeSensor::unit() const { return "raw"; }
