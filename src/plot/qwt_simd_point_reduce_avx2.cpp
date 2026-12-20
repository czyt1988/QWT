#if defined(_MSC_VER)
// MSVC 2019 contracts mul+add intrinsics under /arch:AVX2 even with
// /fp:precise. The mapped coordinates and pass-2 areas must round exactly
// like the scalar expression, so contract formation is disabled explicitly.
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

struct QwtAvx2AosYLoader
{
    explicit QwtAvx2AosYLoader(const QwtRawPointView& v)
        : points(v.points)
    {
    }

    double yAt(int i) const
    {
        return points[ i ].y();
    }

    __m256d load4(int i) const
    {
        const double* p = reinterpret_cast< const double* >(points + i);
        const __m256d a = _mm256_loadu_pd(p);
        const __m256d b = _mm256_loadu_pd(p + 4);
        const __m256d unpackLo = _mm256_unpacklo_pd(a, b);
        const __m256d unpackHi = _mm256_unpackhi_pd(a, b);
        return _mm256_permute4x64_pd(unpackHi, 0xD8);
    }

    const QPointF* points;
};

struct QwtAvx2DoubleYLoader
{
    explicit QwtAvx2DoubleYLoader(const QwtRawPointView& v)
        : y(v.yDouble)
    {
    }

    double yAt(int i) const
    {
        return y[ i ];
    }

    __m256d load4(int i) const
    {
        return _mm256_loadu_pd(y + i);
    }

    const double* y;
};

struct QwtAvx2FloatYLoader
{
    explicit QwtAvx2FloatYLoader(const QwtRawPointView& v)
        : y(v.yFloat)
    {
    }

    double yAt(int i) const
    {
        return static_cast< double >(y[ i ]);
    }

    __m256d load4(int i) const
    {
        return _mm256_cvtps_pd(_mm_loadu_ps(y + i));
    }

    const float* y;
};

template< typename Loader >
void qwtMinMaxBucketsAvx2Typed(const QwtRawPointView& view, const Loader& loader,
                               int visFrom, int visTo,
                               int numBuckets, double bucketSize,
                               double yCnv, double yOff,
                               QwtMappedBucketExtremum* result)
{
    const __m256d dblMax = _mm256_set1_pd(DBL_MAX);
    const __m256d signMask = _mm256_set1_pd(-0.0);
    const __m256d vectorCnv = _mm256_set1_pd(yCnv);
    const __m256d vectorOff = _mm256_set1_pd(yOff);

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
            result[ b ] = QwtMappedBucketExtremum();
            continue;
        }

        QwtMappedBucketExtremum reduction;
        reduction.minIndex = reduction.maxIndex = first;
        reduction.minY = reduction.maxY = firstPy;

        __m256d minVec = _mm256_set1_pd(firstPy);
        __m256d maxVec = _mm256_set1_pd(firstPy);
        __m256d minIdxVec = _mm256_set1_pd(static_cast< double >(first));
        __m256d maxIdxVec = _mm256_set1_pd(static_cast< double >(first));

        int i = first + 1;
        for (; end - i >= 3; i += 4) {
            const __m256d values = loader.load4(i);
            const __m256d finite = _mm256_cmp_pd(
                _mm256_andnot_pd(signMask, values), dblMax, _CMP_LE_OQ);
            const __m256d mapped = _mm256_add_pd(_mm256_mul_pd(values, vectorCnv), vectorOff);
            const __m256d curIdx = _mm256_set_pd(static_cast< double >(i + 3),
                                                 static_cast< double >(i + 2),
                                                 static_cast< double >(i + 1),
                                                 static_cast< double >(i));

            const __m256d cmpMin = _mm256_and_pd(finite, _mm256_cmp_pd(mapped, minVec, _CMP_LT_OQ));
            minIdxVec            = _mm256_blendv_pd(minIdxVec, curIdx, cmpMin);
            minVec               = _mm256_blendv_pd(minVec, mapped, cmpMin);

            const __m256d cmpMax = _mm256_and_pd(finite, _mm256_cmp_pd(mapped, maxVec, _CMP_GT_OQ));
            maxIdxVec            = _mm256_blendv_pd(maxIdxVec, curIdx, cmpMax);
            maxVec               = _mm256_blendv_pd(maxVec, mapped, cmpMax);
        }

        double minArr[ 4 ], maxArr[ 4 ], minIdxArr[ 4 ], maxIdxArr[ 4 ];
        _mm256_storeu_pd(minArr, minVec);
        _mm256_storeu_pd(maxArr, maxVec);
        _mm256_storeu_pd(minIdxArr, minIdxVec);
        _mm256_storeu_pd(maxIdxArr, maxIdxVec);

        for (int lane = 0; lane < 4; lane++) {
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

Q_DECL_HIDDEN void qwtMinMaxBucketExtremaAVX2(const QwtRawPointView& view,
                                int visFrom, int visTo,
                                int numBuckets, double bucketSize,
                                double yCnv, double yOff,
                                QwtMappedBucketExtremum* result)
{
    switch (view.format) {
    case QwtRawPointView::Aos: {
        const QwtAvx2AosYLoader loader(view);
        qwtMinMaxBucketsAvx2Typed(view, loader, visFrom, visTo, numBuckets,
                                  bucketSize, yCnv, yOff, result);
        break;
    }
    case QwtRawPointView::SoaDouble:
    case QwtRawPointView::YOnlyDouble: {
        const QwtAvx2DoubleYLoader loader(view);
        qwtMinMaxBucketsAvx2Typed(view, loader, visFrom, visTo, numBuckets,
                                  bucketSize, yCnv, yOff, result);
        break;
    }
    case QwtRawPointView::SoaFloat:
    case QwtRawPointView::YOnlyFloat: {
        const QwtAvx2FloatYLoader loader(view);
        qwtMinMaxBucketsAvx2Typed(view, loader, visFrom, visTo, numBuckets,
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

struct QwtAvx2AosXyAccessor
{
    explicit QwtAvx2AosXyAccessor(const QwtRawPointView& v)
        : points(v.points)
    {
    }

    double xAt(int i) const { return points[ i ].x(); }
    double yAt(int i) const { return points[ i ].y(); }

    void load4(int i, __m256d& x, __m256d& y) const
    {
        const double* p = reinterpret_cast< const double* >(points + i);
        const __m256d a = _mm256_loadu_pd(p);
        const __m256d b = _mm256_loadu_pd(p + 4);
        const __m256d unpackLo = _mm256_unpacklo_pd(a, b);
        const __m256d unpackHi = _mm256_unpackhi_pd(a, b);
        x = _mm256_permute4x64_pd(unpackLo, 0xD8);
        y = _mm256_permute4x64_pd(unpackHi, 0xD8);
    }

    const QPointF* points;
};

struct QwtAvx2SoaDoubleXyAccessor
{
    explicit QwtAvx2SoaDoubleXyAccessor(const QwtRawPointView& v)
        : x(v.xDouble)
        , y(v.yDouble)
    {
    }

    double xAt(int i) const { return x[ i ]; }
    double yAt(int i) const { return y[ i ]; }

    void load4(int i, __m256d& xOut, __m256d& yOut) const
    {
        xOut = _mm256_loadu_pd(x + i);
        yOut = _mm256_loadu_pd(y + i);
    }

    const double* x;
    const double* y;
};

struct QwtAvx2SoaFloatXyAccessor
{
    explicit QwtAvx2SoaFloatXyAccessor(const QwtRawPointView& v)
        : x(v.xFloat)
        , y(v.yFloat)
    {
    }

    double xAt(int i) const { return static_cast< double >(x[ i ]); }
    double yAt(int i) const { return static_cast< double >(y[ i ]); }

    void load4(int i, __m256d& xOut, __m256d& yOut) const
    {
        xOut = _mm256_cvtps_pd(_mm_loadu_ps(x + i));
        yOut = _mm256_cvtps_pd(_mm_loadu_ps(y + i));
    }

    const float* x;
    const float* y;
};

struct QwtAvx2YOnlyDoubleAccessor
{
    explicit QwtAvx2YOnlyDoubleAccessor(const QwtRawPointView& v)
        : y(v.yDouble)
    {
    }

    double xAt(int i) const { return static_cast< double >(i); }
    double yAt(int i) const { return y[ i ]; }

    void load4(int i, __m256d& xOut, __m256d& yOut) const
    {
        xOut = _mm256_set_pd(static_cast< double >(i + 3),
                             static_cast< double >(i + 2),
                             static_cast< double >(i + 1),
                             static_cast< double >(i));
        yOut = _mm256_loadu_pd(y + i);
    }

    const double* y;
};

struct QwtAvx2YOnlyFloatAccessor
{
    explicit QwtAvx2YOnlyFloatAccessor(const QwtRawPointView& v)
        : y(v.yFloat)
    {
    }

    double xAt(int i) const { return static_cast< double >(i); }
    double yAt(int i) const { return static_cast< double >(y[ i ]); }

    void load4(int i, __m256d& xOut, __m256d& yOut) const
    {
        xOut = _mm256_set_pd(static_cast< double >(i + 3),
                             static_cast< double >(i + 2),
                             static_cast< double >(i + 1),
                             static_cast< double >(i));
        yOut = _mm256_cvtps_pd(_mm_loadu_ps(y + i));
    }

    const float* y;
};

inline QwtLttbAreaResult qwtLttbAreaFallback()
{
    return QwtLttbAreaResult();
}

template< typename Accessor >
QwtLttbAreaResult qwtLttbAreaBestAvx2Typed(const QwtRawPointView& view,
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

    const __m256d dblMax = _mm256_set1_pd(DBL_MAX);
    const __m256d signMask = _mm256_set1_pd(-0.0);
    const __m256d vCnvX = _mm256_set1_pd(xCnv);
    const __m256d vOffX = _mm256_set1_pd(xOff);
    const __m256d vCnvY = _mm256_set1_pd(yCnv);
    const __m256d vOffY = _mm256_set1_pd(yOff);
    const __m256d vPrevX = _mm256_set1_pd(prevX);
    const __m256d vPrevY = _mm256_set1_pd(prevY);
    const __m256d vA = _mm256_set1_pd(nextAvgY - prevY);
    const __m256d vB = _mm256_set1_pd(nextAvgX - prevX);

    __m256d bestArea = _mm256_set1_pd(-1.0);
    __m256d bestIdx = _mm256_set1_pd(-1.0);

    int i = start;
    for (; i + 4 <= end + 1; i += 4) {
        __m256d x, y;
        accessor.load4(i, x, y);

        const __m256d rawValid = _mm256_and_pd(
            _mm256_cmp_pd(_mm256_andnot_pd(signMask, x), dblMax, _CMP_LE_OQ),
            _mm256_cmp_pd(_mm256_andnot_pd(signMask, y), dblMax, _CMP_LE_OQ));
        if (_mm256_movemask_pd(rawValid) != 0xF)
            return qwtLttbAreaFallback();

        const __m256d px = _mm256_add_pd(_mm256_mul_pd(x, vCnvX), vOffX);
        const __m256d py = _mm256_add_pd(_mm256_mul_pd(y, vCnvY), vOffY);
        const __m256d mappedValid = _mm256_and_pd(
            _mm256_cmp_pd(_mm256_andnot_pd(signMask, px), dblMax, _CMP_LE_OQ),
            _mm256_cmp_pd(_mm256_andnot_pd(signMask, py), dblMax, _CMP_LE_OQ));
        if (_mm256_movemask_pd(mappedValid) != 0xF)
            return qwtLttbAreaFallback();

        const __m256d dx = _mm256_sub_pd(px, vPrevX);
        const __m256d dy = _mm256_sub_pd(py, vPrevY);
        const __m256d term1 = _mm256_mul_pd(dx, vA);
        const __m256d term2 = _mm256_mul_pd(dy, vB);
        const __m256d area = _mm256_andnot_pd(signMask, _mm256_sub_pd(term1, term2));

        const __m256d curIdx = _mm256_set_pd(static_cast< double >(i + 3),
                                             static_cast< double >(i + 2),
                                             static_cast< double >(i + 1),
                                             static_cast< double >(i));
        const __m256d better = _mm256_cmp_pd(area, bestArea, _CMP_GT_OQ);
        bestArea = _mm256_blendv_pd(bestArea, area, better);
        bestIdx  = _mm256_blendv_pd(bestIdx, curIdx, better);
    }

    double areaArr[ 4 ], idxArr[ 4 ];
    _mm256_storeu_pd(areaArr, bestArea);
    _mm256_storeu_pd(idxArr, bestIdx);

    QwtLttbAreaResult result;
    result.ok = true;
    for (int lane = 0; lane < 4; lane++) {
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

Q_DECL_HIDDEN QwtLttbAreaResult qwtLttbAreaBestAVX2(const QwtRawPointView& view,
                                      int start, int end,
                                      double xCnv, double xOff,
                                      double yCnv, double yOff,
                                      double prevX, double prevY,
                                      double nextAvgX, double nextAvgY)
{
    switch (view.format) {
    case QwtRawPointView::Aos: {
        const QwtAvx2AosXyAccessor accessor(view);
        return qwtLttbAreaBestAvx2Typed(view, accessor, start, end,
                                        xCnv, xOff, yCnv, yOff,
                                        prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::SoaDouble: {
        const QwtAvx2SoaDoubleXyAccessor accessor(view);
        return qwtLttbAreaBestAvx2Typed(view, accessor, start, end,
                                        xCnv, xOff, yCnv, yOff,
                                        prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::SoaFloat: {
        const QwtAvx2SoaFloatXyAccessor accessor(view);
        return qwtLttbAreaBestAvx2Typed(view, accessor, start, end,
                                        xCnv, xOff, yCnv, yOff,
                                        prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::YOnlyDouble: {
        const QwtAvx2YOnlyDoubleAccessor accessor(view);
        return qwtLttbAreaBestAvx2Typed(view, accessor, start, end,
                                        xCnv, xOff, yCnv, yOff,
                                        prevX, prevY, nextAvgX, nextAvgY);
    }
    case QwtRawPointView::YOnlyFloat: {
        const QwtAvx2YOnlyFloatAccessor accessor(view);
        return qwtLttbAreaBestAvx2Typed(view, accessor, start, end,
                                        xCnv, xOff, yCnv, yOff,
                                        prevX, prevY, nextAvgX, nextAvgY);
    }
    default:
        return qwtLttbAreaBestScalar(view, start, end, xCnv, xOff, yCnv, yOff,
                                     prevX, prevY, nextAvgX, nextAvgY, true);
    }
}

#endif  // QWT_SIMD_X86
