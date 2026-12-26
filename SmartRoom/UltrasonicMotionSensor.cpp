#include "UltrasonicMotionSensor.h"
#include <Arduino.h>
#include "DeviceError.h"
UltrasonicMotionSensor::UltrasonicMotionSensor(int trig, int echo, float limitCm)
    : Sensor("motion", 0, 1), trig_(trig), echo_(echo), limit_(limitCm) {
  pinMode(trig_, OUTPUT);
  pinMode(echo_, INPUT);
}
float UltrasonicMotionSensor::read() {
  digitalWrite(trig_, LOW);
  delayMicroseconds(2);
  digitalWrite(trig_, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig_, LOW);
  const unsigned long us = pulseIn(echo_, HIGH, 25000);
  if (us == 0) throw DeviceError(name(), "sensor 'motion' not responding");
  return us * 0.0343f / 2 < limit_ ? 1 : 0;
}
std::string UltrasonicMotionSensor::unit() const { return ""; }
