#include "RMQ.hpp"

#include <cmath>

void RMQ::BuildTable() {
  if (array.size() == 0) return;

  int size_table = (int)std::log2(array.size()) + 1;
  table.assign(size_table, {});
  table[0] = array;
  for (int i = 1; i < size_table; ++i) {
    int length = 1 << i;
    int count = array.size() - length + 1;
    table[i].resize(count);
    for (int j = 0; j < count; ++j) {
      table[i][j] = std::min(table[i - 1][j], table[i - 1][j + (1 << (i - 1))]);
    }
  }
}

int RMQ::GetMinimum(int left, int right) {
  int length = right - left + 1;
  int k = (int)std::log2(length);
  return std::min(table[k][left], table[k][right - (1 << k) + 1]);
}

void RMQ::UpdateTable(int i, int new_x) {
  array[i] = new_x;
  BuildTable();
}