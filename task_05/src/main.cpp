#include <iostream>
#include <vector>

#include "solution.hpp"

int main() {
  int n, m, s, d;
  if (!(std::cin >> n >> m >> s >> d)) return 0;

  std::vector<Edge> edges;
  edges.reserve(m);
  for (int i = 0; i < m; i++) {
    int u, v, w;
    std::cin >> u >> v >> w;
    edges.emplace_back(u, v, w);
  }

  long long ans = SolveDegreeConstrainedMST(n, s, d, edges);
  if (ans == -1) {
    std::cout << "Невозможно построить остовное дерево с заданным ограничением "
                 "степени\n";
  } else {
    std::cout << ans << "\n";
  }
  return 0;
}
