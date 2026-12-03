#include <iostream>
#include <vector>
#include "../../lib/src/util.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s, d;
    if (!(std::cin >> n >> m >> s >> d)) return 0;

    std::vector<MstEdge> edges;
    edges.reserve(m);
    for (int i = 0; i < m; ++i) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        edges.push_back({u, v, w});
    }

    MstDegreeResult res = FindMstWithDegreeConstraint(n, s, d, edges);

    if (!res.possible) {
        std::cout << "Невозможно построить остовное дерево с заданным ограничением степени\n";
    } else {
        std::cout << res.total_weight << "\n";
    }

    return 0;
}