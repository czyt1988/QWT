#include "qwt_simd_bounds.h"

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

namespace
{

struct QwtAvx2BoundsAccumulator
{
    QwtAvx2BoundsAccumulator()
        : minX(_mm256_set1_pd(std::numeric_limits< double >::infinity()))
        , maxX(_mm256_set1_pd(-std::numeric_limits< double >::infinity()))
        , minY(minX)
        , maxY(maxX)
        , anyValid(_mm256_setzero_pd())
        , dblMax(_mm256_set1_pd(DBL_MAX))
        , signMask(_mm256_set1_pd(-0.0))
    {
    }

    inline __m256d finiteMask(__m256d values) const
    {
        return _mm256_cmp_pd(_mm256_andnot_pd(signMask, values), dblMax, _CMP_LE_OQ);
    }

    inline void update(__m256d x, __m256d y)
    {
        const __m256d valid = _mm256_and_pd(finiteMask(x), finiteMask(y));
        anyValid            = _mm256_or_pd(anyValid, valid);

        minX = _mm256_blendv_pd(minX, x, _mm256_and_pd(valid, _mm256_cmp_pd(x, minX, _CMP_LT_OQ)));
        maxX = _mm256_blendv_pd(maxX, x, _mm256_and_pd(valid, _mm256_cmp_pd(x, maxX, _CMP_GT_OQ)));
        minY = _mm256_blendv_pd(minY, y, _mm256_and_pd(valid, _mm256_cmp_pd(y, minY, _CMP_LT_OQ)));
        maxY = _mm256_blendv_pd(maxY, y, _mm256_and_pd(valid, _mm256_cmp_pd(y, maxY, _CMP_GT_OQ)));
    }

    inline bool hasAnyValid() const
    {
        return _mm256_movemask_pd(anyValid) != 0;
    }

    inline void merge(double& minXOut, double& maxXOut,
                      double& minYOut, double& maxYOut) const
    {
        double minXArr[ 4 ], maxXArr[ 4 ], minYArr[ 4 ], maxYArr[ 4 ];
        _mm256_storeu_pd(minXArr, minX);
        _mm256_storeu_pd(maxXArr, maxX);
        _mm256_storeu_pd(minYArr, minY);
        _mm256_storeu_pd(maxYArr, maxY);

        minXOut = minXArr[ 0 ];
        maxXOut = maxXArr[ 0 ];
        minYOut = minYArr[ 0 ];
        maxYOut = maxYArr[ 0 ];
        for (int lane = 1; lane < 4; lane++) {
            if (minXArr[ lane ] < minXOut)
                minXOut = minXArr[ lane ];
            if (maxXArr[ lane ] > maxXOut)
                maxXOut = maxXArr[ lane ];
            if (minYArr[ lane ] < minYOut)
                minYOut = minYArr[ lane ];
            if (maxYArr[ lane ] > maxYOut)
                maxYOut = maxYArr[ lane ];
        }
    }

    __m256d minX;
    __m256d maxX;
    __m256d minY;
    __m256d maxY;
    __m256d anyValid;
    const __m256d dblMax;
    const __m256d signMask;
};

inline void qwtAvx2BoundsFinishTail(const QwtRawPointView& view, int from,
                                    bool& valid, double& minX, double& maxX,
                                    double& minY, double& maxY)
{
    for (int i = from; i < view.size; i++) {
        const double x = qwtRawPointXAt(view, i);
        const double y = qwtRawPointYAt(view, i);
        if (!std::isfinite(x) || !std::isfinite(y))
            continue;

        if (!valid) {
            valid = true;
            minX = maxX = x;
            minY = maxY = y;
        } else {
            if (x < minX)
                minX = x;
            if (x > maxX)
                maxX = x;
            if (y < minY)
                minY = y;
            if (y > maxY)
                maxY = y;
        }
    }
}

inline void qwtAvx2BoundsFinish(const QwtAvx2BoundsAccumulator& accumulator, int nextIndex,
                                const QwtRawPointView& view, QwtSimdBounds& result)
{
    bool valid = false;
    double minX = 0.0, maxX = 0.0, minY = 0.0, maxY = 0.0;
    if (accumulator.hasAnyValid()) {
        valid = true;
        accumulator.merge(minX, maxX, minY, maxY);
    }
    qwtAvx2BoundsFinishTail(view, nextIndex, valid, minX, maxX, minY, maxY);

    if (valid) {
        result.valid = true;
        result.minX  = minX;
        result.maxX  = maxX;
        result.minY  = minY;
        result.maxY  = maxY;
    }
}

QwtSimdBounds qwtSimdBoundsAvx2Aos(const QwtRawPointView& view)
{
    QwtAvx2BoundsAccumulator accumulator;
    int i = 0;
    for (; view.size - i >= 4; i += 4) {
        const double* p = reinterpret_cast< const double* >(view.points + i);
        const __m256d a = _mm256_loadu_pd(p);
        const __m256d b = _mm256_loadu_pd(p + 4);

        const __m256d unpackLo = _mm256_unpacklo_pd(a, b);
        const __m256d unpackHi = _mm256_unpackhi_pd(a, b);
        const __m256d x = _mm256_permute4x64_pd(unpackLo, 0xD8);
        const __m256d y = _mm256_permute4x64_pd(unpackHi, 0xD8);
        accumulator.update(x, y);
    }

    QwtSimdBounds result;
    qwtAvx2BoundsFinish(accumulator, i, view, result);
    return result;
}

QwtSimdBounds qwtSimdBoundsAvx2SoaDouble(const QwtRawPointView& view)
{
    QwtAvx2BoundsAccumulator accumulator;
    int i = 0;
    for (; view.size - i >= 4; i += 4) {
        const __m256d x = _mm256_loadu_pd(view.xDouble + i);
        const __m256d y = _mm256_loadu_pd(view.yDouble + i);
        accumulator.update(x, y);
    }

    QwtSimdBounds result;
    qwtAvx2BoundsFinish(accumulator, i, view, result);
    return result;
}

QwtSimdBounds qwtSimdBoundsAvx2SoaFloat(const QwtRawPointView& view)
{
    QwtAvx2BoundsAccumulator accumulator;
    int i = 0;
    for (; view.size - i >= 4; i += 4) {
        const __m128 fx = _mm_loadu_ps(view.xFloat + i);
        const __m128 fy = _mm_loadu_ps(view.yFloat + i);
        accumulator.update(_mm256_cvtps_pd(fx), _mm256_cvtps_pd(fy));
    }

    QwtSimdBounds result;
    qwtAvx2BoundsFinish(accumulator, i, view, result);
    return result;
}

}  // namespace

Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsAVX2(const QwtRawPointView& view)
{
    if (!view.isValid() || view.size <= 0)
        return QwtSimdBounds();

    switch (view.format) {
    case QwtRawPointView::Aos:
        return qwtSimdBoundsAvx2Aos(view);
    case QwtRawPointView::SoaDouble:
        return qwtSimdBoundsAvx2SoaDouble(view);
    case QwtRawPointView::SoaFloat:
        return qwtSimdBoundsAvx2SoaFloat(view);
    default:
        return qwtSimdPointBoundsScalar(view);
    }
}

#endif  // QWT_SIMD_X86
