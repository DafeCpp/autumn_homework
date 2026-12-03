#include <iostream>
#include <vector>
#include "../../lib/src/util.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;

    std::vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) {
        std::cin >> a[i];
    }

    SegmentTree st(a);

    for (int i = 0; i < q; ++i) {
        int type;
        std::cin >> type;

        if (type == 1) {
            int l, r;
            std::cin >> l >> r;
            std::cout << st.Query(l, r) << "\n";
        } else if (type == 2) {
            int pos;
            long long x;
            std::cin >> pos >> x;
            st.Update(pos, x);
        }
    }

    return 0;
}
