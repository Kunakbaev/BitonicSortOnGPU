#include <cstdint>
#include <vector>
#include <limits>

namespace bitonic_sorts {

template <typename T>
class GeneralBitonicSorter {
 public:
  GeneralBitonicSorter(std::vector<T>& arr)
    : arr_(arr) {}

 protected:
  // TODO: put to details
  enum class SortTraverseDir {
    ASCENDING, DESCENDING
  };

 protected:
  void expand_arr_to_power_of_two_size() {
    std::size_t power_of_two = 1;
    while (power_of_two < arr_.size()) {
      power_of_two *= 2;
    }

    while (arr.size() < power_of_two) {
      arr.emplace_back(get_neutral());
    }
  }

  T get_neutral() {
    return std::numeric_limits<T>::min();
  }

 protected:
  std::vector<T>& arr_;
  // static constexpr T INF_ = std::numeric_limits<T>::max();
};

} // namespace bitonic_sorts
