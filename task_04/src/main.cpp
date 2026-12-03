#include <iostream>
#include <vector>
#include "../../lib/src/util.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    std::vector<WeightedEdge> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    JohnsonResult res = JohnsonShortestPaths(n, edges);

    if (res.has_negative_cycle) {
        std::cout << "NEGATIVE CYCLE\n";
        return 0;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (j > 1) std::cout << " ";
            if (res.dist[i][j] == 1e18) {
                std::cout << "INF";
            } else {
                std::cout << res.dist[i][j];
            }
        }
        std::cout << "\n";
    }

    return 0;
}
