#pragma once
#include <cstddef>
// Average of the last N readings.
template <typename T, std::size_t N>
class MovingAverage {
 public:
  T add(T value) {
    if (count_ == N) sum_ -= data_[next_];
    else ++count_;
    data_[next_] = value;
    sum_ += value;
    next_ = (next_ + 1) % N;
    return sum_ / static_cast<T>(count_);
  }
 private:
  T data_[N] = {};
  T sum_ = T();
  std::size_t count_ = 0, next_ = 0;
};
