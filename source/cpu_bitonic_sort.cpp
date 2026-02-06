#include <numeric>

#include "bitonic_sorts.hpp"
#include "general_bitonic_sorter.cpp"

namespace bitonic_sorts {

template <typename T>
class CpuBitonicSorter : public GeneralBitonicSorter<T> {
 private:
  using Base = GeneralBitonicSorter<T>;
  using Base::SortTraverseDir;
  using Base::arr_;

 public:
  void sort() {
    expand_arr_to_power_of_two_size();
    cpu_bitonic_sort_rec(0, arr_.size(), SortTraverseDir::ASCENDING);
  }

 private:
  void cpu_bitonic_sort_rec(std::size_t low, std::size_t size, SortTraverseDir dir) {
    if (arr.size() <= 1) {
      return;
    }

    std::size_t half = size / 2;
    cpu_bitonic_sort_rec(low,        half,        SortTraverseDir::ASCENDING);
    cpu_bitonic_sort_rec(low + half, size - half, SortTraverseDir::DESCENDING);

    cpu_bitonic_merge(low, size, dir);
  }

  void cpu_bitonic_merge(std::size_t low, std::size_t size, SortTraverseDir dir) {
    if (size <= 1) {
      return;
    }

    std::size_t half = size / 2;
    for (std::size_t i = 0; i < half; ++i) {
      compare_and_swap(low + i, low + half + i, dir);
    }

    cpu_bitonic_merge(low, half, dir);
    cpu_bitonic_merge(low + half, size - half, dir);
  }

  void compare_and_swap(std::size_t lhs_ind, std::size_t rhs_ind, SortTraverseDir dir) {
    bool need_swap = dir == SortTraverseDir::ASCENDING
      ? arr_[lhs_ind] > arr_[rhs_ind];
      : arr_[lhs_ind] < arr_[rhs_ind];

    if (need_swap) {
      std::swap(arr_[lhs_ind], arr_[rhs_ind]);
    }
  }

 private:
  std::vector<T>& arr_;
};

} // namespace bitonic_sorts
