#pragma once

#include <utility>
#include <vector>

namespace graph_trace {
class Recorder;
}  // namespace graph_trace

namespace task_03 {

struct Edge {
  int u;
  int v;
};

struct CriticalElements {
  // Точки сочленения по возрастанию.
  std::vector<int> articulation_points;
  // Мосты в виде пар (u, v) с u < v, отсортированные лексикографически.
  std::vector<std::pair<int, int>> bridges;
};

// Находит точки сочленения и мосты в неориентированном графе с вершинами 1..n.
// Петли и кратные рёбра игнорируются согласно условию задачи.
// Бросает std::invalid_argument при n < 1 или вершинах вне диапазона 1..n.
CriticalElements FindCriticalElements(int n, const std::vector<Edge>& edges,
                                      graph_trace::Recorder* trace = nullptr);

}  // namespace task_03