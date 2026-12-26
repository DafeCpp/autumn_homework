#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

#include "my_graph.hpp"

int main() {
  int m, n;
  std::cin >> n >> m;
  std::vector<std::vector<int>> points_list(n, std::vector<int>(0));
  int u, v;
  for (int i = 0; i < m; i++) {
    std::cin >> u >> v;
    u--;
    v--;
    if (u == v) {
      continue;
    }

    bool already_exists = false;
    for (int v1 : points_list[u]) {
      if (v == v1) {
        already_exists = true;
        break;
      }
    }
    if (already_exists) {
      continue;
    }

    points_list[u].push_back(v);
    points_list[v].push_back(u);
  }

  Graph my_graph(points_list);
  std::vector<int> isCut(n, 0);
  std::vector<std::pair<int, int>> bridges{};

  my_graph.BridgeFull(isCut, bridges);
  int critPoints = 0;
  for (int i = 0; i < n; i++) {
    if (isCut[i] == 1) {
      critPoints++;
    }
  }
  std::cout << critPoints << '\n';
  if (critPoints == 0) {
    std::cout << '-';
  } else {
    bool first = true;
    for (int i = 0; i < n; i++) {
      if (isCut[i] == 1) {
        if (!first) {
          std::cout << ' ';
        }
        std::cout << i + 1;
        first = false;
      }
    }
  }
  std::cout << '\n';
  std::cout << bridges.size() << '\n';
  if (bridges.size() == 0) {
    std::cout << '-';
  } else {
    for (auto& pair : bridges) {
      if (pair.first > pair.second) {
        std::swap(pair.first, pair.second);
      }
    }
    std::sort(bridges.begin(), bridges.end());
    for (size_t i = 0; i < bridges.size(); i++) {
      if (i > 0) {
        std::cout << "; ";
      }
      std::cout << bridges[i].first + 1 << ' ' << bridges[i].second + 1;
    }
  }
  std::cout << '\n';
}
