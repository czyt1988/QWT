#include "qwt_simd_bounds.h"

#include "qwt_simd_runtime.h"

#include <cmath>
#include <limits>

#if defined(QWT_SIMD_X86)
QwtSimdBounds qwtSimdPointBoundsSSE42(const QwtRawPointView& view);
QwtSimdBounds qwtSimdPointBoundsAVX2(const QwtRawPointView& view);
#endif

namespace
{

inline void qwtSimdBoundsUpdate(double x, double y,
                                bool& valid, double& minX, double& maxX,
                                double& minY, double& maxY)
{
    if (!std::isfinite(x) || !std::isfinite(y))
        return;

    if (!valid) {
        valid = true;
        minX = maxX = x;
        minY = maxY = y;
        return;
    }

    if (x < minX)
        minX = x;
    if (x > maxX)
        maxX = x;
    if (y < minY)
        minY = y;
    if (y > maxY)
        maxY = y;
}

}  // namespace

QwtSimdBounds qwtSimdPointBoundsScalar(const QwtRawPointView& view)
{
    QwtSimdBounds bounds;
    if (!view.isValid() || view.size <= 0)
        return bounds;

    bool valid = false;
    double minX = std::numeric_limits< double >::infinity();
    double maxX = -minX;
    double minY = minX;
    double maxY = -minX;

    const int count = view.size;

    switch (view.format) {
    case QwtRawPointView::Aos:
        for (int i = 0; i < count; i++) {
            const QPointF& p = view.points[ i ];
            qwtSimdBoundsUpdate(p.x(), p.y(), valid, minX, maxX, minY, maxY);
        }
        break;
    case QwtRawPointView::SoaDouble:
        for (int i = 0; i < count; i++) {
            qwtSimdBoundsUpdate(view.xDouble[ i ], view.yDouble[ i ],
                                valid, minX, maxX, minY, maxY);
        }
        break;
    case QwtRawPointView::SoaFloat:
        for (int i = 0; i < count; i++) {
            qwtSimdBoundsUpdate(static_cast< double >(view.xFloat[ i ]),
                                static_cast< double >(view.yFloat[ i ]),
                                valid, minX, maxX, minY, maxY);
        }
        break;
    case QwtRawPointView::YOnlyDouble:
        for (int i = 0; i < count; i++) {
            qwtSimdBoundsUpdate(static_cast< double >(i), view.yDouble[ i ],
                                valid, minX, maxX, minY, maxY);
        }
        break;
    case QwtRawPointView::YOnlyFloat:
        for (int i = 0; i < count; i++) {
            qwtSimdBoundsUpdate(static_cast< double >(i),
                                static_cast< double >(view.yFloat[ i ]),
                                valid, minX, maxX, minY, maxY);
        }
        break;
    default:
        break;
    }

    if (valid) {
        bounds.valid = true;
        bounds.minX = minX;
        bounds.maxX = maxX;
        bounds.minY = minY;
        bounds.maxY = maxY;
    }

    return bounds;
}

QwtSimdBounds qwtSimdPointBounds(const QwtRawPointView& view)
{
#if defined(QWT_SIMD_X86)
    switch (QwtSimd::activeLevel()) {
    case QwtSimd::Avx2:
        return qwtSimdPointBoundsAVX2(view);
    case QwtSimd::Sse42:
        return qwtSimdPointBoundsSSE42(view);
    default:
        break;
    }
#endif

    return qwtSimdPointBoundsScalar(view);
}
