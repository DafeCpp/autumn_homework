#include <gtest/gtest.h>
#include "../../lib/src/util.hpp"
#include <vector>

TEST(LcaTree, SimpleTree) {
    int n = 5;
    std::vector<std::vector<int>> adj(n + 1);
    adj[1] = {2, 3};
    adj[2] = {1, 4, 5};
    adj[3] = {1};
    adj[4] = {2};
    adj[5] = {2};

    LcaTree lca(n, adj);

    EXPECT_EQ(lca.GetLca(4, 5), 2);
    EXPECT_EQ(lca.GetLca(4, 3), 1);
    EXPECT_EQ(lca.GetLca(2, 3), 1);
    EXPECT_EQ(lca.GetLca(1, 1), 1);
    EXPECT_EQ(lca.GetLca(4, 4), 4);
    EXPECT_EQ(lca.GetLca(5, 3), 1);
}

TEST(LcaTree, LineTree) {
    int n = 5;
    std::vector<std::vector<int>> adj(n + 1);
    for (int i = 1; i < n; ++i) {
        adj[i].push_back(i + 1);
        adj[i + 1].push_back(i);
    }

    LcaTree lca(n, adj);

    EXPECT_EQ(lca.GetLca(1, 5), 1);
    EXPECT_EQ(lca.GetLca(5, 3), 3);
    EXPECT_EQ(lca.GetLca(2, 4), 2);
}

TEST(LcaTree, Distance) {
    int n = 5;
    std::vector<std::vector<int>> adj(n + 1);
    adj[1] = {2, 3};
    adj[2] = {1, 4, 5};
    adj[3] = {1};
    adj[4] = {2};
    adj[5] = {2};

    LcaTree lca(n, adj);

    EXPECT_EQ(lca.GetDistance(4, 5), 2);
    EXPECT_EQ(lca.GetDistance(4, 3), 3);
    EXPECT_EQ(lca.GetDistance(1, 1), 0);
}