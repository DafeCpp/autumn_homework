#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "rmq_tree.hpp"

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::size_t n = 0;
  std::size_t q = 0;
  if (!(std::cin >> n >> q) || n == 0) {
    return 1;
  }

  std::vector<std::int64_t> values(n);
  for (std::size_t i = 0; i < n; ++i) {
    if (!(std::cin >> values[i])) {
      return 1;
    }
  }

  task_07::MinSegmentTree tree(values);

  for (std::size_t i = 0; i < q; ++i) {
    int type = 0;
    if (!(std::cin >> type)) {
      return 1;
    }
    if (type == 1) {
      std::size_t left = 0;
      std::size_t right = 0;
      if (!(std::cin >> left >> right)) {
        return 1;
      }
      std::cout << tree.QueryMin(left, right) << '\n';
    } else if (type == 2) {
      std::size_t index = 0;
      std::int64_t value = 0;
      if (!(std::cin >> index >> value)) {
        return 1;
      }
      tree.Set(index, value);
    } else {
      return 1;
    }
  }

  return 0;
}
