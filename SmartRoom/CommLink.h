#pragma once
class Station;
class CommLink {
 public:
  virtual ~CommLink() = default;
  virtual void begin() = 0;
  virtual void poll(Station& station) = 0;
};
