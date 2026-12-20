#pragma once

#include <optional>
#include <vector>

namespace task_05 {

struct Edge {
  int u;
  int v;
  int weight;
};

// Находит минимальный вес остовного дерева графа с вершинами 1..n, в котором
// степень вершины s не превышает max_degree.
// Возвращает std::nullopt, если такого остовного дерева не существует.
// Бросает std::invalid_argument при некорректных параметрах.
std::optional<int> FindDegreeConstrainedMst(int n, int s, int max_degree,
                                            const std::vector<Edge>& edges);

}  // namespace task_05