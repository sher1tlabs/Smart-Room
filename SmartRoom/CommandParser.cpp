#include "CommandParser.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include "DeviceError.h"
CommandParser::CommandParser(const std::string& line) {
  std::istringstream in(line);
  std::string w;
  while (in >> w) words_.push_back(w);
}
std::size_t CommandParser::size() const { return words_.size(); }
std::string CommandParser::word(std::size_t i) const { return i < words_.size() ? words_[i] : ""; }
std::string CommandParser::upper(std::size_t i) const {
  std::string w = word(i);
  std::transform(w.begin(), w.end(), w.begin(),
                 [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
  return w;
}
float CommandParser::number(const std::string& text) {
  try {
    std::size_t used = 0;
    const double v = std::stod(text, &used);
    if (used == text.size()) return static_cast<float>(v);
  } catch (const std::logic_error&) {
  }
  throw DeviceError("", "invalid value: " + text);
}
