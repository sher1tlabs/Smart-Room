#include "SerialLink.h"
#include <Arduino.h>
#include "Actuator.h"
#include "Sensor.h"
#include "Station.h"
void SerialLink::begin() {
  Serial.begin(115200);
  Serial.printf("Ready: %d sensors, %d actuators\n", Sensor::count(), Actuator::count());
}
void SerialLink::poll(Station& station) {
  while (Serial.available()) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\n') {
      Serial.println(station.handle(line_).c_str());
      line_.clear();
    } else if (c != '\r' && line_.size() < 80) {
      line_ += c;
    }
  }
}
