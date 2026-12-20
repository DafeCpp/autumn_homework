#include "rmq_tree.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace task_07 {

MinSegmentTree::MinSegmentTree(const std::vector<std::int64_t>& values)
    : size_(values.size()) {
  if (size_ == 0) {
    throw std::invalid_argument("array must not be empty");
  }

  while (base_ < size_) {
    base_ <<= 1;
  }
  tree_.assign(base_ * 2, std::numeric_limits<std::int64_t>::max());

  for (std::size_t i = 0; i < size_; ++i) {
    tree_[base_ + i] = values[i];
  }
  for (std::size_t i = base_ - 1; i > 0; --i) {
    tree_[i] = std::min(tree_[i << 1], tree_[(i << 1) | 1]);
  }
}

void MinSegmentTree::Set(std::size_t index, std::int64_t value) {
  if (index == 0 || index > size_) {
    throw std::out_of_range("index out of range");
  }

  std::size_t node = base_ + (index - 1);
  tree_[node] = value;
  for (node >>= 1; node > 0; node >>= 1) {
    tree_[node] = std::min(tree_[node << 1], tree_[(node << 1) | 1]);
  }
}

std::int64_t MinSegmentTree::QueryMin(std::size_t left,
                                      std::size_t right) const {
  if (left == 0 || right > size_ || left > right) {
    throw std::out_of_range("invalid query range");
  }

  std::size_t l = base_ + (left - 1);
  std::size_t r = base_ + right;  // Полуинтервал [l, r).
  std::int64_t result = std::numeric_limits<std::int64_t>::max();

  while (l < r) {
    if ((l & 1U) != 0U) {
      result = std::min(result, tree_[l++]);
    }
    if ((r & 1U) != 0U) {
      result = std::min(result, tree_[--r]);
    }
    l >>= 1;
    r >>= 1;
  }
  return result;
}

}  // namespace task_07