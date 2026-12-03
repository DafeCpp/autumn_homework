#include <iostream>
#include <vector>
#include "../../lib/src/util.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    std::vector<std::vector<int>> edges;
    std::vector<long long> caps;
    edges.reserve(m);
    caps.reserve(m);

    for (int i = 0; i < m; ++i) {
        int u, v;
        long long c;
        std::cin >> u >> v >> c;
        edges.push_back({u, v});
        caps.push_back(c);
    }

    std::cout << MaxFlow(n, 1, n, edges, caps) << "\n";

    return 0;
}
