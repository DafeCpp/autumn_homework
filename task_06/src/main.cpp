#include <iostream>

#include "max_flow.hpp"

int main() {
  int n, m;
  if (!(std::cin >> n >> m)) return 0;

  MaxFlow solver(n);
  for (int i = 0; i < m; i++) {
    int u, v;
    long long c;
    std::cin >> u >> v >> c;
    solver.AddEdge(u - 1, v - 1, c);
  }

  std::cout << solver.max_flow_Auto() << "\n";
  return 0;
}
