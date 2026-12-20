#pragma once

#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

namespace task_04 {

constexpr std::int64_t kInf = std::numeric_limits<std::int64_t>::max() / 4;

struct Edge {
  int from;
  int to;
  std::int64_t weight;
};

using DistanceMatrix = std::vector<std::vector<std::int64_t>>;

// Находит кратчайшие расстояния между всеми парами вершин 1..n алгоритмом
// Джонсона. Индексы 0 в возвращаемой матрице не используются; недостижимые
// пары равны kInf. Возвращает std::nullopt при наличии отрицательного цикла.
// Бросает std::invalid_argument при n < 1 или вершинах вне диапазона 1..n.
std::optional<DistanceMatrix> JohnsonAllPairsShortestPaths(
    int n, const std::vector<Edge>& edges);

}  // namespace task_04