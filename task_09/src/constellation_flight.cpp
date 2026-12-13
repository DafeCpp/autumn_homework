#include "constellation_flight.hpp"

void ConstellationFlight::Dijkstra() {
  int n = x.size();
  distances.assign(n, infinity);
  visited.assign(n, false);

  distances[0] = 0;

  for (int step = 0; step < n; ++step) {
    int u = -1;
    for (int i = 0; i < n; ++i) {
      if (!visited[i] && (u == -1 || distances[i] < distances[u])) u = i;
    }
    if (u == -1 || distances[u] == infinity) break;
    visited[u] = true;

    for (int v = 0; v < n; ++v) {
      if (visited[v]) continue;

      long long dx = x[u] - x[v];
      long long dy = y[u] - y[v];
      long long dist_squared = dx * dx + dy * dy;

      if (dist_squared > range_squared) continue;
      if (distances[u] + dist_squared < distances[v])
        distances[v] = distances[u] + dist_squared;
    }
  }

  if (visited[n - 1]) min_fuel = distances[n - 1];
}