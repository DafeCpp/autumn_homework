#include <gtest/gtest.h>
#include "task1.hpp"

TEST(Test, SimpleChain) {
  std::map<char, std::vector<char>> graph = {
      {'a', {'b'}},
      {'b', {'c'}},
      {'c', {}}
  };
  std::vector<char> expected = {'c', 'b', 'a'};
  ASSERT_EQ(CanDownload(graph), expected);
}

TEST(Test, Cycle) {
  std::map<char, std::vector<char>> graph = {
      {'a', {'b'}},
      {'b', {'a'}}
  };
  std::vector<char> expected = {};
  ASSERT_EQ(CanDownload(graph), expected);
}

TEST(Test, SelfLoop) {
  std::map<char, std::vector<char>> graph = {
      {'a', {'a'}}
  };
  std::vector<char> expected = {};
  ASSERT_EQ(CanDownload(graph), expected);
}

TEST(Test, Diamond) {
  std::map<char, std::vector<char>> graph = {
      {'a', {'b', 'c'}},
      {'b', {'d'}},
      {'c', {'d'}},
      {'d', {}}
  };
  std::vector<char> expected = {'d', 'b', 'c', 'a'};
  ASSERT_EQ(CanDownload(graph), expected);
}
