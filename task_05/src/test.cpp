#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "degree_mst.hpp"

namespace task_05 {
namespace {

TEST(DegreeMst, ExampleOne) {
  const std::vector<Edge> edges = {{1, 2, 1}, {2, 3, 2}, {2, 4, 3}, {1, 3, 4}};
  EXPECT_EQ(FindDegreeConstrainedMst(4, 2, 2, edges), 8);
}

TEST(DegreeMst, ExampleTwoImpossible) {
  const std::vector<Edge> edges = {{1, 2, 1}, {2, 3, 2}, {2, 4, 3}};
  EXPECT_FALSE(FindDegreeConstrainedMst(4, 2, 2, edges).has_value());
}

TEST(DegreeMst, SingleVertex) {
  EXPECT_EQ(FindDegreeConstrainedMst(1, 1, 0, {}), 0);
  EXPECT_EQ(FindDegreeConstrainedMst(1, 1, 0, {{1, 1, 5}}), 0);
}

TEST(DegreeMst, ZeroDegreeImpossibleForMultipleVertices) {
  EXPECT_FALSE(FindDegreeConstrainedMst(2, 1, 0, {{1, 2, 1}}).has_value());
}

TEST(DegreeMst, UsesExtraDegreeToReduceWeight) {
  // Без ограничения МОД весит 6 (степень вершины 2 равна 3).
  const std::vector<Edge> edges = {{1, 2, 1}, {2, 3, 2}, {2, 4, 3}, {1, 3, 4}};
  EXPECT_EQ(FindDegreeConstrainedMst(4, 2, 3, edges), 6);
}

TEST(DegreeMst, DoesNotIncreaseDegreeWhenNotBeneficial) {
  // Оптимально оставить deg(1) = 1 (рёбра 1-2 и 2-3, вес 2), даже при d = 2.
  const std::vector<Edge> edges = {{1, 2, 1}, {2, 3, 1}, {1, 3, 10}};
  EXPECT_EQ(FindDegreeConstrainedMst(3, 1, 2, edges), 2);
}

TEST(DegreeMst, ParallelEdgesAndSelfLoops) {
  const std::vector<Edge> edges = {{1, 1, 1}, {1, 2, 10}, {1, 2, 2},
                                   {2, 3, 5}, {2, 3, 3},  {1, 3, 4}};
  EXPECT_EQ(FindDegreeConstrainedMst(3, 1, 1, edges), 5);
  EXPECT_EQ(FindDegreeConstrainedMst(3, 1, 2, edges), 5);
}

TEST(DegreeMst, MultipleSwapsNeeded) {
  // Без вершины 1 граф — цепочка 2-3-4-5 с тяжёлыми рёбрами веса 10.
  // Из вершины 1 есть дешёвые рёбра ко всем вершинам веса 1.
  const std::vector<Edge> edges = {{2, 3, 10}, {3, 4, 10}, {4, 5, 10},
                                   {1, 2, 1},  {1, 3, 1},  {1, 4, 1},
                                   {1, 5, 1}};
  EXPECT_EQ(FindDegreeConstrainedMst(5, 1, 1, edges), 31);
  EXPECT_EQ(FindDegreeConstrainedMst(5, 1, 2, edges), 22);
  EXPECT_EQ(FindDegreeConstrainedMst(5, 1, 3, edges), 13);
  EXPECT_EQ(FindDegreeConstrainedMst(5, 1, 4, edges), 4);
}

TEST(DegreeMst, InvalidInputThrows) {
  EXPECT_THROW(FindDegreeConstrainedMst(0, 1, 0, {}), std::invalid_argument);
  EXPECT_THROW(FindDegreeConstrainedMst(3, 4, 1, {}), std::invalid_argument);
  EXPECT_THROW(FindDegreeConstrainedMst(3, 1, 3, {}), std::invalid_argument);
  EXPECT_THROW(FindDegreeConstrainedMst(3, 1, 1, {{1, 4, 1}}),
               std::invalid_argument);
}

}  // namespace
}  // namespace task_05