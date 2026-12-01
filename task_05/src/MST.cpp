#include "MST.hpp"

int MST::BuildMST(int s) {
  std::priority_queue<VertexWeight, std::vector<VertexWeight>,
                      std::greater<VertexWeight>>
      queue;
  std::vector<int> distances(
      n,
      1e5);  // для вершины u хранит минимальное расстояние от текущего MST к u
  std::vector<int> parent(n, -1);
  std::vector<bool> used(n, false);
  int total_weight = 0;
  distances[s] = 0;
  queue.push({s, 0});

  while (!queue.empty()) {
    auto [u, weight_u] = queue.top();
    queue.pop();
    if (used[u]) continue;
    used[u] = true;

    if (parent[u] != -1) {
      total_weight += weight_u;
      tree.insert({std::min(parent[u], u), std::max(parent[u], u)});
      if (parent[u] == s) ++degree_s;
    }

    for (auto [v, weight_v] : graph[u]) {
      if (!used[v] && weight_v < distances[v]) {
        parent[v] = u;
        distances[v] = weight_v;
        queue.push({v, weight_v});
      }
    }
  }
  return total_weight;
}

int MST::RebuildMST(int s, int d) {
  int current_weight = tree_weight;
  int deg_s = degree_s;

  while (deg_s > d) {
    for (const auto& edge : tree) {
      if (edge.from != s && edge.to != s) continue;
      int x = (edge.from == s) ? edge.to : edge.from;
      std::vector<bool> region_with_x(n, false);
      std::vector<int> st = {x};
      region_with_x[x] = true;

      while (!st.empty()) {
        int u = st.back();
        st.pop_back();

        for (const auto& te : tree) {
          if (te.from == edge.from && te.to == edge.to) continue;
        }
      }
    }
  }
}