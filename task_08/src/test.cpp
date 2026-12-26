#include <gtest/gtest.h>

#include "lca.hpp"

TEST(Task08, SampleTree) {
  LCATree lca(6);
  lca.AddEdge(0, 1);
  lca.AddEdge(0, 2);
  lca.AddEdge(1, 3);
  lca.AddEdge(1, 4);
  lca.AddEdge(3, 5);
  lca.Build(0);

  ASSERT_EQ(1, lca.GetLCA(5, 4));
  ASSERT_EQ(0, lca.GetLCA(5, 2));
  ASSERT_EQ(1, lca.GetLCA(5, 1));
  ASSERT_EQ(3, lca.GetLCA(3, 3));
}

TEST(Task08, BambooTree) {
  LCATree lca(5);
  for (int i = 0; i < 4; i++) {
    lca.AddEdge(i, i + 1);
  }
  lca.Build(0);

  ASSERT_EQ(2, lca.GetLCA(2, 4));
  ASSERT_EQ(0, lca.GetLCA(0, 4));
}
