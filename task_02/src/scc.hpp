#pragma once

#include <vector>

namespace graph_trace {
class Recorder;
}  // namespace graph_trace

namespace task_02 {

struct Edge {
  int from;
  int to;
};

// Возвращает минимальное число направленных рёбер, которые нужно добавить,
// чтобы ориентированный граф с вершинами 1..n стал сильно связным.
// Бросает std::invalid_argument при n < 1 или вершинах вне диапазона 1..n.
int MinEdgesToStronglyConnect(int n, const std::vector<Edge>& edges,
                              graph_trace::Recorder* trace = nullptr);

}  // namespace task_02