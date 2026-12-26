#pragma once
class Rule {
 public:
  virtual ~Rule() = default;
  virtual void apply() = 0;
};
