#include "task3.hpp"

#include <algorithm>
#include <iostream>
#include <vector>
int timer = 0;

std::vector<std::vector<int>> graph;
std::vector<int> tin, ret;
std::vector<bool> used;
std::vector<bool> articulation;
std::vector<std::pair<int, int>> bridges;

void dfs(int v, int parent) {
  used[v] = true;
  tin[v] = ret[v] = timer++;

  int children = 0;

  for (int to : graph[v]) {
    if (to == parent) continue;

    if (used[to]) {
      ret[v] = std::min(ret[v], tin[to]);
    } else {
      dfs(to, v);
      children++;

      ret[v] = std::min(ret[v], ret[to]);

      if (ret[to] == tin[to]) {
        bridges.push_back({std::min(v, to), std::max(v, to)});
      }

      if (parent != -1 && ret[to] >= tin[v]) {
        articulation[v] = true;
      }
    }
  }

  if (parent == -1 && children >= 2) {
    articulation[v] = true;
  }
}
