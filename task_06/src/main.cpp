#include <iostream>
#include <vector>

#include "max_flow.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int m = 0;
  if (!(std::cin >> n >> m) || n < 1 || m < 0) {
    return 1;
  }

  std::vector<task_06::Pipe> pipes(m);
  for (auto& pipe : pipes) {
    if (!(std::cin >> pipe.from >> pipe.to >> pipe.capacity)) {
      return 1;
    }
  }

  std::cout << task_06::MaxFlowAutoEndpoints(n, pipes) << '\n';
  return 0;
}