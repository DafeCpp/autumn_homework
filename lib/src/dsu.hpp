#include <vector>
struct DSU {
  int n;
  std::vector<int> parent;
  std::vector<int> rank;

  explicit DSU(int n) : n(n), parent(n), rank(n, 0) {
    for (int i = 0; i < n; i++) {
      parent[i] = i;
    }
  }

  int find(int v) {
    if (parent[v] != v) {
      parent[v] = find(parent[v]);
    }
    return parent[v];
  }

  bool unite(int a, int b) {
    a = find(a);
    b = find(b);
    if (a == b) {
      return false;
    }
    if (rank[a] < rank[b]) {
      std::swap(a, b);
    }
    parent[b] = a;
    if (rank[a] == rank[b]) {
      rank[a]++;
    }
    return true;
  }
};