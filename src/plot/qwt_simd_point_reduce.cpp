#include "qwt_simd_point_reduce.h"

#include "qwt_simd_runtime.h"

#include <algorithm>

#if defined(QWT_SIMD_X86)
void qwtMinMaxBucketExtremaSSE42(const QwtRawPointView& view,
                                  int visFrom, int visTo,
                                  int numBuckets, double bucketSize,
                                  double yCnv, double yOff,
                                  QwtMappedBucketExtremum* result);

void qwtMinMaxBucketExtremaAVX2(const QwtRawPointView& view,
                                int visFrom, int visTo,
                                int numBuckets, double bucketSize,
                                double yCnv, double yOff,
                                QwtMappedBucketExtremum* result);

QwtLttbAreaResult qwtLttbAreaBestSSE42(const QwtRawPointView& view,
                                       int start, int end,
                                       double xCnv, double xOff,
                                       double yCnv, double yOff,
                                       double prevX, double prevY,
                                       double nextAvgX, double nextAvgY);

QwtLttbAreaResult qwtLttbAreaBestAVX2(const QwtRawPointView& view,
                                      int start, int end,
                                      double xCnv, double xOff,
                                      double yCnv, double yOff,
                                      double prevX, double prevY,
                                      double nextAvgX, double nextAvgY);
#endif

namespace
{

template< typename XAccessor, typename YAccessor >
QwtLttbAreaResult qwtLttbAreaBestScalarTyped(int start, int end,
                                             XAccessor xAt, YAccessor yAt,
                                             double xCnv, double xOff,
                                             double yCnv, double yOff,
                                             double prevX, double prevY,
                                             double nextAvgX, double nextAvgY,
                                             bool hasNext)
{
    QwtLttbAreaResult result;
    result.ok = true;

    const double a = hasNext ? nextAvgY - prevY : 0.0;
    const double b = hasNext ? nextAvgX - prevX : 0.0;

    for (int i = start; i <= end; i++) {
        const double x = xAt(i);
        const double y = yAt(i);
        if (!std::isfinite(x) || !std::isfinite(y))
            continue;

        const double px = x * xCnv + xOff;
        const double py = y * yCnv + yOff;
        const double area = hasNext
            ? std::fabs((px - prevX) * a - (py - prevY) * b)
            : 0.0;

        if (area > result.area) {
            result.area = area;
            result.index = i;
        }
    }

    return result;
}

void qwtMinMaxBucketExtremaScalar(const QwtRawPointView& view,
                                  int visFrom, int visTo,
                                  int numBuckets, double bucketSize,
                                  double yCnv, double yOff,
                                  QwtMappedBucketExtremum* result)
{
    for (int b = 0; b < numBuckets; b++) {
        const int start = visFrom + static_cast< int >(b * bucketSize);
        const int end   = std::min(visFrom + static_cast< int >((b + 1) * bucketSize) - 1, visTo);

        if (start > end) {
            result[ b ] = QwtMappedBucketExtremum();
            continue;
        }
        qwtMinMaxBucketScalar(view, start, end, yCnv, yOff, result[ b ]);
    }
}

}  // namespace

QwtLttbAreaResult qwtLttbAreaBestScalar(const QwtRawPointView& view,
                                        int start, int end,
                                        double xCnv, double xOff,
                                        double yCnv, double yOff,
                                        double prevX, double prevY,
                                        double nextAvgX, double nextAvgY,
                                        bool hasNext)
{
    switch (view.format) {
    case QwtRawPointView::Aos: {
        auto xAt = [ &view ](int i) { return view.points[ i ].x(); };
        auto yAt = [ &view ](int i) { return view.points[ i ].y(); };
        return qwtLttbAreaBestScalarTyped(start, end, xAt, yAt,
                                          xCnv, xOff, yCnv, yOff,
                                          prevX, prevY, nextAvgX, nextAvgY, hasNext);
    }
    case QwtRawPointView::SoaDouble: {
        auto xAt = [ &view ](int i) { return view.xDouble[ i ]; };
        auto yAt = [ &view ](int i) { return view.yDouble[ i ]; };
        return qwtLttbAreaBestScalarTyped(start, end, xAt, yAt,
                                          xCnv, xOff, yCnv, yOff,
                                          prevX, prevY, nextAvgX, nextAvgY, hasNext);
    }
    case QwtRawPointView::SoaFloat: {
        auto xAt = [ &view ](int i) { return static_cast< double >(view.xFloat[ i ]); };
        auto yAt = [ &view ](int i) { return static_cast< double >(view.yFloat[ i ]); };
        return qwtLttbAreaBestScalarTyped(start, end, xAt, yAt,
                                          xCnv, xOff, yCnv, yOff,
                                          prevX, prevY, nextAvgX, nextAvgY, hasNext);
    }
    case QwtRawPointView::YOnlyDouble: {
        auto xAt = [](int i) { return static_cast< double >(i); };
        auto yAt = [ &view ](int i) { return view.yDouble[ i ]; };
        return qwtLttbAreaBestScalarTyped(start, end, xAt, yAt,
                                          xCnv, xOff, yCnv, yOff,
                                          prevX, prevY, nextAvgX, nextAvgY, hasNext);
    }
    case QwtRawPointView::YOnlyFloat: {
        auto xAt = [](int i) { return static_cast< double >(i); };
        auto yAt = [ &view ](int i) { return static_cast< double >(view.yFloat[ i ]); };
        return qwtLttbAreaBestScalarTyped(start, end, xAt, yAt,
                                          xCnv, xOff, yCnv, yOff,
                                          prevX, prevY, nextAvgX, nextAvgY, hasNext);
    }
    default: {
        QwtLttbAreaResult result;
        result.ok = true;
        return result;
    }
    }
}

void qwtMinMaxBucketExtrema(const QwtRawPointView& view,
                            int visFrom, int visTo,
                            int numBuckets, double bucketSize,
                            double yCnv, double yOff,
                            QwtMappedBucketExtremum* result)
{
#if defined(QWT_SIMD_X86)
    switch (QwtSimd::activeLevel()) {
    case QwtSimd::Avx2:
        qwtMinMaxBucketExtremaAVX2(view, visFrom, visTo, numBuckets, bucketSize,
                                   yCnv, yOff, result);
        return;
    case QwtSimd::Sse42:
        qwtMinMaxBucketExtremaSSE42(view, visFrom, visTo, numBuckets, bucketSize,
                                    yCnv, yOff, result);
        return;
    default:
        break;
    }
#endif

    qwtMinMaxBucketExtremaScalar(view, visFrom, visTo, numBuckets, bucketSize,
                                 yCnv, yOff, result);
}

QwtLttbAreaResult qwtLttbAreaBest(const QwtRawPointView& view,
                                  int start, int end,
                                  double xCnv, double xOff,
                                  double yCnv, double yOff,
                                  double prevX, double prevY,
                                  double nextAvgX, double nextAvgY,
                                  bool hasNext)
{
    if (!view.isValid() || start > end || !hasNext)
        return qwtLttbAreaBestScalar(view, start, end, xCnv, xOff, yCnv, yOff,
                                     prevX, prevY, nextAvgX, nextAvgY, hasNext);

#if defined(QWT_SIMD_X86)
    switch (QwtSimd::activeLevel()) {
    case QwtSimd::Avx2:
        return qwtLttbAreaBestAVX2(view, start, end, xCnv, xOff, yCnv, yOff,
                                   prevX, prevY, nextAvgX, nextAvgY);
    case QwtSimd::Sse42:
        return qwtLttbAreaBestSSE42(view, start, end, xCnv, xOff, yCnv, yOff,
                                    prevX, prevY, nextAvgX, nextAvgY);
    default:
        break;
    }
#endif

    return qwtLttbAreaBestScalar(view, start, end, xCnv, xOff, yCnv, yOff,
                                 prevX, prevY, nextAvgX, nextAvgY, hasNext);
}
