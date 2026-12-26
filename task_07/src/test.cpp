#include <gtest/gtest.h>

#include <vector>

#include "segment_tree.hpp"

TEST(Task07, SampleFromStatement) {
  SegmentTree st({5, 3, 7, 3, 2});
  ASSERT_EQ(2, st.GetMin(1, 4));
  st.SetVal(2, 1);
  ASSERT_EQ(1, st.GetMin(0, 2));
  ASSERT_EQ(1, st.GetMin(2, 2));
  st.SetVal(4, 10);
  ASSERT_EQ(3, st.GetMin(3, 4));
}

TEST(Task07, SingleElementAndNegatives) {
  SegmentTree st({-100});
  ASSERT_EQ(-100, st.GetMin(0, 0));
  st.SetVal(0, -50);
  ASSERT_EQ(-50, st.GetMin(0, 0));
}
