#pragma once

#include <memory>
#include <optional>
#include <vector>

namespace graph_trace {
class Recorder;
}  // namespace graph_trace

namespace task_01 {

struct Dependency {
  int from;  // Компонент, который требует установки зависимости
  int to;    // Зависимость, которую нужно установить раньше
};

// Строит допустимый порядок установки компонентов 0..n-1.
// Возвращает std::nullopt, если в графе зависимостей есть цикл
// Бросает std::invalid_argument при n < 1 или выходе индексов за 0..n-1
std::optional<std::vector<int>> FindInstallOrder(
    int n, const std::vector<Dependency>& dependencies,
    const std::shared_ptr<graph_trace::Recorder>& trace = {});

}  // namespace task_01