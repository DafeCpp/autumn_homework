#include <cmath>
#include <iostream>

#include "graph.hpp"

int main() {
  int n, m;
  std::cin >> n >> m;

  std::vector<Edge> edges;
  edges.reserve(m);
  for (int i = 0; i < m; ++i) {
    int u, v;
    int64_t w;

    std::cin >> u >> v >> w;
    edges.push_back({u - 1, v - 1, w});
  }

  std::optional<std::vector<std::vector<int64_t>>> distances =
      Graph(n, edges).distances;
  if (!distances)
    std::cout << "NEGATIVE CYCLE\n";
  else {
    std::vector<std::vector<int64_t>> result = *distances;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (j == 0) {
          if (result[i][j] == Graph::kInf)
            std::cout << "INF";
          else
            std::cout << result[i][j];
        } else {
          if (result[i][j] == Graph::kInf)
            std::cout << " " << "INF";
          else
            std::cout << " " << result[i][j];
        }
      }
      std::cout << "\n";
    }
  }
}