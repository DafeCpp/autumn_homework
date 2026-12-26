#include <iostream>

#include "lca.hpp"

int main() {
  int n, q;
  if (!(std::cin >> n >> q)) return 0;

  LCATree solver(n);
  for (int i = 0; i < n - 1; i++) {
    int u, v;
    std::cin >> u >> v;
    solver.AddEdge(u - 1, v - 1);
  }

  solver.Build(0);

  for (int i = 0; i < q; i++) {
    int u, v;
    std::cin >> u >> v;
    std::cout << solver.GetLCA(u - 1, v - 1) + 1 << "\n";
  }

  return 0;
}
