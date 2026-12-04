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
      tree.insert({std::min(parent[u], u), std::max(parent[u], u), weight_u});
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

/*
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
  */

int MST::RebuildMST(int s, int d) {
  while (degree_s > d) {
    std::vector<std::vector<VertexWeight>> current_tree(n);
    for (const auto& e : tree) {
      current_tree[e.from].push_back({e.to, e.weight});
      current_tree[e.to].push_back({e.from, e.weight});
    }

    std::vector<int> component_id(
        n, -1);  // номер компоненты каждой вершины, -1 у s
    std::vector<Edge>
        component_edge;  // ребра кототрые связывали компоненту и s

    for (const auto& edge : tree) {
      if (edge.from != s && edge.to != s) continue;
      int x = (edge.from == s) ? edge.to : edge.from;
      int comp_id = static_cast<int>(component_edge.size());
      component_edge.push_back(edge);

      std::vector<int> stack = {x};
      component_id[x] = comp_id;
      while (!stack.empty()) {
        int u = stack.back();
        stack.pop_back();
        for (auto [v, w] : current_tree[u]) {
          if (u == x && v == s) continue;
          if (v != s && component_id[v] == -1) {
            component_id[v] = comp_id;
            stack.push_back(v);
          }
        }
      }
    }

    // для каждой компоненты ищем самое дешёвое ребро наружу, не инцидентное s
    int k = component_edge.size();
    std::vector<int> best_delta(k, 2e6);
    std::vector<Edge> best_edge(k);

    for (int u = 0; u < n; ++u) {
      if (u == s) continue;
      for (auto [v, w] : graph[u]) {
        if (v == s) continue;
        if (component_id[u] == component_id[v]) continue;
        int c = component_id[u];
        if (w - component_edge[c].weight < best_delta[c]) {
          best_delta[c] = w - component_edge[c].weight;
          best_edge[c] = {std::min(u, v), std::max(u, v), w};
        }
      }
    }

    int best_c = -1;
    for (int c = 0; c < k; ++c) {
      if (best_delta[c] < (best_c == -1 ? 2e6 : best_delta[best_c])) best_c = c;
    }
    if (best_c == -1) return -1;

    tree.erase(component_edge[best_c]);
    tree.insert(best_edge[best_c]);
    tree_weight += best_delta[best_c];
    --degree_s;
  }
  return tree_weight;
}
