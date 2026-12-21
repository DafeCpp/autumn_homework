#include <iostream>
#include <vector>
#include <algorithm>
#include "task3.hpp"

int main() {
    int n, m;
    std::cin >> n >> m;

    graph.resize(n + 1);
    tin.resize(n + 1);
    ret.resize(n + 1);
    used.resize(n + 1, false);
    articulation.resize(n + 1, false);

    for (int i = 0; i < m; i++) {
        int u, v;
        std::cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    for (int v = 1; v <= n; v++) {
        if (!used[v]) {
            dfs(v, -1);
        }
    }

    std::vector<int> vertices;

    for (int v = 1; v <= n; v++) {
        if (articulation[v]) {
            vertices.push_back(v);
        }
    }

    std::sort(bridges.begin(), bridges.end());

    std::cout << vertices.size() << '\n';

    if (vertices.empty()) {
        std::cout << '-';
    } else {
        for (int i = 0; i < vertices.size(); i++) {
            if (i > 0) std::cout << ' ';
            std::cout << vertices[i];
        }
    }

    std::cout << '\n' << bridges.size() << '\n';

    if (bridges.empty()) {
        std::cout << '-';
    } else {
        for (int i = 0; i < bridges.size(); i++) {
            if (i > 0) std::cout << "; ";
            std::cout << bridges[i].first << ' ' << bridges[i].second;
        }
    }

    std::cout << '\n';

    return 0;
}
