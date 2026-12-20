/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *
 * Modified by ChenZongYan in 2024 <czy.t@163.com>
 *****************************************************************************/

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
#define QWT_SIMD_AVX2_NOINLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
#define QWT_SIMD_AVX2_NOINLINE __attribute__((noinline))
#else
#define QWT_SIMD_AVX2_NOINLINE
#endif

namespace
{

inline void qwtSimdAvx2Consider(int index, double value,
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
  AVX2 implementation of the argmin/argmax scan.

  This translation unit is compiled with AVX2 code generation. The
  dispatcher calls it only after the runtime checked AVX2 and OS YMM state
  support. noinline keeps the AVX2 instructions out of the baseline
  translation unit with link time code generation.

  Non-finite lanes are masked out before both the value and the index
  vectors are updated. Horizontal and tail reductions compare equal values
  by index, which makes all ISA paths agree with the scalar first-index rule.
 */
QWT_SIMD_AVX2_NOINLINE Q_DECL_HIDDEN QwtArgMinMaxResult qwtSimdArgMinMaxAVX2(const double* data, int count)
{
    if (data == nullptr || count <= 0)
        return { -1, -1, DBL_MAX, -DBL_MAX };

    const double positiveInfinity = std::numeric_limits< double >::infinity();
    const double negativeInfinity = -positiveInfinity;

    __m256d minVec    = _mm256_set1_pd(positiveInfinity);
    __m256d maxVec    = _mm256_set1_pd(negativeInfinity);
    __m256d minIdxVec = _mm256_set1_pd(-1.0);
    __m256d maxIdxVec = _mm256_set1_pd(-1.0);

    const __m256d dblMax   = _mm256_set1_pd(DBL_MAX);
    const __m256d signMask = _mm256_set1_pd(-0.0);

    int i = 0;
    for (; count - i >= 4; i += 4) {
        const __m256d values = _mm256_loadu_pd(data + i);
        const __m256d absVal = _mm256_andnot_pd(signMask, values);
        const __m256d finite = _mm256_cmp_pd(absVal, dblMax, _CMP_LE_OQ);
        const __m256d curIdx = _mm256_set_pd(static_cast< double >(i + 3),
                                             static_cast< double >(i + 2),
                                             static_cast< double >(i + 1),
                                             static_cast< double >(i));

        const __m256d cmpMin = _mm256_and_pd(finite, _mm256_cmp_pd(values, minVec, _CMP_LT_OQ));
        minIdxVec            = _mm256_blendv_pd(minIdxVec, curIdx, cmpMin);
        minVec               = _mm256_blendv_pd(minVec, values, cmpMin);

        const __m256d cmpMax = _mm256_and_pd(finite, _mm256_cmp_pd(values, maxVec, _CMP_GT_OQ));
        maxIdxVec            = _mm256_blendv_pd(maxIdxVec, curIdx, cmpMax);
        maxVec               = _mm256_blendv_pd(maxVec, values, cmpMax);
    }

    double minArr[ 4 ], maxArr[ 4 ], minIdxArr[ 4 ], maxIdxArr[ 4 ];
    _mm256_storeu_pd(minArr, minVec);
    _mm256_storeu_pd(maxArr, maxVec);
    _mm256_storeu_pd(minIdxArr, minIdxVec);
    _mm256_storeu_pd(maxIdxArr, maxIdxVec);

    int bestMinIdx = -1, bestMaxIdx = -1;
    double bestMinVal = DBL_MAX, bestMaxVal = -DBL_MAX;

    for (int lane = 0; lane < 4; lane++) {
        qwtSimdAvx2Consider(static_cast< int >(minIdxArr[ lane ]), minArr[ lane ],
                            bestMinIdx, bestMinVal, false);
        qwtSimdAvx2Consider(static_cast< int >(maxIdxArr[ lane ]), maxArr[ lane ],
                            bestMaxIdx, bestMaxVal, true);
    }

    for (; i < count; i++) {
        const double value = data[ i ];
        qwtSimdAvx2Consider(i, value, bestMinIdx, bestMinVal, false);
        qwtSimdAvx2Consider(i, value, bestMaxIdx, bestMaxVal, true);
    }

    if (bestMinIdx < 0 || bestMaxIdx < 0)
        return { -1, -1, DBL_MAX, -DBL_MAX };

    return { bestMinIdx, bestMaxIdx, bestMinVal, bestMaxVal };
}

#endif  // QWT_SIMD_X86
