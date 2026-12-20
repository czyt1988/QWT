#ifndef QWT_SIMD_POINT_REDUCE_H
#define QWT_SIMD_POINT_REDUCE_H

#include "qwt_raw_point_data.h"

#include <algorithm>
#include <cfloat>
#include <cmath>

/*
  Internal plot-library kernels for the raw point reductions.
  This header is not installed and is not part of the public API.
 */

struct QwtMappedBucketExtremum
{
    QwtMappedBucketExtremum()
        : minIndex(-1)
        , maxIndex(-1)
        , minY(DBL_MAX)
        , maxY(-DBL_MAX)
    {
    }

    int minIndex;
    int maxIndex;
    double minY;  // mapped py of minIndex
    double maxY;  // mapped py of maxIndex
};

// Below this many samples the per-bucket SIMD setup is more expensive than
// the scalar loop (measured with the mapper benchmark; see SIMD-06 report).
const int QWT_MINMAX_SIMD_MIN_BUCKET = 16;

template< typename YAccessor >
inline void qwtMinMaxBucketScalarTyped(int start, int end, YAccessor yAt,
                                       double yCnv, double yOff,
                                       QwtMappedBucketExtremum& result)
{
    result = QwtMappedBucketExtremum();

    for (int i = start; i <= end; i++) {
        const double y = yAt(i);
        if (!std::isfinite(y))
            continue;

        const double py = y * yCnv + yOff;
        if (result.minIndex < 0) {
            result.minIndex = result.maxIndex = i;
            result.minY = result.maxY = py;
        } else {
            if (py < result.minY) {
                result.minY = py;
                result.minIndex = i;
            }
            if (py > result.maxY) {
                result.maxY = py;
                result.maxIndex = i;
            }
        }
    }
}

inline void qwtMinMaxBucketScalar(const QwtRawPointView& view, int start, int end,
                                  double yCnv, double yOff,
                                  QwtMappedBucketExtremum& result)
{
    switch (view.format) {
    case QwtRawPointView::Aos: {
        auto yAt = [ &view ](int i) { return view.points[ i ].y(); };
        qwtMinMaxBucketScalarTyped(start, end, yAt, yCnv, yOff, result);
        break;
    }
    case QwtRawPointView::SoaDouble:
    case QwtRawPointView::YOnlyDouble: {
        auto yAt = [ &view ](int i) { return view.yDouble[ i ]; };
        qwtMinMaxBucketScalarTyped(start, end, yAt, yCnv, yOff, result);
        break;
    }
    case QwtRawPointView::SoaFloat:
    case QwtRawPointView::YOnlyFloat: {
        auto yAt = [ &view ](int i) { return static_cast< double >(view.yFloat[ i ]); };
        qwtMinMaxBucketScalarTyped(start, end, yAt, yCnv, yOff, result);
        break;
    }
    default:
        result = QwtMappedBucketExtremum();
        break;
    }
}

inline void qwtMinMaxConsiderCandidate(int index, double mappedY,
                                       QwtMappedBucketExtremum& result)
{
    if (result.minIndex < 0) {
        result.minIndex = result.maxIndex = index;
        result.minY = result.maxY = mappedY;
        return;
    }

    if (mappedY < result.minY || (mappedY == result.minY && index < result.minIndex)) {
        result.minY = mappedY;
        result.minIndex = index;
    }
    if (mappedY > result.maxY || (mappedY == result.maxY && index < result.maxIndex)) {
        result.maxY = mappedY;
        result.maxIndex = index;
    }
}

Q_DECL_HIDDEN void qwtMinMaxBucketExtrema(const QwtRawPointView& view,
                                          int visFrom, int visTo,
                                          int numBuckets, double bucketSize,
                                          double yCnv, double yOff,
                                          QwtMappedBucketExtremum* result);

struct QwtLttbAreaResult
{
    QwtLttbAreaResult()
        : index(-1)
        , area(-1.0)
        , ok(false)
    {
    }

    int index;
    double area;
    bool ok;  // false: caller must use its scalar loop
};

// Below this many candidates the SIMD setup is not worthwhile.
const int QWT_LTTB_SIMD_MIN_BUCKET = 16;

/*
  Scalar reference for pass 2 of one bucket. Non-finite raw or mapped
  coordinates are skipped. When hasNext is false every candidate gets
  area = 0, which selects the first valid sample, like the original loop.
 */
Q_DECL_HIDDEN QwtLttbAreaResult qwtLttbAreaBestScalar(const QwtRawPointView& view,
                                                      int start, int end,
                                                      double xCnv, double xOff,
                                                      double yCnv, double yOff,
                                                      double prevX, double prevY,
                                                      double nextAvgX, double nextAvgY,
                                                      bool hasNext);

Q_DECL_HIDDEN QwtLttbAreaResult qwtLttbAreaBest(const QwtRawPointView& view,
                                                int start, int end,
                                                double xCnv, double xOff,
                                                double yCnv, double yOff,
                                                double prevX, double prevY,
                                                double nextAvgX, double nextAvgY,
                                                bool hasNext);

#if defined(QWT_SIMD_X86)
Q_DECL_HIDDEN void qwtMinMaxBucketExtremaSSE42(const QwtRawPointView& view,
                                               int visFrom, int visTo,
                                               int numBuckets, double bucketSize,
                                               double yCnv, double yOff,
                                               QwtMappedBucketExtremum* result);
Q_DECL_HIDDEN void qwtMinMaxBucketExtremaAVX2(const QwtRawPointView& view,
                                              int visFrom, int visTo,
                                              int numBuckets, double bucketSize,
                                              double yCnv, double yOff,
                                              QwtMappedBucketExtremum* result);
Q_DECL_HIDDEN QwtLttbAreaResult qwtLttbAreaBestSSE42(const QwtRawPointView& view,
                                                     int start, int end,
                                                     double xCnv, double xOff,
                                                     double yCnv, double yOff,
                                                     double prevX, double prevY,
                                                     double nextAvgX, double nextAvgY);
Q_DECL_HIDDEN QwtLttbAreaResult qwtLttbAreaBestAVX2(const QwtRawPointView& view,
                                                    int start, int end,
                                                    double xCnv, double xOff,
                                                    double yCnv, double yOff,
                                                    double prevX, double prevY,
                                                    double nextAvgX, double nextAvgY);
#endif

#endif  // QWT_SIMD_POINT_REDUCE_H
