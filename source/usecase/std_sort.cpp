#include <functional>

#include "include/solutions/solutions_impl.hpp"

int main() {
  solution_ns::SortingProblemSolution<int, std::less, solution_ns::StdSortTag> sorter;
  sorter.input();
  sorter.sort();
  sorter.output();

  return 0;
}
