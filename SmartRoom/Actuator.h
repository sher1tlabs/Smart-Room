#pragma once
#include <string>
class Actuator {
 public:
  explicit Actuator(const std::string& name);
  virtual ~Actuator();
  virtual void set(float value) = 0;      // validates, throws DeviceError
  virtual std::string state() const = 0;
  virtual float onValue() const = 0;      // what "ON" means
  virtual void update(unsigned long now);
  virtual std::string warning() const;    // empty when all is well
  const std::string& name() const;
  static int count();
 protected:
  void reject(float value) const;
 private:
  std::string name_;
  static int count_;
};
