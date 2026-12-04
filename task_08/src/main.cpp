#include <iostream>
#include <vector>

#include "LCA.hpp"

int main() {
  int n, m, root;
  std::cin >> n >> root;
  // 0 - индексвция, m - число запросов

  std::vector<std::vector<int>> tree(n, std::vector<int>());
  // строим дерево
  for (int i = 0; i < n - 1; ++i) {
    int u, v;
    std::cin >> u >> v;
    tree[u].push_back(v);
    tree[v].push_back(u);
  }

  LCA lca_tree = LCA(root, tree);
  std::cin >> m;
  for (int i = 0; i < n; ++i) {
    int u, v;
    std::cin >> u >> v;
    lca_tree.GetLCA(u, v);
  }
}
