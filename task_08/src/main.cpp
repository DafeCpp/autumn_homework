#include <iostream>
#include <utility>
#include <vector>

#include "lca.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int q = 0;
  if (!(std::cin >> n >> q) || n < 1 || q < 0) {
    return 1;
  }

  std::vector<std::pair<int, int>> edges(static_cast<std::size_t>(n - 1));
  for (auto& [u, v] : edges) {
    if (!(std::cin >> u >> v)) {
      return 1;
    }
  }

  task_08::LcaSolver solver(n, edges, /*root=*/1);

  for (int i = 0; i < q; ++i) {
    int u = 0;
    int v = 0;
    if (!(std::cin >> u >> v)) {
      return 1;
    }
    std::cout << solver.Query(u, v) << '\n';
  }

  return 0;
}