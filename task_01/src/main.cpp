#include <iostream>
#include <memory>
#include <vector>

#include "graph_trace.hpp"
#include "topo_sort.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int m = 0;
  if (!(std::cin >> n >> m) || n < 1 || m < 0) {
    return 1;
  }

  std::vector<task_01::Dependency> dependencies(m);
  for (auto& dep : dependencies) {
    if (!(std::cin >> dep.from >> dep.to) || dep.from < 0 || dep.from >= n ||
        dep.to < 0 || dep.to >= n) {
      return 1;
    }
  }

  auto trace = std::make_shared<graph_trace::Recorder>();
  const auto order = task_01::FindInstallOrder(n, dependencies, trace);
  trace->Finish();

  if (!order.has_value()) {
    std::cout << -1 << '\n';
    return 0;
  }

  for (int i = 0; i < n; ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << (*order)[i];
  }
  std::cout << '\n';
  return 0;
}