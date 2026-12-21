#include <algorithm>
#include <gtest/gtest.h>
#include "task3.hpp"

TEST(Task3, Chain) {
    // Граф: 1 — 2 — 3
    graph = {{}, {2}, {1, 3}, {2}};
    tin.assign(4, 0);
    ret.assign(4, 0);
    used.assign(4, false);
    articulation.assign(4, false);
    bridges.clear();

    dfs(1, -1);

    EXPECT_FALSE(articulation[1]);
    EXPECT_TRUE(articulation[2]);
    EXPECT_FALSE(articulation[3]);

    std::vector<std::pair<int, int>> expected = {{1, 2}, {2, 3}};


    std::sort(bridges.begin(), bridges.end());
    EXPECT_EQ(bridges, expected);
}

TEST(Task3, Triangle) {
    // Граф: 1 — 2 — 3 — 1
    graph = {{}, {2, 3}, {1, 3}, {1, 2}};
    tin.assign(4, 0);
    ret.assign(4, 0);
    used.assign(4, false);
    articulation.assign(4, false);
    bridges.clear();

    dfs(1, -1);

    EXPECT_FALSE(articulation[1]);
    EXPECT_FALSE(articulation[2]);
    EXPECT_FALSE(articulation[3]);
    EXPECT_TRUE(bridges.empty());
}