#include <functional>

#include "logLib.hpp"
#include "../../include/solutions/solutions_impl.hpp"

int main() {
  setLoggingLevel(DEBUG);

  solution_ns::SortingProblemSolution<int, std::less, solution_ns::CpuBitonicSortTag> sorter;
  sorter.input();
  sorter.sort();
  sorter.output();

  return 0;
}
