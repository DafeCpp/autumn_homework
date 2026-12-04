#include <iostream>
#include <map>
#include <vector>
#include "task1.hpp"

int main() {
    int n, m;
    if (!(std::cin >> n >> m)) return 0;

    std::map<char, std::vector<char>> graph;

    for (int i = 0; i < m; ++i) {
        char after, before;
        std::cin >> after >> before;

        graph[after].push_back(before);
        graph[before];
    }

    std::vector<char> result = CanDownload(graph);

    if (result.empty() && n > 0) {
        std::cout << -1 << "\n";
    } else {
        for (size_t i = 0; i < result.size(); ++i) {
            std::cout << result[i] << (i + 1 == result.size() ? "" : " ");
        }
        std::cout << "\n";
    }

    return 0;
}
