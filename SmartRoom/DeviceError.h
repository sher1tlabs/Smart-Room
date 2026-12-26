#pragma once
#include <stdexcept>
#include <string>
// Thrown for every problem; Station turns it into an "ERR ..." reply.
class DeviceError : public std::runtime_error {
 public:
  DeviceError(const std::string& device, const std::string& message);
  const std::string& device() const;
 private:
  std::string device_;
};
