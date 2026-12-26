#include "OledDisplay.h"
#include <Arduino.h>
#include <Wire.h>
#include <sstream>
#include "Station.h"
void OledDisplay::begin() {
  Wire.begin(21, 22);
  ready_ = screen_.begin(SSD1306_SWITCHCAPVCC, 0x3C);
}
void OledDisplay::poll(Station& station) {
  if (!ready_ || millis() - last_ < 1000) return;
  last_ = millis();
  const std::string reply = station.handle("GET ALL");
  screen_.clearDisplay();
  screen_.setTextSize(1);
  screen_.setTextColor(SSD1306_WHITE);
  screen_.setCursor(0, 0);
  if (reply.compare(0, 3, "ERR") == 0) {
    screen_.print(reply.c_str());
  } else {
    std::istringstream in(reply);
    std::string field;
    for (int i = 0; std::getline(in, field, ';') && i < 16; ++i) {
      shorten(field, "humidity", "hum");
      shorten(field, "distance", "dist");
      shorten(field, "buzzer2", "buz2");
      screen_.setCursor((i % 2) * 64, (i / 2) * 8);
      screen_.print(field.substr(0, 10).c_str());
    }
  }
  screen_.display();
}
void OledDisplay::shorten(std::string& f, const std::string& from, const std::string& to) {
  if (f.compare(0, from.size(), from) == 0) f.replace(0, from.size(), to);
}
