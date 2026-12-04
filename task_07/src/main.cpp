#include <iostream>

#include "RMQ.hpp"

int main() {
  int N, Q;
  std::cin >> N >> Q;

  std::vector<int> array(N);
  for (int i = 0; i < N; ++i) std::cin >> array[i];
  RMQ rmq = RMQ(array);
  for (int i = 0; i < Q; ++i) {
    int type, a, b;
    std::cin >> type >> a >> b;

    if (type == 1) {
      --a;
      --b;
      std::cout << rmq.GetMinimum(a, b) << "\n";
    } else {
      --a;
      rmq.UpdateTable(a, b);
    }
  }
}
