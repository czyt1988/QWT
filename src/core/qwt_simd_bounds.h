#ifndef QWT_SIMD_BOUNDS_H
#define QWT_SIMD_BOUNDS_H

#include "qwt_raw_point_data.h"

/*
  Internal scan result for the mathematical extrema of a raw point view.
  This header is not installed and is not part of the public API.
 */
struct QwtSimdBounds
{
    QwtSimdBounds()
        : valid(false)
        , minX(0.0)
        , maxX(0.0)
        , minY(0.0)
        , maxY(0.0)
    {
    }

    bool valid;
    double minX;
    double maxX;
    double minY;
    double maxY;
};

Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsScalar(const QwtRawPointView& view);
Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBounds(const QwtRawPointView& view);

#if defined(QWT_SIMD_X86)
Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsSSE42(const QwtRawPointView& view);
Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsAVX2(const QwtRawPointView& view);
#endif

#endif  // QWT_SIMD_BOUNDS_H
