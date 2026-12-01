#include <iostream>
#include <vector>

#include "MST.hpp"

int main() {
  int n, m, s, d;
  std::cin >> n >> m >> s >> d;

  std::vector<std::vector<VertexWeight>> graph(n, std::vector<VertexWeight>(n));
  for (int i = 0; i < m; ++i) {
    int u, v, w;
    std::cin >> u >> v >> w;
    if (u == v) continue;
    graph[u - 1].push_back({v - 1, w});
    graph[v - 1].push_back({u - 1, w});
  }
}
