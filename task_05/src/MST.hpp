#pragma once

#include <queue>
#include <set>
#include <vector>

struct VertexWeight {
  int to;
  int weight;
  bool operator>(const VertexWeight& v) const { return weight > v.weight; }
};

struct Edge {
  int from;
  int to;
  int weight;

  bool operator<(const Edge& other) const {
    if (from != other.from) return from < other.from;
    return to < other.to;
  }
};

struct MST {
  MST(int s, int d, const std::vector<std::vector<VertexWeight>>& graph)
      : graph(graph), n(graph.size()) {
    tree_weight = BuildMST(s);
    if (degree_s > d) {
      tree_weight = RebuildMST(s, d);
    }
  }
  int tree_weight = 0;

 private:
  int BuildMST(int s);
  std::set<Edge> tree;
  std::vector<std::vector<VertexWeight>> graph;
  int n;
  int degree_s = 0;
  int RebuildMST(int s, int d);
};