#include <cassert>
#include <cmath>
#include <iostream>
#include "AlarmRule.h"
#include "DeviceError.h"
#include "DigitalActuator.h"
#include "FanRule.h"
#include "LightRule.h"
#include "PwmActuator.h"
#include "Station.h"

class FakeSensor : public Sensor {
 public:
  FakeSensor(const std::string& n, float v) : Sensor(n, -40, 100), value_(v) {}
  void give(float v) { value_ = v; }
  float read() override {
    if (std::isnan(value_)) throw DeviceError(name(), "sensor '" + name() + "' not responding");
    return value_;
  }
  std::string unit() const override { return ""; }
 private:
  float value_;
};
class FakeSwitch : public DigitalActuator {
 public:
  using DigitalActuator::DigitalActuator;
 protected:
  void write(bool) override {}
};
class FakeDimmer : public PwmActuator {
 public:
  using PwmActuator::PwmActuator;
 protected:
  void write(int) override {}
};

static void check(Station& s, const std::string& cmd, const std::string& want) {
  const std::string got = s.handle(cmd);
  std::cout << cmd << " -> " << got << '\n';
  assert(got == want);
}

int main() {
  Station s;
  auto* temp = new FakeSensor("temp", 24);
  auto* light = new FakeSensor("light", 10);
  auto* motion = new FakeSensor("motion", 0);
  s.add(std::unique_ptr<Sensor>(temp));
  s.add(std::unique_ptr<Sensor>(light));
  s.add(std::unique_ptr<Sensor>(motion));
  Actuator& lamp = s.add(std::unique_ptr<Actuator>(new FakeDimmer("lamp")));
  Actuator& fan = s.add(std::unique_ptr<Actuator>(new FakeSwitch("fan", 0)));
  Actuator& alarm = s.add(std::unique_ptr<Actuator>(new FakeSwitch("alarm", 60000)));
  s.add(std::unique_ptr<Rule>(new LightRule(*motion, *light, lamp, s.clock())));
  s.add(std::unique_ptr<Rule>(new FanRule(*temp, fan)));
  s.add(std::unique_ptr<Rule>(new AlarmRule(*temp, alarm)));

  check(s, "LIST", "temp,light,motion,lamp,fan,alarm");
  check(s, "GTE", "ERR unknown command 'GTE'");
  check(s, "GET fann", "ERR unknown device 'fann'");
  check(s, "SET fan ON", "ERR switch to MANUAL first");

  motion->give(1); s.loop(1000);
  check(s, "GET lamp", "lamp=100");
  motion->give(0); s.loop(60999);
  check(s, "GET lamp", "lamp=100");
  s.loop(61200);
  check(s, "GET lamp", "lamp=0");

  temp->give(29); s.loop(62000); check(s, "GET fan", "fan=ON");
  temp->give(27); s.loop(63000); check(s, "GET fan", "fan=ON");
  temp->give(25); s.loop(64000); check(s, "GET fan", "fan=OFF");

  temp->give(46); s.loop(70000); check(s, "GET alarm", "alarm=ON");
  temp->give(25); s.loop(131000);
  check(s, "GET ALL", "mode=AUTO;temp=25;light=10;motion=0;lamp=0;fan=OFF;alarm=ON;warning=alarm not acknowledged");

  check(s, "MODE MANUAL", "OK");
  check(s, "SET alarm OFF", "OK");
  check(s, "SET lamp 140", "ERR value out of range: 140");
  check(s, "SET lamp abc", "ERR invalid value: abc");
  check(s, "SET lamp 40", "OK");
  light->give(120);
  check(s, "GET light", "ERR sensor 'light' value out of range: 120");
  temp->give(NAN);
  check(s, "GET temp", "ERR sensor 'temp' not responding");
  std::cout << "ALL TESTS PASSED\n";
}
