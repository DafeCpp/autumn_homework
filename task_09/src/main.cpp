#include <iostream>

#include "constellation_flight.hpp"

int main() {
  int n;
  long long R;
  std::cin >> n >> R;
  long long range_squared = R * R;

  std::vector<long long> x(n), y(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> x[i] >> y[i];
  }

  ConstellationFlight flight = ConstellationFlight(x, y, range_squared);

  std::cout << flight.min_fuel << "\n";
}
