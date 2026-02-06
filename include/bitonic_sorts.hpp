#pragma once

#include <cstdint>
#include <vector>

namespace bitonic_sorts {

// TODO: put to details
enum class SortTraverseDir {
  ASCENDING, DESCENDING
};

template <typename T>
void cpu_bitonic_sort(std::vector<T>& arr);

template <typename T>
void gpu_bitonic_sort(std::vector<T>& arr);

} // namespace bitonic_sorts
