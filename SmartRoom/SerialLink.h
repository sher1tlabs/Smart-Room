#pragma once
#include <string>
#include "CommLink.h"
class SerialLink : public CommLink {
 public:
  void begin() override;
  void poll(Station& station) override;
 private:
  std::string line_;
};
