#include "PwmLed.h"
#include <Arduino.h>
PwmLed::PwmLed(const std::string& name, int pin) : PwmActuator(name), pin_(pin) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(pin_, 5000, 8);
#else
  ledcSetup(0, 5000, 8);
  ledcAttachPin(pin_, 0);
#endif
}
void PwmLed::write(int percent) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(pin_, percent * 255 / 100);
#else
  ledcWrite(0, percent * 255 / 100);
#endif
}
