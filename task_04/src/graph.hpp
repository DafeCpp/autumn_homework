#pragma once

#include <cmath>
#include <cstdint>
#include <limits>
#include <optional>
#include <vector>

struct Edge {
  int from;
  int to;
  int64_t weight;
};

struct Graph {
  inline static constexpr int64_t kInf =
      std::numeric_limits<int64_t>::max() / 2;
  Graph(int n_, std::vector<Edge> graph)
      : n(n_),
        edges(std::move(graph)),
        potentials(n_, 0),
        reweighted_graph(n_) {
    distances = Johnson();
  }
  std::optional<std::vector<std::vector<int64_t>>> distances;

 private:
  int n;
  std::vector<Edge> edges;
  std::vector<int64_t> potentials;
  std::vector<std::vector<std::pair<int, int64_t>>> reweighted_graph;

  std::optional<std::vector<int64_t>> BellmanFord();
  std::vector<int64_t> Dijkstra(int start);
  void Reweigh();
  void DistancesReconstruction(const int &start,
                               std::vector<int64_t> &distances);
  std::optional<std::vector<std::vector<int64_t>>> Johnson();
};