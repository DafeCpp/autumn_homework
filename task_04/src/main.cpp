#include <cstdint>
#include <iostream>
#include <vector>

#include "johnson.hpp"

int main() {
  int n = 0;
  int m = 0;
  if (!(std::cin >> n >> m)) {
    return 0;
  }

  std::vector<Edge> edges;
  edges.reserve(m);
  for (int i = 0; i < m; ++i) {
    int u = 0;
    int v = 0;
    int64_t w = 0;
    std::cin >> u >> v >> w;
    edges.push_back({u - 1, v - 1, w});
  }

  std::vector<std::vector<int64_t>> dist;
  if (!Johnson(n, edges, dist)) {
    std::cout << "NEGATIVE CYCLE\n";
    return 0;
  }

  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      if (j > 0) {
        std::cout << ' ';
      }
      if (dist[i][j] == kInf) {
        std::cout << "INF";
      } else {
        std::cout << dist[i][j];
      }
    }
    std::cout << '\n';
  }

  return 0;
}
