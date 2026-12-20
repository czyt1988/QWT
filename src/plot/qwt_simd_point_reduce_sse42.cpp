#if defined(_MSC_VER)
#pragma fp_contract(off)
#endif

#include "qwt_simd_point_reduce.h"

#include "qwt_simd_runtime.h"

#include <cfloat>
#include <cmath>

#if defined(QWT_SIMD_X86)

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <x86intrin.h>
#endif

namespace
{

struct QwtSseAosYLoader
{
    explicit QwtSseAosYLoader(const QwtRawPointView& v)
        : points(v.points)
    {
    }

    double yAt(int i) const
    {
        return points[ i ].y();
    }

    __m128d load2(int i) const
    {
        const double* p = reinterpret_cast< const double* >(points + i);
        const __m128d a = _mm_loadu_pd(p);
        const __m128d b = _mm_loadu_pd(p + 2);
        return _mm_unpackhi_pd(a, b);
    }

    const QPointF* points;
};

struct QwtSseDoubleYLoader
{
    explicit QwtSseDoubleYLoader(const QwtRawPointView& v)
        : y(v.yDouble)
    {
    }

    double yAt(int i) const
    {
        return y[ i ];
    }

    __m128d load2(int i) const
    {
        return _mm_loadu_pd(y + i);
    }

    const double* y;
};

struct QwtSseFloatYLoader
{
    explicit QwtSseFloatYLoader(const QwtRawPointView& v)
        : y(v.yFloat)
    {
    }

    double yAt(int i) const
    {
        return static_cast< double >(y[ i ]);
    }

    __m128d load2(int i) const
    {
        const __m128 f = _mm_castsi128_ps(
            _mm_loadl_epi64(reinterpret_cast< const __m128i* >(y + i)));
        return _mm_cvtps_pd(f);
    }

    const float* y;
};

template< typename Loader >
void qwtMinMaxBucketsSseTyped(const QwtRawPointView& view, const Loader& loader,
                              int visFrom, int visTo,
                              int numBuckets, double bucketSize,
                              double yCnv, double yOff,
                              QwtMappedBucketExtremum* result)
{
    const __m128d dblMax = _mm_set1_pd(DBL_MAX);
    const __m128d signMask = _mm_set1_pd(-0.0);
    const __m128d vectorCnv = _mm_set1_pd(yCnv);
    const __m128d vectorOff = _mm_set1_pd(yOff);

    for (int b = 0; b < numBuckets; b++) {
        const int start = visFrom + static_cast< int >(b * bucketSize);
        const int end   = std::min(visFrom + static_cast< int >((b + 1) * bucketSize) - 1, visTo);

        if (start > end) {
            result[ b ] = QwtMappedBucketExtremum();
            continue;
        }

        const int count = end - start + 1;
        if (count < QWT_MINMAX_SIMD_MIN_BUCKET) {
            qwtMinMaxBucketScalar(view, start, end, yCnv, yOff, result[ b ]);
            continue;
        }

        int first = start;
        double firstY = loader.yAt(first);
        while (first <= end && !std::isfinite(firstY)) {
            first++;
            if (first <= end)
                firstY = loader.yAt(first);
        }
        if (first > end) {
            result[ b ] = QwtMappedBucketExtremum();
            continue;
        }

        const double firstPy = firstY * yCnv + yOff;
        if (std::isnan(firstPy)) {
            // The generic scalar path initialises from the first valid sample
            // even when its mapped value is NaN; let the caller's scalar
            // fallback reproduce that exact behaviour.
            result[ b ] = QwtMappedBucketExtremum();
            continue;
        }

        QwtMappedBucketExtremum reduction;
        reduction.minIndex = reduction.maxIndex = first;
        reduction.minY = reduction.maxY = firstPy;

        __m128d minVec = _mm_set1_pd(firstPy);
        __m128d maxVec = _mm_set1_pd(firstPy);
        __m128d minIdxVec = _mm_set1_pd(static_cast< double >(first));
        __m128d maxIdxVec = _mm_set1_pd(static_cast< double >(first));

        int i = first + 1;
        for (; end - i >= 1; i += 2) {
            const __m128d values = loader.load2(i);
            const __m128d finite = _mm_cmp_pd(
                _mm_andnot_pd(signMask, values), dblMax, _CMP_LE_OQ);
            const __m128d mapped = _mm_add_pd(_mm_mul_pd(values, vectorCnv), vectorOff);
            const __m128d curIdx = _mm_set_pd(static_cast< double >(i + 1),
                                              static_cast< double >(i));

            const __m128d cmpMin = _mm_and_pd(finite, _mm_cmp_pd(mapped, minVec, _CMP_LT_OQ));
            minIdxVec            = _mm_blendv_pd(minIdxVec, curIdx, cmpMin);
            minVec               = _mm_blendv_pd(minVec, mapped, cmpMin);

            const __m128d cmpMax = _mm_and_pd(finite, _mm_cmp_pd(mapped, maxVec, _CMP_GT_OQ));
            maxIdxVec            = _mm_blendv_pd(maxIdxVec, curIdx, cmpMax);
            maxVec               = _mm_blendv_pd(maxVec, mapped, cmpMax);
        }

        double minArr[ 2 ], maxArr[ 2 ], minIdxArr[ 2 ], maxIdxArr[ 2 ];
        _mm_storeu_pd(minArr, minVec);
        _mm_storeu_pd(maxArr, maxVec);
        _mm_storeu_pd(minIdxArr, minIdxVec);
        _mm_storeu_pd(maxIdxArr, maxIdxVec);

        for (int lane = 0; lane < 2; lane++) {
            qwtMinMaxConsiderCandidate(static_cast< int >(minIdxArr[ lane ]),
                                       minArr[ lane ], reduction);
            qwtMinMaxConsiderCandidate(static_cast< int >(maxIdxArr[ lane ]),
                                       maxArr[ lane ], reduction);
        }

        for (; i <= end; i++) {
            const double y = loader.yAt(i);
            if (!std::isfinite(y))
                continue;
            const double py = y * yCnv + yOff;
            qwtMinMaxConsiderCandidate(i, py, reduction);
        }

        result[ b ] = reduction;
    }
}

}  // namespace

Q_DECL_HIDDEN void qwtMinMaxBucketExtremaSSE42(const QwtRawPointView& view,
                                  int visFrom, int visTo,
                                  int numBuckets, double bucketSize,
                                  double yCnv, double yOff,
                                  QwtMappedBucketExtremum* result)
{
    switch (view.format) {
    case QwtRawPointView::Aos: {
        const QwtSseAosYLoader loader(view);
        qwtMinMaxBucketsSseTyped(view, loader, visFrom, visTo, numBuckets,
                                 bucketSize, yCnv, yOff, result);
        break;
    }
    case QwtRawPointView::SoaDouble:
    case QwtRawPointView::YOnlyDouble: {
        const QwtSseDoubleYLoader loader(view);
        qwtMinMaxBucketsSseTyped(view, loader, visFrom, visTo, numBuckets,
                                 bucketSize, yCnv, yOff, result);
        break;
    }
    case QwtRawPointView::SoaFloat:
    case QwtRawPointView::YOnlyFloat: {
        const QwtSseFloatYLoader loader(view);
        qwtMinMaxBucketsSseTyped(view, loader, visFrom, visTo, numBuckets,
                                 bucketSize, yCnv, yOff, result);
        break;
    }
    default:
        for (int b = 0; b < numBuckets; b++)
            result[ b ] = QwtMappedBucketExtremum();
        break;
    }
}

namespace
{

struct QwtSseAosXyAccessor
{
    explicit QwtSseAosXyAccessor(const QwtRawPointView& v)
        : points(v.points)
    {
    }

    double xAt(int i) const { return points[ i ].x(); }
    double yAt(int i) const { return points[ i ].y(); }

    void load2(int i, __m128d& x, __m128d& y) const
    {
        const double* p = reinterpret_cast< const double* >(points + i);
        const __m128d a = _mm_loadu_pd(p);
        const __m128d b = _mm_loadu_pd(p + 2);
        x = _mm_unpacklo_pd(a, b);
        y = _mm_unpackhi_pd(a, b);
    }

    const QPointF* points;
};

struct QwtSseSoaDoubleXyAccessor
{
    explicit QwtSseSoaDoubleXyAccessor(const QwtRawPointView& v)
        : x(v.xDouble)
        , y(v.yDouble)
    {
    }

    double xAt(int i) const { return x[ i ]; }
    double yAt(int i) const { return y[ i ]; }

    void load2(int i, __m128d& xOut, __m128d& yOut) const
    {
        xOut = _mm_loadu_pd(x + i);
        yOut = _mm_loadu_pd(y + i);
    }

    const double* x;
    const double* y;
};

struct QwtSseSoaFloatXyAccessor
{
    explicit QwtSseSoaFloatXyAccessor(const QwtRawPointView& v)
        : x(v.xFloat)
        , y(v.yFloat)
    {
    }

    double xAt(int i) const { return static_cast< double >(x[ i ]); }
    double yAt(int i) const { return static_cast< double >(y[ i ]); }

    void load2(int i, __m128d& xOut, __m128d& yOut) const
    {
        const __m128 fx = _mm_castsi128_ps(
            _mm_loadl_epi64(reinterpret_cast< const __m128i* >(x + i)));
        const __m128 fy = _mm_castsi128_ps(
            _mm_loadl_epi64(reinterpret_cast< const __m128i* >(y + i)));
        xOut = _mm_cvtps_pd(fx);
        yOut = _mm_cvtps_pd(fy);
    }

    const float* x;
    const float* y;
};

struct QwtSseYOnlyDoubleAccessor
{
    explicit QwtSseYOnlyDoubleAccessor(const QwtRawPointView& v)
        : y(v.yDouble)
    {
    }

    double xAt(int i) const { return static_cast< double >(i); }
    double yAt(int i) const { return y[ i ]; }

    void load2(int i, __m128d& xOut, __m128d& yOut) const
    {
        xOut = _mm_set_pd(static_cast< double >(i + 1), static_cast< double >(i));
        yOut = _mm_loadu_pd(y + i);
    }

    const double* y;
};

struct QwtSseYOnlyFloatAccessor
{
    explicit QwtSseYOnlyFloatAccessor(const QwtRawPointView& v)
        : y(v.yFloat)
    {
    }

    double xAt(int i) const { return static_cast< double >(i); }
    double yAt(int i) const { return static_cast< double >(y[ i ]); }

    void load2(int i, __m128d& xOut, __m128d& yOut) const
    {
        xOut = _mm_set_pd(static_cast< double >(i + 1), static_cast< double >(i));
        const __m128 fy = _mm_castsi128_ps(
            _mm_loadl_epi64(reinterpret_cast< const __m128i* >(y + i)));
        yOut = _mm_cvtps_pd(fy);
    }

    const float* y;
};

inline QwtLttbAreaResult qwtLttbAreaFallback()
{
    return QwtLttbAreaResult();
}

template< typename Accessor >
QwtLttbAreaResult qwtLttbAreaBestSseTyped(const QwtRawPointView& view,
                                          const Accessor& accessor,
                                          int start, int end,
                                          double xCnv, double xOff,
                                          double yCnv, double yOff,
                                          double prevX, double prevY,
                                          double nextAvgX, double nextAvgY)
{
    const int count = end - start + 1;
    if (count < QWT_LTTB_SIMD_MIN_BUCKET) {
        return qwtLttbAreaBestScalar(view, start, end, xCnv, xOff, yCnv, yOff,
                                     prevX, prevY, nextAvgX, nextAvgY, true);
    }

    const __m128d dblMax = _mm_set1_pd(DBL_MAX);
    const __m128d signMask = _mm_set1_pd(-0.0);
    const __m128d vCnvX = _mm_set1_pd(xCnv);
    const __m128d vOffX = _mm_set1_pd(xOff);
    const __m128d vCnvY = _mm_set1_pd(yCnv);
    const __m128d vOffY = _mm_set1_pd(yOff);
    const __m128d vPrevX = _mm_set1_pd(prevX);
    const __m128d vPrevY = _mm_set1_pd(prevY);
    const __m128d vA = _mm_set1_pd(nextAvgY - prevY);
    const __m128d vB = _mm_set1_pd(nextAvgX - prevX);

    __m128d bestArea = _mm_set1_pd(-1.0);
    __m128d bestIdx = _mm_set1_pd(-1.0);

    int i = start;
    for (; i + 2 <= end + 1; i += 2) {
        __m128d x, y;
        accessor.load2(i, x, y);

        const __m128d rawValid = _mm_and_pd(
            _mm_cmp_pd(_mm_andnot_pd(signMask, x), dblMax, _CMP_LE_OQ),
            _mm_cmp_pd(_mm_andnot_pd(signMask, y), dblMax, _CMP_LE_OQ));
        if (_mm_movemask_pd(rawValid) != 0x3)
            return qwtLttbAreaFallback();

        const __m128d px = _mm_add_pd(_mm_mul_pd(x, vCnvX), vOffX);
        const __m128d py = _mm_add_pd(_mm_mul_pd(y, vCnvY), vOffY);
        const __m128d mappedValid = _mm_and_pd(
            _mm_cmp_pd(_mm_andnot_pd(signMask, px), dblMax, _CMP_LE_OQ),
            _mm_cmp_pd(_mm_andnot_pd(signMask, py), dblMax, _CMP_LE_OQ));
        if (_mm_movemask_pd(mappedValid) != 0x3)
            return qwtLttbAreaFallback();

        const __m128d dx = _mm_sub_pd(px, vPrevX);
        const __m128d dy = _mm_sub_pd(py, vPrevY);
        const __m128d term1 = _mm_mul_pd(dx, vA);
        const __m128d term2 = _mm_mul_pd(dy, vB);
        const __m128d area = _mm_andnot_pd(signMask, _mm_sub_pd(term1, term2));

        const __m128d curIdx = _mm_set_pd(static_cast< double >(i + 1),
                                          static_cast< double >(i));
        const __m128d better = _mm_cmp_pd(area, bestArea, _CMP_GT_OQ);
        bestArea = _mm_blendv_pd(bestArea, area, better);
        bestIdx  = _mm_blendv_pd(bestIdx, curIdx, better);
    }

    double areaArr[ 2 ], idxArr[ 2 ];
    _mm_storeu_pd(areaArr, bestArea);
    _mm_storeu_pd(idxArr, bestIdx);

    QwtLttbAreaResult result;
    result.ok = true;
    for (int lane = 0; lane < 2; lane++) {
        const int index = static_cast< int >(idxArr[ lane ]);
        if (index < 0)
            continue;
        if (areaArr[ lane ] > result.area
            || (areaArr[ lane ] == result.area && index < result.index)) {
            result.area = areaArr[ lane ];
            result.index = index;
        }
    }

    const double a = nextAvgY - prevY;
    const double b = nextAvgX - prevX;

    for (; i <= end; i++) {
        const double x = accessor.xAt(i);
        const double y = accessor.yAt(i);
        if (!std::isfinite(x) || !std::isfinite(y))
            return qwtLttbAreaFallback();

        const double px = x * xCnv + xOff;
        const double py = y * yCnv + yOff;
        if (!std::isfinite(px) || !std::isfinite(py))
            return qwtLttbAreaFallback();

        const double area = std::fabs((px - prevX) * a - (py - prevY) * b);
        if (area > result.area) {
            result.area = area;
            result.index = i;
        }
    }

    if (result.index < 0)
        return qwtLttbAreaFallback();

    return result;
}

}  // namespace

Q_DECL_HIDDEN QwtLttbAreaResult qwtLttbAreaBestSSE42(const QwtRawPointView& view,
                                       int start, int end,
                                       double xCnv, double xOff,
                                       double yCnv, double yOff,
                                       double prevX, double prevY,
                                       double nextAvgX, double nextAvgY)
{
    switch (view.format) {
    case QwtRawPointView::Aos: {
        const QwtSseAosXyAccessor accessor(view);
        return qwtLttbAreaBestSseTyped(view, accessor, start, end,
                                       xCnv, xOff, yCnv, yOff,
                                       prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::SoaDouble: {
        const QwtSseSoaDoubleXyAccessor accessor(view);
        return qwtLttbAreaBestSseTyped(view, accessor, start, end,
                                       xCnv, xOff, yCnv, yOff,
                                       prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::SoaFloat: {
        const QwtSseSoaFloatXyAccessor accessor(view);
        return qwtLttbAreaBestSseTyped(view, accessor, start, end,
                                       xCnv, xOff, yCnv, yOff,
                                       prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::YOnlyDouble: {
        const QwtSseYOnlyDoubleAccessor accessor(view);
        return qwtLttbAreaBestSseTyped(view, accessor, start, end,
                                       xCnv, xOff, yCnv, yOff,
                                       prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::YOnlyFloat: {
        const QwtSseYOnlyFloatAccessor accessor(view);
        return qwtLttbAreaBestSseTyped(view, accessor, start, end,
                                       xCnv, xOff, yCnv, yOff,
                                       prevX, prevY, nextAvgX, nextAvgY);
    }
    default:
        return qwtLttbAreaBestScalar(view, start, end, xCnv, xOff, yCnv, yOff,
                                     prevX, prevY, nextAvgX, nextAvgY, true);
    }
}

#endif  // QWT_SIMD_X86
