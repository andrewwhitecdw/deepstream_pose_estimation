// Unit tests for paf_score_graph degenerate sample-count inputs.
#include <cmath>
#include <iostream>
#include <vector>
#include <cassert>

#include "gstnvdsinfer.h"

template <class T>
using Vec1D = std::vector<T>;
template <class T>
using Vec2D = std::vector<Vec1D<T>>;
template <class T>
using Vec3D = std::vector<Vec2D<T>>;

extern Vec3D<float> paf_score_graph(void *paf_data, NvDsInferDims &paf_dims,
                                    Vec2D<int> &topology, Vec1D<int> &counts,
                                    Vec3D<float> &peaks, int num_integral_samples);

static bool all_finite_and_zero(const Vec3D<float> &g)
{
  for (const auto &m : g)
    for (const auto &r : m)
      for (float v : r)
      {
        if (std::isnan(v) || std::isinf(v) || v != 0.0f)
          return false;
      }
  return true;
}

static bool all_finite(const Vec3D<float> &g)
{
  for (const auto &m : g)
    for (const auto &r : m)
      for (float v : r)
      {
        if (std::isnan(v) || std::isinf(v))
          return false;
      }
  return true;
}

int main()
{
  // One topology connecting cmap 0 -> cmap 1, using PAF channels 0 and 1.
  Vec2D<int> topology = {{0, 1, 0, 1}};

  // 2x2 PAF tensor with two vector channels.
  const int H = 2;
  const int W = 2;
  std::vector<float> paf_data(2 * H * W, 0.0f);

  NvDsInferDims paf_dims;
  paf_dims.d[0] = 2;
  paf_dims.d[1] = H;
  paf_dims.d[2] = W;

  Vec1D<int> counts = {1, 1};
  Vec3D<float> peaks(2, Vec2D<float>(1, Vec1D<float>(2, 0.0f)));
  peaks[0][0][0] = 0.0f; peaks[0][0][1] = 0.0f; // top-left
  peaks[1][0][0] = 1.0f; peaks[1][0][1] = 1.0f; // bottom-right (normalized)

  // Zero integral samples must not produce NaN/Inf; scores stay zero.
  auto score_zero = paf_score_graph(paf_data.data(), paf_dims, topology,
                                    counts, peaks, 0);
  assert(all_finite_and_zero(score_zero));

  // Negative integral samples are also degenerate and must not crash.
  auto score_neg = paf_score_graph(paf_data.data(), paf_dims, topology,
                                   counts, peaks, -1);
  assert(all_finite_and_zero(score_neg));

  // Positive integral samples must yield finite scores.
  auto score_pos = paf_score_graph(paf_data.data(), paf_dims, topology,
                                   counts, peaks, 4);
  assert(all_finite(score_pos));

  std::cout << "paf_score_graph edge-case tests passed" << std::endl;
  return 0;
}
