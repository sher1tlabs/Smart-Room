#include "DigitalOutput.h"
#include <Arduino.h>
DigitalOutput::DigitalOutput(const std::string& name, int pin, bool activeLow, unsigned long warnAfterMs)
    : DigitalActuator(name, warnAfterMs), pin_(pin), activeLow_(activeLow) {
  digitalWrite(pin_, activeLow_ ? HIGH : LOW);
  pinMode(pin_, OUTPUT);
}
void DigitalOutput::write(bool on) { digitalWrite(pin_, on != activeLow_ ? HIGH : LOW); }
