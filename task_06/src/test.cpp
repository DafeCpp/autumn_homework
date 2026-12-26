#include <gtest/gtest.h>

#include "max_flow.hpp"

TEST(Task06, BasicNetwork) {
  MaxFlow mf(4);
  mf.AddEdge(0, 1, 20);
  mf.AddEdge(0, 2, 10);
  mf.AddEdge(1, 2, 5);
  mf.AddEdge(1, 3, 10);
  mf.AddEdge(2, 3, 20);
  ASSERT_EQ(25, mf.max_flow(0, 3));
}

TEST(Task06, BackwardEdgeRedirection) {
  MaxFlow mf(6);
  mf.AddEdge(0, 1, 1);
  mf.AddEdge(0, 2, 1);
  mf.AddEdge(1, 3, 1);
  mf.AddEdge(1, 4, 1);
  mf.AddEdge(2, 3, 1);
  mf.AddEdge(3, 5, 1);
  mf.AddEdge(4, 5, 1);
  ASSERT_EQ(2, mf.max_flow(0, 5));
}

TEST(Task06, DisconnectedSink) {
  MaxFlow mf(3);
  mf.AddEdge(0, 1, 100);
  ASSERT_EQ(0, mf.max_flow(0, 2));
}
