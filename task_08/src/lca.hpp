#pragma once

#include <utility>
#include <vector>

namespace task_08 {

// Решает задачу о наименьшем общем предке (LCA) в корневом дереве (1..n)
// сведением к RMQ через эйлеров обход и Sparse Table:
// - построение: O(N log N) по времени и памяти,
// - запрос Query(u, v): O(1).
class LcaSolver {
 public:
  // edges содержит n - 1 неориентированное ребро дерева (вершины 1..n).
  LcaSolver(int n, const std::vector<std::pair<int, int>>& edges, int root = 1);

  // Возвращает наименьшего общего предка вершин u и v.
  int Query(int u, int v) const;

 private:
  int n_ = 0;
  std::vector<int> first_;
  std::vector<int> euler_;
  std::vector<int> depth_;
  std::vector<int> log2_;
  // st_[k][i] — индекс в euler_ с минимальной глубиной на [i, i + 2^k - 1].
  std::vector<std::vector<int>> st_;
};

}  // namespace task_08