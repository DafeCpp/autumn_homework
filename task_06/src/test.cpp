#include <gtest/gtest.h>
#include "../../lib/src/util.hpp"
#include <vector>

TEST(MaxFlow, SimpleGraph) {
    int n = 4;
    std::vector<std::vector<int>> edges = {
        {1, 2}, {1, 3}, {2, 4}, {3, 4}
    };
    std::vector<long long> caps = {10, 10, 10, 10};
    EXPECT_EQ(MaxFlow(n, 1, 4, edges, caps), 20);
}

TEST(MaxFlow, SingleEdge) {
    int n = 2;
    std::vector<std::vector<int>> edges = {{1, 2}};
    std::vector<long long> caps = {15};
    EXPECT_EQ(MaxFlow(n, 1, 2, edges, caps), 15);
}

TEST(MaxFlow, ZeroCapacity) {
    int n = 2;
    std::vector<std::vector<int>> edges = {{1, 2}};
    std::vector<long long> caps = {0};
    EXPECT_EQ(MaxFlow(n, 1, 2, edges, caps), 0);
}

TEST(MaxFlow, NoPath) {
    int n = 3;
    std::vector<std::vector<int>> edges = {{1, 2}};
    std::vector<long long> caps = {10};
    // Сток 3 недостижим
    EXPECT_EQ(MaxFlow(n, 1, 3, edges, caps), 0);
}

TEST(MaxFlow, MultiplePaths) {
    int n = 5;
    std::vector<std::vector<int>> edges = {
        {1, 2}, {1, 3}, {2, 4}, {3, 4}, {4, 5}
    };
    std::vector<long long> caps = {5, 5, 5, 5, 100};
    // Поток ограничен пропускной способностью ребер в 4
    EXPECT_EQ(MaxFlow(n, 1, 5, edges, caps), 10);
}

TEST(MaxFlow, ComplexNetwork) {
    int n = 6;
    std::vector<std::vector<int>> edges = {
        {1, 2}, {1, 3}, {2, 4}, {3, 4}, {2, 5}, {3, 5}, {4, 6}, {5, 6}
    };
    std::vector<long long> caps = {4, 3, 2, 3, 2, 1, 4, 2};
    EXPECT_EQ(MaxFlow(n, 1, 6, edges, caps), 6);
}

TEST(MaxFlow, SourceIsSink) {
    int n = 1;
    std::vector<std::vector<int>> edges = {};
    std::vector<long long> caps = {};
    // Если исток и сток совпадают (хотя по условию такого быть не должно), 
    // поток бесконечен, но алгоритм вернет 0, так как нет путей.
    EXPECT_EQ(MaxFlow(n, 1, 1, edges, caps), 0);
}