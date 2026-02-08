#include <cstdint>
#include <vector>
#include <limits>

namespace bitonic_sorts {

template <typename T, template <typename> typename Compare>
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

    while (arr_.size() < power_of_two) {
      arr_.emplace_back(get_filler_element());
    }
  }

  T get_filler_element() {
    // max - it's easier to pop_back(), than pop_front()
    return std::numeric_limits<T>::max();
  }

  bool are_equal(const T& lhs, const T& rhs) {
    return !compare_(lhs, rhs) && !compare_(rhs, lhs);
  }

 protected:
  std::vector<T>& arr_;
  Compare<T> compare_;
  // static constexpr T INF_ = std::numeric_limits<T>::max();
};

} // namespace bitonic_sorts
