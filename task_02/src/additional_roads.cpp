#include "additional_roads.hpp"

void AdditionalRoads::GetSCC() {
  for (int i = 0; i < graf.size(); ++i) {
    if (tin[i] == 2e9) DFS(i);
  }
}

void AdditionalRoads::DFS(int u) {
  it_stack.push({u, 0});
  tin[u] = ++timer;
  low[u] = tin[u];
  stack.push(u);
  on_stack[u] = true;

  while (!it_stack.empty()) {
    int current = it_stack.top().vertex;
    int index = it_stack.top().index;

    if (index < graf[current].size()) {
      int v = graf[current][index];
      it_stack.top().index = ++index;

      if (tin[v] == 2e9) {
        tin[v] = ++timer;
        low[v] = tin[v];
        stack.push(v);
        on_stack[v] = true;
        it_stack.push({v, 0});
      } else if (on_stack[v]) {
        low[current] = std::min(low[current], tin[v]);
      }
    } else {
      if (tin[current] == low[current]) {
        components.push_back({});
        while (stack.top() != current) {
          components.back().push_back(stack.top());
          on_stack[stack.top()] = false;
          stack.pop();
        }
        components.back().push_back(current);
        on_stack[current] = false;
        stack.pop();
      }
      it_stack.pop();
      if (!it_stack.empty()) {
        int parent = it_stack.top().vertex;
        low[parent] = std::min(low[parent], low[current]);
      }
    }
  }
}

int AdditionalRoads::GetAmountNewRoads() {
  GetSCC();
  if (components.size() == 1) return 0;

  for (int i = 0; i < components.size(); ++i) {
    for (int u : components[i]) components_id[u] = i;
  }

  has_in.assign(components.size(), false);
  has_out.assign(components.size(), false);

  for (int u = 0; u < graf.size(); ++u) {
    for (int v : graf[u]) {
      if (components_id[u] != components_id[v]) {
        has_out[components_id[u]] = true;
        has_in[components_id[v]] = true;
      }
    }
  }

  int not_in{0}, not_out{0};
  for (int i = 0; i < components.size(); ++i) {
    if (!has_in[i]) ++not_in;
    if (!has_out[i]) ++not_out;
  }

  return (std::max(not_in, not_out));
}
