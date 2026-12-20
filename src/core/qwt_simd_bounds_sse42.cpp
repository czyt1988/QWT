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

struct QwtSseBoundsAccumulator
{
    QwtSseBoundsAccumulator()
        : minX(_mm_set1_pd(std::numeric_limits< double >::infinity()))
        , maxX(_mm_set1_pd(-std::numeric_limits< double >::infinity()))
        , minY(minX)
        , maxY(maxX)
        , anyValid(_mm_setzero_pd())
        , dblMax(_mm_set1_pd(DBL_MAX))
        , signMask(_mm_set1_pd(-0.0))
    {
    }

    inline __m128d finiteMask(__m128d values) const
    {
        return _mm_cmp_pd(_mm_andnot_pd(signMask, values), dblMax, _CMP_LE_OQ);
    }

    inline void update(__m128d x, __m128d y)
    {
        const __m128d valid = _mm_and_pd(finiteMask(x), finiteMask(y));
        anyValid            = _mm_or_pd(anyValid, valid);

        minX = _mm_blendv_pd(minX, x, _mm_and_pd(valid, _mm_cmp_pd(x, minX, _CMP_LT_OQ)));
        maxX = _mm_blendv_pd(maxX, x, _mm_and_pd(valid, _mm_cmp_pd(x, maxX, _CMP_GT_OQ)));
        minY = _mm_blendv_pd(minY, y, _mm_and_pd(valid, _mm_cmp_pd(y, minY, _CMP_LT_OQ)));
        maxY = _mm_blendv_pd(maxY, y, _mm_and_pd(valid, _mm_cmp_pd(y, maxY, _CMP_GT_OQ)));
    }

    inline bool hasAnyValid() const
    {
        return _mm_movemask_pd(anyValid) != 0;
    }

    inline void merge(double& minXOut, double& maxXOut,
                      double& minYOut, double& maxYOut) const
    {
        double minXArr[ 2 ], maxXArr[ 2 ], minYArr[ 2 ], maxYArr[ 2 ];
        _mm_storeu_pd(minXArr, minX);
        _mm_storeu_pd(maxXArr, maxX);
        _mm_storeu_pd(minYArr, minY);
        _mm_storeu_pd(maxYArr, maxY);

        minXOut = minXArr[ 0 ];
        maxXOut = maxXArr[ 0 ];
        minYOut = minYArr[ 0 ];
        maxYOut = maxYArr[ 0 ];
        for (int lane = 1; lane < 2; lane++) {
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

    __m128d minX;
    __m128d maxX;
    __m128d minY;
    __m128d maxY;
    __m128d anyValid;
    const __m128d dblMax;
    const __m128d signMask;
};

inline void qwtSseBoundsFinishTail(const QwtRawPointView& view, int from,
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

inline void qwtSseBoundsFinish(const QwtSseBoundsAccumulator& accumulator, int nextIndex,
                               const QwtRawPointView& view, QwtSimdBounds& result)
{
    bool valid = false;
    double minX = 0.0, maxX = 0.0, minY = 0.0, maxY = 0.0;
    if (accumulator.hasAnyValid()) {
        valid = true;
        accumulator.merge(minX, maxX, minY, maxY);
    }
    qwtSseBoundsFinishTail(view, nextIndex, valid, minX, maxX, minY, maxY);

    if (valid) {
        result.valid = true;
        result.minX  = minX;
        result.maxX  = maxX;
        result.minY  = minY;
        result.maxY  = maxY;
    }
}

QwtSimdBounds qwtSimdBoundsSseAos(const QwtRawPointView& view)
{
    QwtSseBoundsAccumulator accumulator;
    int i = 0;
    for (; view.size - i >= 2; i += 2) {
        const double* p = reinterpret_cast< const double* >(view.points + i);
        const __m128d a = _mm_loadu_pd(p);
        const __m128d b = _mm_loadu_pd(p + 2);
        const __m128d x = _mm_unpacklo_pd(a, b);
        const __m128d y = _mm_unpackhi_pd(a, b);
        accumulator.update(x, y);
    }

    QwtSimdBounds result;
    qwtSseBoundsFinish(accumulator, i, view, result);
    return result;
}

QwtSimdBounds qwtSimdBoundsSseSoaDouble(const QwtRawPointView& view)
{
    QwtSseBoundsAccumulator accumulator;
    int i = 0;
    for (; view.size - i >= 2; i += 2) {
        const __m128d x = _mm_loadu_pd(view.xDouble + i);
        const __m128d y = _mm_loadu_pd(view.yDouble + i);
        accumulator.update(x, y);
    }

    QwtSimdBounds result;
    qwtSseBoundsFinish(accumulator, i, view, result);
    return result;
}

QwtSimdBounds qwtSimdBoundsSseSoaFloat(const QwtRawPointView& view)
{
    QwtSseBoundsAccumulator accumulator;
    int i = 0;
    for (; view.size - i >= 2; i += 2) {
        const __m128 fx = _mm_castsi128_ps(
            _mm_loadl_epi64(reinterpret_cast< const __m128i* >(view.xFloat + i)));
        const __m128 fy = _mm_castsi128_ps(
            _mm_loadl_epi64(reinterpret_cast< const __m128i* >(view.yFloat + i)));
        accumulator.update(_mm_cvtps_pd(fx), _mm_cvtps_pd(fy));
    }

    QwtSimdBounds result;
    qwtSseBoundsFinish(accumulator, i, view, result);
    return result;
}

}  // namespace

Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsSSE42(const QwtRawPointView& view)
{
    if (!view.isValid() || view.size <= 0)
        return QwtSimdBounds();

    switch (view.format) {
    case QwtRawPointView::Aos:
        return qwtSimdBoundsSseAos(view);
    case QwtRawPointView::SoaDouble:
        return qwtSimdBoundsSseSoaDouble(view);
    case QwtRawPointView::SoaFloat:
        return qwtSimdBoundsSseSoaFloat(view);
    default:
        return qwtSimdPointBoundsScalar(view);
    }
}

#endif  // QWT_SIMD_X86
