#include <gtest/gtest.h>

#include "LCA.hpp"

TEST(LCATest, SingleVertex) {
  LCA lca(0, std::vector<std::vector<int>>{{}});
  EXPECT_EQ(lca.GetLCA(0, 0), 0);
}

TEST(LCATest, SmallTree) {
  LCA lca(0, std::vector<std::vector<int>>{{1, 2}, {0}, {0, 3, 4}, {2}, {2}});
  EXPECT_EQ(lca.GetLCA(3, 4), 2);
  EXPECT_EQ(lca.GetLCA(1, 3), 0);
  EXPECT_EQ(lca.GetLCA(0, 3), 0);
  EXPECT_EQ(lca.GetLCA(1, 2), 0);
  EXPECT_EQ(lca.GetLCA(4, 1), 0);
  EXPECT_EQ(lca.GetLCA(2, 4), 2);
}

TEST(LCATest, ChainOfFive) {
  LCA lca(0, std::vector<std::vector<int>>{{1}, {0, 2}, {1, 3}, {2, 4}, {3}});
  EXPECT_EQ(lca.GetLCA(0, 4), 0);
  EXPECT_EQ(lca.GetLCA(3, 4), 3);
  EXPECT_EQ(lca.GetLCA(1, 3), 1);
  EXPECT_EQ(lca.GetLCA(2, 2), 2);
  EXPECT_EQ(lca.GetLCA(4, 0), 0);
}

TEST(LCATest, Star) {
  LCA lca(0, std::vector<std::vector<int>>{{1, 2, 3, 4}, {0}, {0}, {0}, {0}});
  EXPECT_EQ(lca.GetLCA(1, 3), 0);
  EXPECT_EQ(lca.GetLCA(2, 4), 0);
  EXPECT_EQ(lca.GetLCA(1, 1), 1);
  EXPECT_EQ(lca.GetLCA(0, 4), 0);
}

TEST(LCATest, TwoSubtrees) {
  LCA lca(0, std::vector<std::vector<int>>{
                 {1, 2}, {0, 3, 4}, {0, 5, 6}, {1}, {1}, {2}, {2}});
  EXPECT_EQ(lca.GetLCA(3, 6), 0);
  EXPECT_EQ(lca.GetLCA(3, 4), 1);
  EXPECT_EQ(lca.GetLCA(5, 6), 2);
  EXPECT_EQ(lca.GetLCA(4, 5), 0);
  EXPECT_EQ(lca.GetLCA(1, 6), 0);
  EXPECT_EQ(lca.GetLCA(2, 5), 2);
  EXPECT_EQ(lca.GetLCA(3, 3), 3);
}

TEST(LCATest, SymmetricArguments) {
  LCA lca(0, std::vector<std::vector<int>>{
                 {1, 2}, {0, 3, 4}, {0, 5, 6}, {1}, {1}, {2}, {2}});
  EXPECT_EQ(lca.GetLCA(3, 6), lca.GetLCA(6, 3));
  EXPECT_EQ(lca.GetLCA(4, 5), lca.GetLCA(5, 4));
  EXPECT_EQ(lca.GetLCA(1, 2), lca.GetLCA(2, 1));
}

TEST(LCATest, RootIsNotZero) {
  LCA lca(1, std::vector<std::vector<int>>{{1}, {0, 2, 3}, {1}, {1}});
  EXPECT_EQ(lca.GetLCA(0, 2), 1);
  EXPECT_EQ(lca.GetLCA(2, 3), 1);
  EXPECT_EQ(lca.GetLCA(0, 3), 1);
  EXPECT_EQ(lca.GetLCA(0, 0), 0);
}

TEST(LCATest, BiggerTree) {
  LCA lca(0, std::vector<std::vector<int>>{{1, 2},
                                           {0, 3, 4},
                                           {0, 5},
                                           {1},
                                           {1, 6, 7},
                                           {2, 8},
                                           {4},
                                           {4},
                                           {5, 9},
                                           {8}});
  EXPECT_EQ(lca.GetLCA(6, 7), 4);
  EXPECT_EQ(lca.GetLCA(6, 9), 0);
  EXPECT_EQ(lca.GetLCA(3, 9), 0);
  EXPECT_EQ(lca.GetLCA(8, 9), 8);
  EXPECT_EQ(lca.GetLCA(7, 5), 0);
  EXPECT_EQ(lca.GetLCA(4, 8), 0);
  EXPECT_EQ(lca.GetLCA(6, 4), 4);
  EXPECT_EQ(lca.GetLCA(9, 2), 2);
}

TEST(LCATest, ManyQueriesOnSameObject) {
  LCA lca(0, std::vector<std::vector<int>>{{1}, {0, 2}, {1, 3}, {2}});
  EXPECT_EQ(lca.GetLCA(2, 3), 2);
  EXPECT_EQ(lca.GetLCA(0, 3), 0);
  EXPECT_EQ(lca.GetLCA(1, 1), 1);
  EXPECT_EQ(lca.GetLCA(3, 1), 1);
  EXPECT_EQ(lca.GetLCA(0, 0), 0);
}
