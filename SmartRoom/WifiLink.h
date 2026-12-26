#pragma once
#include <WebServer.h>
#include <string>
#include "CommLink.h"
class WifiLink : public CommLink {
 public:
  WifiLink(const std::string& ssid, const std::string& password);
  void begin() override;
  void poll(Station& station) override;
 private:
  std::string ssid_, password_;
  WebServer server_{80};
  Station* station_ = nullptr;
};
