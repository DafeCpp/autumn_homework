#pragma once

#include <algorithm>
#include <climits>
#include <vector>

class SegmentTree {
  int n;
  std::vector<long long> tree;

  void Build(const std::vector<long long>& a, int v, int tl, int tr) {
    if (tl == tr) {
      tree[v] = a[tl];
    } else {
      int tm = tl + (tr - tl) / 2;
      Build(a, v * 2, tl, tm);
      Build(a, v * 2 + 1, tm + 1, tr);
      tree[v] = std::min(tree[v * 2], tree[v * 2 + 1]);
    }
  }

  long long Query(int v, int tl, int tr, int l, int r) const {
    if (l > r) {
      return LLONG_MAX;
    }
    if (l == tl && r == tr) {
      return tree[v];
    }
    int tm = tl + (tr - tl) / 2;
    return std::min(Query(v * 2, tl, tm, l, std::min(r, tm)),
                    Query(v * 2 + 1, tm + 1, tr, std::max(l, tm + 1), r));
  }

  void Update(int v, int tl, int tr, int pos, long long new_val) {
    if (tl == tr) {
      tree[v] = new_val;
    } else {
      int tm = tl + (tr - tl) / 2;
      if (pos <= tm) {
        Update(v * 2, tl, tm, pos, new_val);
      } else {
        Update(v * 2 + 1, tm + 1, tr, pos, new_val);
      }
      tree[v] = std::min(tree[v * 2], tree[v * 2 + 1]);
    }
  }

 public:
  explicit SegmentTree(const std::vector<long long>& a)
      : n(static_cast<int>(a.size())) {
    tree.assign(4 * n + 4, LLONG_MAX);
    if (n > 0) {
      Build(a, 1, 0, n - 1);
    }
  }

  long long GetMin(int l, int r) const { return Query(1, 0, n - 1, l, r); }

  void SetVal(int pos, long long new_val) { Update(1, 0, n - 1, pos, new_val); }
};