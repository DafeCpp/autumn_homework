#include <gtest/gtest.h>

#include "constellation_flight.hpp"

TEST(ConstellationFlightTest, ExampleOne) {
  ConstellationFlight flight({0, 3, 0, 6}, {0, 0, 4, 4}, 25);
  EXPECT_EQ(flight.min_fuel, 34);
}

TEST(ConstellationFlightTest, ExampleTwo) {
  ConstellationFlight flight({0, 100, 101}, {0, 0, 0}, 100);
  EXPECT_EQ(flight.min_fuel, -1);
}

TEST(ConstellationFlightTest, DirectFlight) {
  ConstellationFlight flight({0, 3}, {0, 4}, 25);
  EXPECT_EQ(flight.min_fuel, 25);
}

TEST(ConstellationFlightTest, DirectFlightAtBoundary) {
  ConstellationFlight flight({0, 3}, {0, 4}, 25);
  EXPECT_EQ(flight.min_fuel, 25);
}

TEST(ConstellationFlightTest, JustOutOfRange) {
  ConstellationFlight flight({0, 3}, {0, 4}, 24);
  EXPECT_EQ(flight.min_fuel, -1);
}

TEST(ConstellationFlightTest, DirectBetterThanDetour) {
  ConstellationFlight flight({0, 4, 3}, {0, 0, 4}, 100);
  EXPECT_EQ(flight.min_fuel, 25);
}

TEST(ConstellationFlightTest, DetourBetterThanImpossibleDirect) {
  ConstellationFlight flight({0, 3, 0, 6}, {0, 0, 4, 4}, 25);
  EXPECT_EQ(flight.min_fuel, 34);
}

TEST(ConstellationFlightTest, IntermediateLandings) {
  ConstellationFlight flight({0, 10, 20, 30}, {0, 0, 0, 0}, 100);
  EXPECT_EQ(flight.min_fuel, 300);
}

TEST(ConstellationFlightTest, UnreachableStar) {
  ConstellationFlight flight({0, 1000, 1005}, {0, 0, 0}, 100);
  EXPECT_EQ(flight.min_fuel, -1);
}

TEST(ConstellationFlightTest, TwoStars) {
  ConstellationFlight flight({0, 7}, {0, 7}, 98);
  EXPECT_EQ(flight.min_fuel, 98);
}

TEST(ConstellationFlightTest, SamePointStars) {
  ConstellationFlight flight({5, 5}, {5, 5}, 1);
  EXPECT_EQ(flight.min_fuel, 0);
}

TEST(ConstellationFlightTest, NegativeCoordinates) {
  ConstellationFlight flight({-1000, -998}, {0, 0}, 4);
  EXPECT_EQ(flight.min_fuel, 4);
}

TEST(ConstellationFlightTest, CheaperThroughMiddleStar) {
  ConstellationFlight flight({0, 4, 8}, {0, 3, 0}, 200);
  EXPECT_EQ(flight.min_fuel, 50);
}

TEST(ConstellationFlightTest, LargeCoordinates) {
  ConstellationFlight flight({10000, -10000}, {0, 0}, 400000000LL);
  EXPECT_EQ(flight.min_fuel, 400000000LL);
}

TEST(ConstellationFlightTest, ChooseBestIntermediate) {
  ConstellationFlight flight({0, 3, 0, 6, 6}, {0, 0, 4, 4, 4}, 25);
  EXPECT_EQ(flight.min_fuel, 34);
}
