#pragma once
#include <string>
#include <vector>
class CommandParser {
 public:
  explicit CommandParser(const std::string& line);
  std::size_t size() const;
  std::string word(std::size_t i) const;   // "" if missing
  std::string upper(std::size_t i) const;
  static float number(const std::string& text);  // throws DeviceError
 private:
  std::vector<std::string> words_;
};
