#pragma once
#include <vector>

struct RMQ {
  RMQ(const std::vector<int> &array) : array(array) { BuildTable(); }
  void UpdateTable(int i, int new_x);
  int GetMinimum(int left, int right);

 private:
  std::vector<int> array;
  std::vector<std::vector<int>> table;
  void BuildTable();
};