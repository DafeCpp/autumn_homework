#include "johnson.hpp"

#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace task_04 {
namespace {

struct WeightedEdge {
  int to;
  std::int64_t weight;
};

// Вычисляет потенциалы h[1..n] от фиктивной вершины 0 с нулевыми рёбрами ко
// всем вершинам. Возвращает std::nullopt, если найден отрицательный цикл.
std::optional<std::vector<std::int64_t>> ComputePotentials(
    int n, const std::vector<Edge>& edges) {
  // Старт с h[v] = 0 эквивалентен первому шагу релаксации рёбер 0 -> v веса 0.
  std::vector<std::int64_t> h(n + 1, 0);

  for (int iter = 0; iter < n; ++iter) {
    bool updated = false;
    for (const auto& edge : edges) {
      if (h[edge.from] + edge.weight < h[edge.to]) {
        if (iter == n - 1) {
          return std::nullopt;
        }
        h[edge.to] = h[edge.from] + edge.weight;
        updated = true;
      }
    }
    if (!updated) {
      break;
    }
  }

  return h;
}

std::vector<std::int64_t> RunDijkstra(
    int n, int source, const std::vector<std::vector<WeightedEdge>>& adj) {
  std::vector<std::int64_t> dist(n + 1, kInf);
  dist[source] = 0;

  using QueueItem = std::pair<std::int64_t, int>;
  std::priority_queue<QueueItem, std::vector<QueueItem>, std::greater<>> pq;
  pq.push({0, source});

  while (!pq.empty()) {
    const auto [d, u] = pq.top();
    pq.pop();
    if (d > dist[u]) {
      continue;
    }

    for (const auto& [v, w] : adj[u]) {
      if (d + w < dist[v]) {
        dist[v] = d + w;
        pq.push({dist[v], v});
      }
    }
  }

  return dist;
}

}  // namespace

std::optional<DistanceMatrix> JohnsonAllPairsShortestPaths(
    int n, const std::vector<Edge>& edges) {
  if (n < 1) {
    throw std::invalid_argument("n must be positive");
  }
  for (const auto& edge : edges) {
    if (edge.from < 1 || edge.from > n || edge.to < 1 || edge.to > n) {
      throw std::invalid_argument("vertex index out of range");
    }
  }

  const auto potentials = ComputePotentials(n, edges);
  if (!potentials.has_value()) {
    return std::nullopt;
  }
  const auto& h = *potentials;

  std::vector<std::vector<WeightedEdge>> adj(n + 1);
  for (const auto& edge : edges) {
    if (edge.from == edge.to) {
      continue;  // Неотрицательные петли не улучшают кратчайшие пути.
    }
    const std::int64_t reweighted = edge.weight + h[edge.from] - h[edge.to];
    adj[edge.from].push_back({edge.to, reweighted});
  }

  DistanceMatrix result(n + 1, std::vector<std::int64_t>(n + 1, kInf));
  for (int s = 1; s <= n; ++s) {
    const auto dist = RunDijkstra(n, s, adj);
    for (int v = 1; v <= n; ++v) {
      if (dist[v] != kInf) {
        result[s][v] = dist[v] - h[s] + h[v];
      }
    }
  }

  return result;
}

}  // namespace task_04