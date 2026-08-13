#include "pair_graph.hpp"

#include <cassert>
#include <utility>
#include <vector>

int main()
{
  PairGraph g(3, 3);
  g.set(0, 1);
  g.set(2, 2);

  const PairGraph& cg = g;
  assert(cg.isPair(0, 1));
  assert(!cg.isPair(0, 0));
  assert(cg.numPairs() == 2);

  std::vector<std::pair<int, int>> ps = cg.pairs();
  assert(ps.size() == 2);
  assert(ps[0] == std::make_pair(0, 1));
  assert(ps[1] == std::make_pair(2, 2));

  return 0;
}
