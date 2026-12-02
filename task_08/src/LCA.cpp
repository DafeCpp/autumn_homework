#include "LCA.hpp"

#include <stack>

#include "RMQ.hpp"

void LCA::TreeTraversal() {
  std::stack<int> stack;
  stack.push(root);
  std::vector<int> child_count(n);  // сколько детей уже перебрали

  first.assign(n, -1);
  depth.assign(n, 0);
  parent.assign(n, -1);
  first[root] = 0;

  while (!stack.empty()) {
    int v = stack.top();
    traversal_array.push_back(depth[v] * n + v);

    if (child_count[v] < tree[v].size()) {
      int u = tree[v][child_count[v]++];
      if (u != parent[v]) {
        parent[u] = v;
        depth[u] = depth[v] + 1;
        first[u] = traversal_array.size();
        stack.push(u);
      }
    } else {
      stack.pop();
      if (!stack.empty())
        traversal_array.push_back(depth[stack.top()] * n + stack.top());
    }
  }
}

int LCA::GetLCA(int u, int v) {
  int left = std::min(first[u], first[v]);
  int right = std::max(first[u], first[v]);

  int coded_min = rmq.GetMinimum(left, right);
  return coded_min % n;
}