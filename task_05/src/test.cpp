#include <gtest/gtest.h>

#include <vector>

#include "solution.hpp"

TEST(Task05, SamplePossible) {
  std::vector<Edge> edges = {{1, 2, 1}, {2, 3, 2}, {2, 4, 3}, {1, 3, 4}};
  ASSERT_EQ(8, SolveDegreeConstrainedMST(4, 2, 2, edges));
}

TEST(Task05, SampleImpossible) {
  std::vector<Edge> edges = {{1, 2, 1}, {2, 3, 2}, {2, 4, 3}};
  ASSERT_EQ(-1, SolveDegreeConstrainedMST(4, 2, 2, edges));
}

TEST(Task05, SingleVertex) {
  ASSERT_EQ(0, SolveDegreeConstrainedMST(1, 1, 0, {}));
}

TEST(Task05, LoopsAndMultipleEdges) {
  std::vector<Edge> edges = {
      {1, 1, 1}, {1, 2, 10}, {1, 2, 2}, {2, 3, 3}, {1, 3, 4}};
  ASSERT_EQ(5, SolveDegreeConstrainedMST(3, 1, 1, edges));
  ASSERT_EQ(5, SolveDegreeConstrainedMST(3, 1, 2, edges));
}
