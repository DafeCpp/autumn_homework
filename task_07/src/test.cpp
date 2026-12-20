#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

#include "rmq_tree.hpp"

namespace task_07 {
namespace {

TEST(MinSegmentTree, ReadmeExample) {
  MinSegmentTree tree({5, 3, 7, 3, 2});
  EXPECT_EQ(tree.QueryMin(2, 5), 2);
  tree.Set(3, 1);
  EXPECT_EQ(tree.QueryMin(1, 3), 1);
  EXPECT_EQ(tree.QueryMin(3, 3), 1);
  tree.Set(5, 10);
  EXPECT_EQ(tree.QueryMin(4, 5), 3);
}

TEST(MinSegmentTree, SingleElement) {
  MinSegmentTree tree({-42});
  EXPECT_EQ(tree.QueryMin(1, 1), -42);
  tree.Set(1, 100);
  EXPECT_EQ(tree.QueryMin(1, 1), 100);
}

TEST(MinSegmentTree, MatchesNaiveAfterUpdates) {
  std::vector<std::int64_t> arr = {9, -1, 4, 4, 0, -7, 12, 3, 8};
  MinSegmentTree tree(arr);

  const auto check_all = [&]() {
    for (std::size_t l = 1; l <= arr.size(); ++l) {
      std::int64_t expected = arr[l - 1];
      for (std::size_t r = l; r <= arr.size(); ++r) {
        expected = std::min(expected, arr[r - 1]);
        EXPECT_EQ(tree.QueryMin(l, r), expected);
      }
    }
  };

  check_all();
  arr[0] = -100;
  tree.Set(1, -100);
  arr[5] = 50;
  tree.Set(6, 50);
  arr[8] = -200;
  tree.Set(9, -200);
  check_all();
}

TEST(MinSegmentTree, LargeInputPerformance) {
  constexpr std::size_t kN = 200000;
  std::vector<std::int64_t> arr(kN);
  for (std::size_t i = 0; i < kN; ++i) {
    arr[i] = static_cast<std::int64_t>(kN - i);
  }
  MinSegmentTree tree(arr);
  for (std::size_t i = 1; i <= kN; i += 100) {
    tree.Set(i, static_cast<std::int64_t>(i % 1000 - 500));
  }
  std::int64_t acc = 0;
  for (std::size_t i = 1; i + 500 <= kN; i += 10) {
    acc += tree.QueryMin(i, i + 500);
  }
  EXPECT_NE(acc, 0);
}

TEST(MinSegmentTree, InvalidArgumentsThrow) {
  EXPECT_THROW(MinSegmentTree({}), std::invalid_argument);
  MinSegmentTree tree({1, 2, 3});
  EXPECT_THROW(tree.Set(0, 5), std::out_of_range);
  EXPECT_THROW(tree.Set(4, 5), std::out_of_range);
  EXPECT_THROW(tree.QueryMin(0, 2), std::out_of_range);
  EXPECT_THROW(tree.QueryMin(3, 2), std::out_of_range);
  EXPECT_THROW(tree.QueryMin(1, 4), std::out_of_range);
}

}  // namespace
}  // namespace task_07