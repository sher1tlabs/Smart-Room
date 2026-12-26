#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Actuator.h"
#include "CommLink.h"
#include "CommandParser.h"
#include "Rule.h"
#include "Sensor.h"
class Station {
 public:
  Sensor& add(std::unique_ptr<Sensor> s);
  Actuator& add(std::unique_ptr<Actuator> a);
  void add(std::unique_ptr<Rule> r);
  void add(std::unique_ptr<CommLink> l);
  const unsigned long& clock() const;
  void begin();
  void loop(unsigned long now);
  std::string handle(const std::string& line);  // one command, one reply
 private:
  std::string execute(const CommandParser& cmd);
  std::string list() const;
  std::string getAll();
  Sensor* findSensor(const std::string& name) const;
  Actuator* findActuator(const std::string& name) const;
  std::vector<std::unique_ptr<Sensor>> sensors_;
  std::vector<std::unique_ptr<Actuator>> actuators_;
  std::vector<std::unique_ptr<Rule>> rules_;
  std::vector<std::unique_ptr<CommLink>> links_;
  bool auto_ = true;
  unsigned long now_ = 0, lastRules_ = 0;
};
