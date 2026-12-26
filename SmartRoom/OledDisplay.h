#pragma once
#include <Adafruit_SSD1306.h>
#include <string>
#include "CommLink.h"
class OledDisplay : public CommLink {
 public:
  void begin() override;
  void poll(Station& station) override;
 private:
  static void shorten(std::string& f, const std::string& from, const std::string& to);
  Adafruit_SSD1306 screen_{128, 64, &Wire, -1};
  bool ready_ = false;
  unsigned long last_ = 0;
};
