#include <gtest/gtest.h>
#include "../../lib/src/util.hpp"
#include <vector>

TEST(MstDegreeConstraint, Example1) {
    int n = 4, s = 2, d = 2;
    std::vector<MstEdge> edges = {
        {1, 2, 1}, {2, 3, 2}, {2, 4, 3}, {1, 3, 4}
    };
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    ASSERT_TRUE(res.possible);
    EXPECT_EQ(res.total_weight, 8);
}

TEST(MstDegreeConstraint, Example2) {
    int n = 4, s = 2, d = 2;
    std::vector<MstEdge> edges = {
        {1, 2, 1}, {2, 3, 2}, {2, 4, 3}
    };
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    EXPECT_FALSE(res.possible);
}

TEST(MstDegreeConstraint, SingleVertex) {
    int n = 1, s = 1, d = 0;
    std::vector<MstEdge> edges;
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    ASSERT_TRUE(res.possible);
    EXPECT_EQ(res.total_weight, 0);
}

TEST(MstDegreeConstraint, SimplePath) {
    int n = 3, s = 2, d = 1;
    std::vector<MstEdge> edges = {
        {1, 2, 1}, {2, 3, 1}
    };
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    EXPECT_FALSE(res.possible);
}

TEST(MstDegreeConstraint, TriangleWithD2) {
    int n = 3, s = 1, d = 2;
    std::vector<MstEdge> edges = {
        {1, 2, 1}, {1, 3, 1}, {2, 3, 2}
    };
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    ASSERT_TRUE(res.possible);
    EXPECT_EQ(res.total_weight, 2);
}

TEST(MstDegreeConstraint, TriangleWithD1) {
    int n = 3, s = 1, d = 1;
    std::vector<MstEdge> edges = {
        {1, 2, 1}, {1, 3, 1}, {2, 3, 2}
    };
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    ASSERT_TRUE(res.possible);
    EXPECT_EQ(res.total_weight, 3);
}

TEST(MstDegreeConstraint, StarWithD1) {
    int n = 4, s = 1, d = 1;
    std::vector<MstEdge> edges = {
        {1, 2, 1}, {1, 3, 1}, {1, 4, 1},
        {2, 3, 10}, {2, 4, 10}, {3, 4, 10}
    };
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    ASSERT_TRUE(res.possible);
    EXPECT_EQ(res.total_weight, 21); 
}

TEST(MstDegreeConstraint, IsolatedNode) {
    int n = 2, s = 1, d = 0;
    std::vector<MstEdge> edges = {
        {1, 2, 5}
    };
    auto res = FindMstWithDegreeConstraint(n, s, d, edges);
    EXPECT_FALSE(res.possible);
}