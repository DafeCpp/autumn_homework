#pragma once

#include <vector>


extern std::vector<std::vector<int>> graph;
extern std::vector<int> tin, ret;
extern std::vector<bool> used;
extern std::vector<bool> articulation;
extern std::vector<std::pair<int, int>> bridges;
void dfs(int v, int parent);