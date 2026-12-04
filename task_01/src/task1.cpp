#include "task1.hpp"

const int UNVISITED = 0;
const int VISITED = 1;
const int DONE = 2;

bool HasCycle(char v, std::map<char, std::vector<char>>& graph,
              std::map<char, int>& status, std::vector<char>& result) {
  if (status[v] == VISITED) return true;
  if (status[v] == DONE) return false;

  status[v] = VISITED;

  for (char before : graph[v]) {
    if (HasCycle(before, graph, status, result)) {
      return true;
    }
  }

  status[v] = DONE;
  result.push_back(v);
  return false;
}

std::vector<char> CanDownload(std::map<char, std::vector<char>>& graph) {
  std::map<char, int> status;
  std::vector<char> result;

  for (const auto& [after, before] : graph) {
    if (status[after] == UNVISITED) {
      if (HasCycle(after, graph, status, result)) {
        return {};
      }
    }
  }

  return result;
}
