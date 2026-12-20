#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace task_07 {

// Итеративное дерево отрезков для запросов минимума на отрезке (1-индексация)
// и точечных обновлений за O(log N) на операцию.
class MinSegmentTree {
 public:
  explicit MinSegmentTree(const std::vector<std::int64_t>& values);

  // Присваивает элементу с 1-based индексом index новое значение value.
  void Set(std::size_t index, std::int64_t value);

  // Возвращает минимум на отрезке [left, right] (1-based, left <= right).
  std::int64_t QueryMin(std::size_t left, std::size_t right) const;

 private:
  std::size_t size_ = 0;
  std::size_t base_ = 1;
  std::vector<std::int64_t> tree_;
};

}  // namespace task_07