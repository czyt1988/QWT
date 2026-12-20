#ifndef QWT_SIMD_ARGMINMAX_H
#define QWT_SIMD_ARGMINMAX_H

#include "qwtcore_global.h"

#include <cfloat>

/*!
  @brief Result of SIMD-accelerated argmin + argmax search.
  @details Contains local indices (0-based relative to input pointer)
           and values of the minimum and maximum elements found.
           minIdx/maxIdx are -1 when no finite element exists, while
           minVal/maxVal are DBL_MAX/-DBL_MAX as placeholders.
 */
struct QwtArgMinMaxResult
{
    int minIdx;
    int maxIdx;
    double minVal;
    double maxVal;
};

/*!
  @brief Find argmin and argmax in a double array using SIMD acceleration.
  @details Uses runtime CPU feature detection to select the optimal
           implementation: AVX2 -> SSE4.2 -> Scalar fallback.
           Non-finite samples (NaN and +/-Inf) are ignored by every path.
           Ties are resolved by the smallest index.
  @param data Pointer to double array, or nullptr
  @param count Number of elements; values <= 0 are accepted
  @return QwtArgMinMaxResult with min/max indices and values
  @note If data is nullptr, count <= 0, or no finite element exists, returns
        {-1, -1, DBL_MAX, -DBL_MAX}. Callers must test minIdx < 0 instead of
        comparing values against DBL_MAX.
  @note DBL_MAX and -DBL_MAX are valid finite samples.
 */
QWTCORE_EXPORT QwtArgMinMaxResult qwtSimdArgMinMax(const double* data, int count);

#endif
