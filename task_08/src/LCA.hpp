#pragma once
#include <vector>

#include "RMQ.hpp"

class LCA {
 public:
  LCA(int root, std::vector<std::vector<int>> _tree)
      : root(root), tree(std::move(_tree)) {
    n = tree.size();
    TreeTraversal();

    rmq = RMQ(traversal_array);
  }

  int GetLCA(int u, int v);

 private:
  std::vector<std::vector<int>> tree;
  std::vector<int> traversal_array;
  std::vector<int> first;  // первое вхождение вершины в обход
  std::vector<int> depth;
  std::vector<int> parent;

  int root;
  int n;
  RMQ rmq = RMQ({0});

  void TreeTraversal();
};