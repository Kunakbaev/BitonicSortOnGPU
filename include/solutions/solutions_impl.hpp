#pragma once

#include <iostream>
#include <vector>
#include <limits>
#include <string_view>

#include "bitonic_sorts.hpp"

namespace solution_ns {

struct CpuBitonicSortTag {};
struct GpuBitonicSortTag {};
struct StdSortTag {};

template <typename T, template <typename> typename Compare, typename SolutionTag>
class SortingProblemSolution {
 public:
  SortingProblemSolution() = default;

  void input() {
    std::size_t num_elems{};
    try_to_read(num_elems);
    if (num_elems > kMaxInputArrLen) {
      std::cerr << kArrSizeTooBigErrMsg << kMaxInputArrLen << std::endl;
      return;
    }

    arr_.resize(num_elems);
    for (auto& it : arr_) {
      if (!try_to_read(it)) {
        // maybe it's okay to make a while try loop, since buffer is cleared
        return;
      }
    }
  }

  void sort() {
    sort_impl(SolutionTag{});
  }

  void output() {
    for (const auto& it : arr_) {
      std::cout << it << " ";
    }

    std::cout << std::endl;
  }

 private:
  template <typename U>
  bool try_to_read(U& value) {
    if (std::cin.eof()) {
      // std::cerr << "EOF was reached, no more input\n";
      return false;
    }

    std::cin >> value;
    if (std::cin.fail()) {
      // though not quite correct as T can be any type, not necessarily a number
      std::cerr << kInvalidNumberFormatErrMsg << std::endl;
      std::cin.clear(); // clears errors flags

      // discard invalid input that was left over in input buffer till next new line symbol
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return false;
    }

    return true;
  }

  void sort_impl(CpuBitonicSortTag /*unused*/) {
    bitonic_sorts::CpuBitonicSorter<T, Compare> sorter(arr_);
    sorter.sort();
  }

  void sort_impl(GpuBitonicSortTag /*unused*/) {
    
  }
  
  void sort_impl(StdSortTag /*unused*/) {
    std::sort(arr_.begin(), arr_.end());
  }

 private:
  static constexpr std::size_t kMaxInputArrLen = std::numeric_limits<std::size_t>::max();
  static constexpr std::string_view kArrSizeTooBigErrMsg = "Error, inputted array size is too big. Max possible size is ";
  static constexpr std::string_view kInvalidNumberFormatErrMsg = "Invalid input. Expected a number. Please, try again...";

 private:
  std::vector<T> arr_;
};


} // namespace solution
