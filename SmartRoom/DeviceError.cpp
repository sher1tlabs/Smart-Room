#include "DeviceError.h"
DeviceError::DeviceError(const std::string& device, const std::string& message)
    : std::runtime_error(message), device_(device) {}
const std::string& DeviceError::device() const { return device_; }
