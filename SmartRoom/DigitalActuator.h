#pragma once
#include "Actuator.h"
// ON/OFF device. Optionally warns if left on too long.
class DigitalActuator : public Actuator {
 public:
  DigitalActuator(const std::string& name, unsigned long warnAfterMs);
  void set(float value) override;
  std::string state() const override;
  float onValue() const override;
  void update(unsigned long now) override;
  std::string warning() const override;
 protected:
  virtual void write(bool on) = 0;
 private:
  bool on_ = false, timing_ = false, late_ = false;
  unsigned long since_ = 0, warnAfter_;
};
