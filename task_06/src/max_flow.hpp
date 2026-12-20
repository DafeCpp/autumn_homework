#pragma once

#include <cstdint>
#include <vector>

namespace task_06 {

struct Pipe {
  int from;
  int to;
  std::int64_t capacity;
};

// Находит максимальный поток между заданными истоком и стоком (вершины 1..n)
// алгоритмом Эдмондса-Карпа.
// Бросает std::invalid_argument при некорректных вершинах или отрицательной
// пропускной способности.
std::int64_t MaxFlow(int n, int source, int sink,
                     const std::vector<Pipe>& pipes);

// Автоматически определяет исток (in_degree == 0) и сток (out_degree == 0)
// и вычисляет максимальный поток в сети.
std::int64_t MaxFlowAutoEndpoints(int n, const std::vector<Pipe>& pipes);

}  // namespace task_06