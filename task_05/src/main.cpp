#include <iostream>
#include <vector>

#include "degree_mst.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int m = 0;
  int s = 0;
  int d = 0;
  if (!(std::cin >> n >> m >> s >> d)) {
    return 1;
  }

  std::vector<task_05::Edge> edges(m);
  for (auto& edge : edges) {
    if (!(std::cin >> edge.u >> edge.v >> edge.weight)) {
      return 1;
    }
  }

  const auto result = task_05::FindDegreeConstrainedMst(n, s, d, edges);
  if (!result.has_value()) {
    std::cout << "Невозможно построить остовное дерево с заданным ограничением "
                 "степени\n";
    return 0;
  }

  std::cout << *result << '\n';
  return 0;
}