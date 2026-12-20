#include "max_flow.hpp"

#include <algorithm>
#include <limits>
#include <queue>
#include <stdexcept>
#include <vector>

namespace task_06 {
namespace {

struct ResidualEdge {
  int to;
  int rev;  // Индекс обратного ребра в списке смежности adj[to].
  std::int64_t cap;
};

void ValidatePipes(int n, const std::vector<Pipe>& pipes) {
  if (n < 1) {
    throw std::invalid_argument("n must be positive");
  }
  for (const auto& pipe : pipes) {
    if (pipe.from < 1 || pipe.from > n || pipe.to < 1 || pipe.to > n) {
      throw std::invalid_argument("vertex index out of range");
    }
    if (pipe.capacity < 0) {
      throw std::invalid_argument("capacity must be non-negative");
    }
  }
}

}  // namespace

std::int64_t MaxFlow(int n, int source, int sink,
                     const std::vector<Pipe>& pipes) {
  ValidatePipes(n, pipes);
  if (source < 1 || source > n || sink < 1 || sink > n) {
    throw std::invalid_argument("source or sink out of range");
  }
  if (source == sink) {
    return 0;
  }

  std::vector<std::vector<ResidualEdge>> adj(n + 1);
  for (const auto& pipe : pipes) {
    if (pipe.from == pipe.to || pipe.capacity == 0) {
      continue;
    }
    const int rev_from = static_cast<int>(adj[pipe.to].size());
    const int rev_to = static_cast<int>(adj[pipe.from].size());
    adj[pipe.from].push_back({pipe.to, rev_from, pipe.capacity});
    adj[pipe.to].push_back({pipe.from, rev_to, 0});
  }

  std::int64_t total_flow = 0;
  std::vector<int> parent_v(n + 1);
  std::vector<int> parent_edge(n + 1);

  while (true) {
    std::fill(parent_v.begin(), parent_v.end(), -1);
    parent_v[source] = source;

    std::queue<int> q;
    q.push(source);

    while (!q.empty() && parent_v[sink] == -1) {
      const int u = q.front();
      q.pop();
      for (int i = 0; i < static_cast<int>(adj[u].size()); ++i) {
        const auto& edge = adj[u][i];
        if (parent_v[edge.to] == -1 && edge.cap > 0) {
          parent_v[edge.to] = u;
          parent_edge[edge.to] = i;
          q.push(edge.to);
        }
      }
    }

    if (parent_v[sink] == -1) {
      break;
    }

    std::int64_t push = std::numeric_limits<std::int64_t>::max();
    for (int v = sink; v != source; v = parent_v[v]) {
      const int u = parent_v[v];
      push = std::min(push, adj[u][parent_edge[v]].cap);
    }

    for (int v = sink; v != source; v = parent_v[v]) {
      const int u = parent_v[v];
      const int idx = parent_edge[v];
      adj[u][idx].cap -= push;
      adj[v][adj[u][idx].rev].cap += push;
    }

    total_flow += push;
  }

  return total_flow;
}

std::int64_t MaxFlowAutoEndpoints(int n, const std::vector<Pipe>& pipes) {
  ValidatePipes(n, pipes);
  if (n == 1) {
    return 0;
  }

  std::vector<int> in_degree(n + 1, 0);
  std::vector<int> out_degree(n + 1, 0);
  for (const auto& pipe : pipes) {
    if (pipe.from == pipe.to) {
      continue;
    }
    ++out_degree[pipe.from];
    ++in_degree[pipe.to];
  }

  int source = 1;
  int sink = n;
  for (int v = 1; v <= n; ++v) {
    if (in_degree[v] == 0 && out_degree[v] > 0) {
      source = v;
      break;
    }
  }
  for (int v = 1; v <= n; ++v) {
    if (out_degree[v] == 0 && in_degree[v] > 0) {
      sink = v;
      break;
    }
  }

  return MaxFlow(n, source, sink, pipes);
}

}  // namespace task_06