#include <iostream>
#include <vector>

#include "segment_tree.hpp"

int main() {
  int n, q;
  if (!(std::cin >> n >> q)) return 0;

  std::vector<long long> a(n);
  for (int i = 0; i < n; i++) {
    std::cin >> a[i];
  }

  SegmentTree st(a);

  for (int i = 0; i < q; i++) {
    int type;
    std::cin >> type;
    if (type == 1) {
      int l, r;
      std::cin >> l >> r;
      std::cout << st.GetMin(l - 1, r - 1) << "\n";
    } else if (type == 2) {
      int idx;
      long long x;
      std::cin >> idx >> x;
      st.SetVal(idx - 1, x);
    }
  }

  return 0;
}
