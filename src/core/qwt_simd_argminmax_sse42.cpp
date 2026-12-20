#include "qwt_simd_argminmax.h"

#include "qwt_simd_runtime.h"

#include <cfloat>
#include <cmath>
#include <limits>

#if defined(QWT_SIMD_X86)

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <x86intrin.h>
#endif

#if defined(_MSC_VER)
#define QWT_SIMD_SSE42_NOINLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
#define QWT_SIMD_SSE42_NOINLINE __attribute__((noinline))
#else
#define QWT_SIMD_SSE42_NOINLINE
#endif

namespace
{

inline void qwtSimdSseConsider(int index, double value,
                               int& bestIndex, double& bestValue,
                               bool findMaximum)
{
    if (index < 0 || !std::isfinite(value))
        return;

    const bool better = findMaximum ? (value > bestValue) : (value < bestValue);
    if (bestIndex < 0 || better
        || (value == bestValue && index < bestIndex)) {
        bestIndex = index;
        bestValue = value;
    }
}

}  // namespace

/*
  SSE4.2 argmin/argmax over a possibly unaligned double array.

  The body is compiled as a separate translation unit and called only after
  the runtime checked SSE4.2 support. Invalid lanes are masked out before
  updating values and indices, so NaN and infinity can never desynchronise
  the two tracks.
 */
QWT_SIMD_SSE42_NOINLINE Q_DECL_HIDDEN QwtArgMinMaxResult qwtSimdArgMinMaxSSE42(const double* data, int count)
{
    if (data == nullptr || count <= 0)
        return { -1, -1, DBL_MAX, -DBL_MAX };

    const double positiveInfinity = std::numeric_limits< double >::infinity();
    const double negativeInfinity = -positiveInfinity;

    __m128d minVec    = _mm_set1_pd(positiveInfinity);
    __m128d maxVec    = _mm_set1_pd(negativeInfinity);
    __m128d minIdxVec = _mm_set1_pd(-1.0);
    __m128d maxIdxVec = _mm_set1_pd(-1.0);

    const __m128d dblMax   = _mm_set1_pd(DBL_MAX);
    const __m128d signMask = _mm_set1_pd(-0.0);

    int i = 0;
    for (; count - i >= 2; i += 2) {
        const __m128d values = _mm_loadu_pd(data + i);
        const __m128d absVal = _mm_andnot_pd(signMask, values);
        const __m128d finite = _mm_cmp_pd(absVal, dblMax, _CMP_LE_OQ);
        const __m128d curIdx = _mm_set_pd(static_cast< double >(i + 1),
                                          static_cast< double >(i));

        const __m128d cmpMin = _mm_and_pd(finite, _mm_cmp_pd(values, minVec, _CMP_LT_OQ));
        minIdxVec            = _mm_blendv_pd(minIdxVec, curIdx, cmpMin);
        minVec               = _mm_blendv_pd(minVec, values, cmpMin);

        const __m128d cmpMax = _mm_and_pd(finite, _mm_cmp_pd(values, maxVec, _CMP_GT_OQ));
        maxIdxVec            = _mm_blendv_pd(maxIdxVec, curIdx, cmpMax);
        maxVec               = _mm_blendv_pd(maxVec, values, cmpMax);
    }

    double minArr[ 2 ], maxArr[ 2 ], minIdxArr[ 2 ], maxIdxArr[ 2 ];
    _mm_storeu_pd(minArr, minVec);
    _mm_storeu_pd(maxArr, maxVec);
    _mm_storeu_pd(minIdxArr, minIdxVec);
    _mm_storeu_pd(maxIdxArr, maxIdxVec);

    int bestMinIdx = -1, bestMaxIdx = -1;
    double bestMinVal = DBL_MAX, bestMaxVal = -DBL_MAX;

    for (int lane = 0; lane < 2; lane++) {
        qwtSimdSseConsider(static_cast< int >(minIdxArr[ lane ]), minArr[ lane ],
                           bestMinIdx, bestMinVal, false);
        qwtSimdSseConsider(static_cast< int >(maxIdxArr[ lane ]), maxArr[ lane ],
                           bestMaxIdx, bestMaxVal, true);
    }

    for (; i < count; i++) {
        const double value = data[ i ];
        qwtSimdSseConsider(i, value, bestMinIdx, bestMinVal, false);
        qwtSimdSseConsider(i, value, bestMaxIdx, bestMaxVal, true);
    }

    if (bestMinIdx < 0 || bestMaxIdx < 0)
        return { -1, -1, DBL_MAX, -DBL_MAX };

    return { bestMinIdx, bestMaxIdx, bestMinVal, bestMaxVal };
}

#endif  // QWT_SIMD_X86
