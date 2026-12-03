#include <gtest/gtest.h>
#include "../../lib/src/util.hpp"
#include <vector>

TEST(Johnson, Example1) {
    int n = 4;
    std::vector<WeightedEdge> edges = {
        {1, 2, 2}, {1, 3, 5}, {3, 2, -4}, {2, 4, 3}, {3, 4, 6}
    };
    auto res = JohnsonShortestPaths(n, edges);
    ASSERT_FALSE(res.has_negative_cycle);
    
    EXPECT_EQ(res.dist[1][1], 0);
    EXPECT_EQ(res.dist[1][2], 1);
    EXPECT_EQ(res.dist[1][3], 5);
    EXPECT_EQ(res.dist[1][4], 4);
    
    EXPECT_EQ(res.dist[2][2], 0);
    EXPECT_EQ(res.dist[2][4], 3);
    
    EXPECT_EQ(res.dist[3][2], -4);
    EXPECT_EQ(res.dist[3][3], 0);
    EXPECT_EQ(res.dist[3][4], -1);
    
    EXPECT_EQ(res.dist[4][4], 0);
}

TEST(Johnson, NegativeCycleExample2) {
    int n = 3;
    std::vector<WeightedEdge> edges = {
        {1, 2, 1}, {2, 3, -2}, {3, 1, -1}
    };
    auto res = JohnsonShortestPaths(n, edges);
    EXPECT_TRUE(res.has_negative_cycle);
}

TEST(Johnson, SingleVertex) {
    int n = 1;
    std::vector<WeightedEdge> edges;
    auto res = JohnsonShortestPaths(n, edges);
    ASSERT_FALSE(res.has_negative_cycle);
    EXPECT_EQ(res.dist[1][1], 0);
}

TEST(Johnson, IsolatedNegativeCycle) {
    int n = 3;
    std::vector<WeightedEdge> edges = {
        {2, 3, -5}, {3, 2, -5}
    };
    auto res = JohnsonShortestPaths(n, edges);
    EXPECT_TRUE(res.has_negative_cycle);
}

TEST(Johnson, NegativeSelfLoop) {
    int n = 2;
    std::vector<WeightedEdge> edges = {
        {1, 2, 5}, {1, 1, -1}
    };
    auto res = JohnsonShortestPaths(n, edges);
    EXPECT_TRUE(res.has_negative_cycle);
}

TEST(Johnson, ZeroWeightCycle) {
    int n = 2;
    std::vector<WeightedEdge> edges = {
        {1, 2, 0}, {2, 1, 0}
    };
    auto res = JohnsonShortestPaths(n, edges);
    ASSERT_FALSE(res.has_negative_cycle);
    EXPECT_EQ(res.dist[1][2], 0);
}

TEST(Johnson, MultiEdgesAndPositiveLoops) {
    int n = 2;
    std::vector<WeightedEdge> edges = {
        {1, 2, 10}, {1, 2, 5}, {1, 1, 0}
    };
    auto res = JohnsonShortestPaths(n, edges);
    ASSERT_FALSE(res.has_negative_cycle);
    EXPECT_EQ(res.dist[1][2], 5);
}

TEST(Johnson, UnreachablePairs) {
    int n = 3;
    std::vector<WeightedEdge> edges = {
        {1, 2, 5}
    };
    auto res = JohnsonShortestPaths(n, edges);
    ASSERT_FALSE(res.has_negative_cycle);
    
    EXPECT_EQ(res.dist[1][2], 5);
    EXPECT_EQ(res.dist[1][3], 1e18);
    EXPECT_EQ(res.dist[2][1], 1e18);
    EXPECT_EQ(res.dist[3][1], 1e18);
}