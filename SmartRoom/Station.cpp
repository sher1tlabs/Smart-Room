#include "Station.h"
#include <algorithm>
#include <sstream>
#include "DeviceError.h"
Sensor& Station::add(std::unique_ptr<Sensor> s) {
  sensors_.push_back(std::move(s));
  return *sensors_.back();
}
Actuator& Station::add(std::unique_ptr<Actuator> a) {
  actuators_.push_back(std::move(a));
  return *actuators_.back();
}
void Station::add(std::unique_ptr<Rule> r) { rules_.push_back(std::move(r)); }
void Station::add(std::unique_ptr<CommLink> l) { links_.push_back(std::move(l)); }
const unsigned long& Station::clock() const { return now_; }
void Station::begin() {
  for (auto& a : actuators_) a->set(0);
  for (auto& l : links_) l->begin();
}
void Station::loop(unsigned long now) {
  now_ = now;
  for (auto& l : links_) l->poll(*this);
  if (auto_ && now_ - lastRules_ >= 200) {
    lastRules_ = now_;
    for (auto& r : rules_) {
      // A failed sensor must not stop the other rules; GET reports it.
      try { r->apply(); } catch (const DeviceError&) {}
    }
  }
  for (auto& a : actuators_) a->update(now_);
}
std::string Station::handle(const std::string& line) {
  try {
    return execute(CommandParser(line));
  } catch (const std::exception& e) {
    return std::string("ERR ") + e.what();
  }
}
std::string Station::execute(const CommandParser& cmd) {
  const std::string verb = cmd.upper(0);
  if (verb == "LIST" && cmd.size() == 1) return list();
  if (verb == "GET" && cmd.size() == 2) {
    if (cmd.upper(1) == "ALL") return getAll();
    std::ostringstream out;
    if (Sensor* s = findSensor(cmd.word(1))) out << s->take();
    else if (Actuator* a = findActuator(cmd.word(1))) out << a->name() << '=' << a->state();
    else throw DeviceError(cmd.word(1), "unknown device '" + cmd.word(1) + "'");
    return out.str();
  }
  if (verb == "MODE" && cmd.size() == 2 && (cmd.upper(1) == "AUTO" || cmd.upper(1) == "MANUAL")) {
    auto_ = cmd.upper(1) == "AUTO";
    return "OK";
  }
  if (verb == "SET" && cmd.size() == 3) {
    Actuator* a = findActuator(cmd.word(1));
    if (!a) throw DeviceError(cmd.word(1), "unknown device '" + cmd.word(1) + "'");
    if (auto_) throw DeviceError(a->name(), "switch to MANUAL first");
    const std::string v = cmd.upper(2);
    a->set(v == "ON" ? a->onValue() : v == "OFF" ? 0 : CommandParser::number(cmd.word(2)));
    a->update(now_);
    return "OK";
  }
  throw DeviceError("", "unknown command '" + cmd.word(0) + "'");
}
std::string Station::list() const {
  std::string out;
  auto append = [&out](const std::string& n) { out += (out.empty() ? "" : ",") + n; };
  for (const auto& s : sensors_) append(s->name());
  for (const auto& a : actuators_) append(a->name());
  return out;
}
std::string Station::getAll() {
  std::ostringstream out;
  out << "mode=" << (auto_ ? "AUTO" : "MANUAL");
  for (auto& s : sensors_) out << ';' << s->take();
  for (auto& a : actuators_) out << ';' << a->name() << '=' << a->state();
  for (auto& a : actuators_)
    if (!a->warning().empty()) out << ";warning=" << a->warning();
  return out.str();
}
Sensor* Station::findSensor(const std::string& name) const {
  auto it = std::find_if(sensors_.begin(), sensors_.end(),
                         [&name](const std::unique_ptr<Sensor>& s) { return s->name() == name; });
  return it == sensors_.end() ? nullptr : it->get();
}
Actuator* Station::findActuator(const std::string& name) const {
  auto it = std::find_if(actuators_.begin(), actuators_.end(),
                         [&name](const std::unique_ptr<Actuator>& a) { return a->name() == name; });
  return it == actuators_.end() ? nullptr : it->get();
}
