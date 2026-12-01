#include <cmath>
#include <graph.hpp>
#include <optional>
#include <queue>

void Graph::DistancesReconstruction(const int& start,
                                    std::vector<int64_t>& distances) {
  for (int i = 0; i < distances.size(); ++i) {
    if (distances[i] != kInf)
      distances[i] += (potentials[i] - potentials[start]);
  }
}

std::optional<std::vector<int64_t>> Graph::BellmanFord() {
  std::vector<int64_t> distances(n, 0);

  for (int k = 1; k < n; ++k) {
    bool changed = false;

    for (auto [u, v, weight] : edges) {
      if (distances[u] + weight < distances[v]) {
        distances[v] = distances[u] + weight;
        changed = true;
      }
    }
    if (!changed) break;
  }

  // Проверка отрицательного цикла
  for (auto [u, v, weight] : edges) {
    if (distances[u] + weight < distances[v]) {
      return std::nullopt;
    }
  }

  return distances;
};

std::vector<int64_t> Graph::Dijkstra(int start) {
  std::vector<int64_t> distances(n, kInf);
  distances[start] = 0;

  std::priority_queue<std::pair<int64_t, int>,
                      std::vector<std::pair<int64_t, int>>,
                      std::greater<std::pair<int64_t, int>>>
      heap;

  heap.push({0, start});
  while (!heap.empty()) {
    auto [dist_u, u] = heap.top();
    heap.pop();

    if (distances[u] != dist_u) continue;
    for (auto [v, weight] : reweighted_graph[u]) {
      if (dist_u + weight < distances[v]) {
        distances[v] = dist_u + weight;
        heap.push({distances[v], v});
      }
    }
  }

  DistancesReconstruction(start, distances);
  return distances;
}

void Graph::Reweigh() {
  for (auto [u, v, weight] : edges) {
    int64_t new_weight = weight + potentials[u] - potentials[v];
    reweighted_graph[u].push_back({v, new_weight});
  }
}

std::optional<std::vector<std::vector<int64_t>>> Graph::Johnson() {
  std::optional<std::vector<int64_t>> potentials_ = BellmanFord();
  if (!potentials_) return std::nullopt;
  potentials = *potentials_;
  Reweigh();

  std::vector<std::vector<int64_t>> result(n);
  for (int u = 0; u < n; ++u) result[u] = Dijkstra(u);
  return result;
}