#pragma once

#include <vector>

class ConstellationFlight {
 public:
  ConstellationFlight(const std::vector<long long>& x,
                      const std::vector<long long>& y,
                      long long range_squared) {
    this->x = x;
    this->y = y;
    this->range_squared = range_squared;
    Dijkstra();
  }

  long long min_fuel{-1};

 private:
  std::vector<long long> x, y;
  long long range_squared;
  std::vector<bool> visited;
  std::vector<long long> distances;
  const long long infinity = 4e18;

  void Dijkstra();
};