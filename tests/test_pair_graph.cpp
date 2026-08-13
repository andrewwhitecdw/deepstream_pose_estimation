#include "pair_graph.hpp"

#include <cassert>
#include <utility>
#include <vector>

int main()
{
  PairGraph pg(2, 2);
  pg.clear();
  pg.set(0, 1);

  const PairGraph &cpg = pg;
  assert(cpg.isPair(0, 1));
  assert(!cpg.isPair(0, 0));
  assert(cpg.numPairs() == 1);

  std::vector<std::pair<int, int>> result = cpg.pairs();
  assert(result.size() == 1);
  assert(result[0] == std::make_pair(0, 1));

  return 0;
}
