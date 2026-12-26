#pragma once

#include <algorithm>
#include <climits>
#include <queue>
#include <vector>

struct FlowEdge {
  int to;
  int rev;
  long long cap;
};

class MaxFlow {
  int n;
  std::vector<std::vector<FlowEdge>> adj;
  std::vector<int> in_deg;
  std::vector<int> out_deg;

 public:
  explicit MaxFlow(int n) : n(n), adj(n), in_deg(n, 0), out_deg(n, 0) {}

  void AddEdge(int u, int v, long long cap) {
    if (u == v) return;
    FlowEdge forward = {v, static_cast<int>(adj[v].size()), cap};
    FlowEdge backward = {u, static_cast<int>(adj[u].size()), 0};
    adj[u].push_back(forward);
    adj[v].push_back(backward);
    out_deg[u]++;
    in_deg[v]++;
  }

  long long max_flow_Auto() {
    int s = 0;
    int t = n - 1;
    for (int i = 0; i < n; i++) {
      if (in_deg[i] == 0 && out_deg[i] > 0) {
        s = i;
      }
      if (out_deg[i] == 0 && in_deg[i] > 0) {
        t = i;
      }
    }
    return max_flow(s, t);
  }

  long long max_flow(int s, int t) {
    if (s == t) return 0;
    long long total_flow = 0;

    while (true) {
      std::vector<int> parent_node(n, -1);
      std::vector<int> parent_edge(n, -1);
      std::queue<int> q;

      q.push(s);
      parent_node[s] = s;

      while (!q.empty() && parent_node[t] == -1) {
        int u = q.front();
        q.pop();

        for (int i = 0; i < static_cast<int>(adj[u].size()); i++) {
          const FlowEdge& e = adj[u][i];
          if (parent_node[e.to] == -1 && e.cap > 0) {
            parent_node[e.to] = u;
            parent_edge[e.to] = i;
            q.push(e.to);
          }
        }
      }

      if (parent_node[t] == -1) {
        break;
      }

      long long push = LLONG_MAX;
      for (int v = t; v != s; v = parent_node[v]) {
        int u = parent_node[v];
        int idx = parent_edge[v];
        push = std::min(push, adj[u][idx].cap);
      }

      for (int v = t; v != s; v = parent_node[v]) {
        int u = parent_node[v];
        int idx = parent_edge[v];
        int rev_idx = adj[u][idx].rev;

        adj[u][idx].cap -= push;
        adj[v][rev_idx].cap += push;
      }

      total_flow += push;
    }

    return total_flow;
  }
};
