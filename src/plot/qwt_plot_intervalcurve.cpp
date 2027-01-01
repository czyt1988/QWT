/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *
 * Modified by ChenZongYan in 2024 <czy.t@163.com>
 *   Summary of major modifications (see ChangeLog.md for full history):
 *   1. CMake build system & C++11 throughout.
 *   2. Core panner/ zoomer refactored:
 *        - QwtPanner → QwtCachePanner (pixmap-cache version)
 *        - New real-time QwtPlotPanner derived from QwtPicker.
 *   3. Zoomer supports multi-axis.
 *   4. Parasite-plot framework:
 *        - QwtFigure, QwtPlotParasiteLayout, QwtPlotTransparentCanvas,
 *        - QwtPlotScaleEventDispatcher, built-in pan/zoom on axis.
 *   5. New picker: QwtPlotSeriesDataPicker (works with date axis).
 *   6. Raster & color-map extensions:
 *        - QwtGridRasterData (2-D table + interpolation)
 *        - QwtLinearColorMap::stopColors(), stopPos() API rename.
 *   7. Bar-chart: expose pen/brush control.
 *   8. Amalgamated build: single QwtPlot.h / QwtPlot.cpp pair in src-amalgamate.
 *****************************************************************************/

#include "qwt_plot_intervalcurve.h"

#include <qpainter.h>
#include <qtransform.h>

#include <cmath>
#include <cstring>

#include "qwt_clipper.h"
#include "qwt_graphic.h"
#include "qwt_interval_symbol.h"
#include "qwt_painter.h"
#include "qwt_plot.h"
#include "qwt_scale_map.h"
#include "qwt_text.h"

static inline bool qwtIsHSampleInside(const QwtIntervalSample& sample, double xMin, double xMax, double yMin, double yMax)
{
    const double y  = sample.value;
    const double x1 = sample.interval.minValue();
    const double x2 = sample.interval.maxValue();

    const bool isOffScreen = (y < yMin) || (y > yMax) || (x1 < xMin && x2 < xMin) || (x1 > xMax && x2 > xMax);

    return !isOffScreen;
}

static inline bool qwtIsVSampleInside(const QwtIntervalSample& sample, double xMin, double xMax, double yMin, double yMax)
{
    const double x  = sample.value;
    const double y1 = sample.interval.minValue();
    const double y2 = sample.interval.maxValue();

    const bool isOffScreen = (x < xMin) || (x > xMax) || (y1 < yMin && y2 < yMin) || (y1 > yMax && y2 > yMax);

    return !isOffScreen;
}

namespace
{
/*
    The TubeAsLines renderer works in device pixel coordinates:

    - Sample coordinates are transformed to logical coordinates by the scale
      maps and then to device pixels by painter->deviceTransform().
    - Samples are aggregated into buckets of one device pixel along the value
      axis. The interval axis (and the values inside a bucket) is rounded to
      device pixels as well.
    - Generated device space lines are transformed back to logical coordinates
      and emitted through QwtPainter::drawLine().

    Output bound: with P device pixels along the value axis intersecting the
    canvas, at most P fill lines and 4 * P + 2 border lines are emitted (at most
    5 * P + 2 lines in total, independent of the sample count). See also the
    documentation of QwtPlotIntervalCurve::TubeAsLines.
 */

constexpr double qwtTubeMaxSampleCoordinate = 1.0e12;
constexpr double qwtTubeMaxCanvasCoordinate = 1.0e7;

inline bool qwtIsFiniteTubeCoordinate(double value, double limit)
{
    return std::isfinite(value) && value >= -limit && value <= limit;
}

struct QwtTubeDeviceAxis
{
    const QwtScaleMap* map = nullptr;
    double scale = 1.0;
    double offset = 0.0;

    inline double toDevice(double value) const
    {
        return scale * map->transform(value) + offset;
    }
};

struct QwtTubeBucket
{
    bool used = false;
    int value = 0;
    int lowerFirst = 0;
    int lowerLast = 0;
    int lowerMin = 0;
    int lowerMax = 0;
    int upperFirst = 0;
    int upperLast = 0;
    int upperMin = 0;
    int upperMax = 0;
};

struct QwtTubeAnchor
{
    bool valid = false;
    double value = 0.0;
    double lower = 0.0;
    double upper = 0.0;
};

struct QwtTubeNode
{
    double value = 0.0;
    double lowerFirst = 0.0;
    double upperFirst = 0.0;
    double lowerLast = 0.0;
    double upperLast = 0.0;
    int lowerMin = 0;
    int lowerMax = 0;
    int upperMin = 0;
    int upperMax = 0;
    bool inRange = false;
};

// Liang-Barsky clipping of a line in device coordinates against a device rect
static bool qwtClipTubeLine(const QRectF& rect, double& x1, double& y1, double& x2, double& y2)
{
    if (!std::isfinite(x1) || !std::isfinite(y1) || !std::isfinite(x2) || !std::isfinite(y2))
        return false;

    const double dx = x2 - x1;
    const double dy = y2 - y1;

    double t0 = 0.0;
    double t1 = 1.0;

    const auto clip = [&t0, &t1](double p, double q) {
        if (p == 0.0)
            return q >= 0.0;

        const double t = q / p;
        if (p < 0.0) {
            if (t > t1)
                return false;
            if (t > t0)
                t0 = t;
        } else {
            if (t < t0)
                return false;
            if (t < t1)
                t1 = t;
        }
        return true;
    };

    if (!clip(-dx, x1 - rect.left()) || !clip(dx, rect.right() - x1) || !clip(-dy, y1 - rect.top())
        || !clip(dy, rect.bottom() - y1)) {
        return false;
    }

    if (t0 > t1)
        return false;

    const double nx1 = x1 + t0 * dx;
    const double ny1 = y1 + t0 * dy;
    const double nx2 = x1 + t1 * dx;
    const double ny2 = y1 + t1 * dy;

    x1 = nx1;
    y1 = ny1;
    x2 = nx2;
    y2 = ny2;

    return true;
}

/*
    Draw the tube with pixel aligned lines.

    @return True when the series was handled by the line renderer, false when
            the caller has to fall back to the complete polygon path. No paint
            operation is performed before all preconditions have been verified.
 */
static bool qwtDrawTubeAsLines(const QwtPlotIntervalCurve* curve,
                               QPainter* painter,
                               const QwtScaleMap& xMap,
                               const QwtScaleMap& yMap,
                               const QRectF& canvasRect,
                               int from,
                               int to)
{
    if (!curve || !painter || !painter->isActive())
        return false;

    const QBrush& brush = curve->brush();
    const QPen& pen     = curve->pen();

    const bool hasFill   = brush.style() != Qt::NoBrush;
    const bool hasBorder = pen.style() != Qt::NoPen;

    if (!hasFill && !hasBorder)
        return true;

    if (hasFill && brush.style() != Qt::SolidPattern)
        return false;

    if (!QwtPainter::roundingAlignment(painter))
        return false;

    if (!canvasRect.isValid() || !qwtIsFiniteTubeCoordinate(canvasRect.left(), qwtTubeMaxCanvasCoordinate)
        || !qwtIsFiniteTubeCoordinate(canvasRect.top(), qwtTubeMaxCanvasCoordinate)
        || !qwtIsFiniteTubeCoordinate(canvasRect.right(), qwtTubeMaxCanvasCoordinate)
        || !qwtIsFiniteTubeCoordinate(canvasRect.bottom(), qwtTubeMaxCanvasCoordinate)) {
        return false;
    }

    const QTransform deviceTransform = painter->deviceTransform();

    // Device pixels have to form a uniform positive scale plus translation.
    // Rotation, shear and non-uniform scaling fall back to the polygon path.
    if (deviceTransform.type() > QTransform::TxScale)
        return false;

    const double dprX = deviceTransform.m11();
    const double dprY = deviceTransform.m22();
    if (!std::isfinite(dprX) || !std::isfinite(dprY) || dprX <= 0.0 || dprY <= 0.0 || !qFuzzyCompare(dprX, dprY))
        return false;

    // Only the device pixel ratio may scale the device transform. View or
    // window transforms that scale the output are not pixel aligned devices and
    // fall back to the polygon path.
    const qreal devicePixelRatio = QwtPainter::devicePixelRatio(painter->device());
    if (!std::isfinite(devicePixelRatio) || devicePixelRatio <= 0.0
        || !qFuzzyCompare(dprX, devicePixelRatio) || !qFuzzyCompare(dprY, devicePixelRatio)) {
        return false;
    }

    if (!qwtIsFiniteTubeCoordinate(deviceTransform.dx(), qwtTubeMaxSampleCoordinate)
        || !qwtIsFiniteTubeCoordinate(deviceTransform.dy(), qwtTubeMaxSampleCoordinate)) {
        return false;
    }

    if (deviceTransform.determinant() == 0.0)
        return false;

    if (from < 0 || to < 0 || to < from || static_cast<size_t>(to) >= curve->dataSize())
        return false;

    if (static_cast<size_t>(to) - static_cast<size_t>(from) + 1 < 2)
        return false;

    const bool vertical = curve->orientation() == Qt::Vertical;

    QwtTubeDeviceAxis valueAxis;
    valueAxis.map    = vertical ? &xMap : &yMap;
    valueAxis.scale  = vertical ? dprX : dprY;
    valueAxis.offset = vertical ? deviceTransform.dx() : deviceTransform.dy();

    QwtTubeDeviceAxis intervalAxis;
    intervalAxis.map    = vertical ? &yMap : &xMap;
    intervalAxis.scale  = vertical ? dprY : dprX;
    intervalAxis.offset = vertical ? deviceTransform.dy() : deviceTransform.dx();

    const QRectF deviceCanvas = deviceTransform.mapRect(canvasRect);
    if (!qwtIsFiniteTubeCoordinate(deviceCanvas.left(), qwtTubeMaxCanvasCoordinate)
        || !qwtIsFiniteTubeCoordinate(deviceCanvas.top(), qwtTubeMaxCanvasCoordinate)
        || !qwtIsFiniteTubeCoordinate(deviceCanvas.right(), qwtTubeMaxCanvasCoordinate)
        || !qwtIsFiniteTubeCoordinate(deviceCanvas.bottom(), qwtTubeMaxCanvasCoordinate)) {
        return false;
    }

    const double valueBegin = vertical ? deviceCanvas.left() : deviceCanvas.top();
    const double valueEnd = vertical ? deviceCanvas.right() : deviceCanvas.bottom();
    const double intervalBegin = vertical ? deviceCanvas.top() : deviceCanvas.left();
    const double intervalEnd = vertical ? deviceCanvas.bottom() : deviceCanvas.right();

    const int valueMinPx = static_cast<int>(std::floor(valueBegin));
    const int valueMaxPx = static_cast<int>(std::ceil(valueEnd)) - 1;
    const int intervalMinPx = static_cast<int>(std::floor(intervalBegin));
    const int intervalMaxPx = static_cast<int>(std::ceil(intervalEnd));

    if (valueMaxPx < valueMinPx || intervalMaxPx <= intervalMinPx)
        return false;

    const int pixelCount = valueMaxPx - valueMinPx + 1;
    if (pixelCount > (1 << 22))
        return false;

    // Pass 1: validate the selected samples. Non-finite samples and
    // non-monotonic value coordinates make the caller fall back.
    double previousRawValue = 0.0;
    int rawDirection = 0;

    for (int i = from; i <= to; i++) {
        const QwtIntervalSample sample = curve->sample(static_cast<size_t>(i));
        if (isSampleNanOrInf(sample))
            return false;

        if (i > from) {
            if (sample.value > previousRawValue) {
                if (rawDirection < 0)
                    return false;
                rawDirection = 1;
            } else if (sample.value < previousRawValue) {
                if (rawDirection > 0)
                    return false;
                rawDirection = -1;
            }
        }
        previousRawValue = sample.value;
    }

    const double firstValueDev = valueAxis.toDevice(curve->sample(static_cast<size_t>(from)).value);
    const double lastValueDev  = valueAxis.toDevice(curve->sample(static_cast<size_t>(to)).value);
    if (!qwtIsFiniteTubeCoordinate(firstValueDev, qwtTubeMaxSampleCoordinate)
        || !qwtIsFiniteTubeCoordinate(lastValueDev, qwtTubeMaxSampleCoordinate)) {
        return false;
    }

    int direction = 0;
    if (lastValueDev > firstValueDev)
        direction = 1;
    else if (lastValueDev < firstValueDev)
        direction = -1;

    const bool increasing = direction > 0;
    const bool decreasing = direction < 0;

    // Pass 2: aggregate samples into device pixel buckets. Samples outside the
    // canvas are only kept as one anchor on each side, which is all that the
    // interpolation towards the canvas edge needs.
    QVector< QwtTubeBucket > buckets(pixelCount);
    QwtTubeAnchor startAnchor;
    QwtTubeAnchor endAnchor;

    bool enteredCanvas = false;
    bool passedCanvas  = false;
    int usedBuckets    = 0;
    double previousValueDev = 0.0;

    for (int i = from; i <= to; i++) {
        const QwtIntervalSample sample = curve->sample(static_cast<size_t>(i));

        const double valueDev    = valueAxis.toDevice(sample.value);
        const double interval1Dev = intervalAxis.toDevice(sample.interval.minValue());
        const double interval2Dev = intervalAxis.toDevice(sample.interval.maxValue());

        if (!qwtIsFiniteTubeCoordinate(valueDev, qwtTubeMaxSampleCoordinate)
            || !qwtIsFiniteTubeCoordinate(interval1Dev, qwtTubeMaxSampleCoordinate)
            || !qwtIsFiniteTubeCoordinate(interval2Dev, qwtTubeMaxSampleCoordinate)) {
            return false;
        }

        if (i > from) {
            if (increasing && valueDev < previousValueDev)
                return false;
            if (decreasing && valueDev > previousValueDev)
                return false;
            if (!increasing && !decreasing && valueDev != previousValueDev)
                return false;
        }
        previousValueDev = valueDev;

        const double lowerDev = qMin(interval1Dev, interval2Dev);
        const double upperDev = qMax(interval1Dev, interval2Dev);

        const int valuePx = qwtSafeRound(valueDev);
        const int lowerPx = qwtSafeRound(lowerDev);
        const int upperPx = qwtSafeRound(upperDev);

        if (valuePx >= valueMinPx && valuePx <= valueMaxPx) {
            if (passedCanvas)
                return false;

            QwtTubeBucket& bucket = buckets[ valuePx - valueMinPx ];
            if (!bucket.used) {
                bucket.used       = true;
                bucket.value      = valuePx;
                bucket.lowerFirst = bucket.lowerLast = bucket.lowerMin = bucket.lowerMax = lowerPx;
                bucket.upperFirst = bucket.upperLast = bucket.upperMin = bucket.upperMax = upperPx;
                usedBuckets++;
            } else {
                bucket.lowerLast = lowerPx;
                bucket.upperLast = upperPx;
                bucket.lowerMin  = qMin(bucket.lowerMin, lowerPx);
                bucket.lowerMax  = qMax(bucket.lowerMax, lowerPx);
                bucket.upperMin  = qMin(bucket.upperMin, upperPx);
                bucket.upperMax  = qMax(bucket.upperMax, upperPx);
            }
            enteredCanvas = true;
            continue;
        }

        if (direction == 0)
            continue;

        const int side        = (valuePx < valueMinPx) ? -1 : 1;
        const int enteringSide = increasing ? -1 : 1;

        if (side == enteringSide) {
            if (enteredCanvas || passedCanvas)
                return false;

            startAnchor.valid = true;
            startAnchor.value = valueDev;
            startAnchor.lower = lowerDev;
            startAnchor.upper = upperDev;
        } else if (!passedCanvas) {
            endAnchor.valid = true;
            endAnchor.value = valueDev;
            endAnchor.lower = lowerDev;
            endAnchor.upper = upperDev;
            passedCanvas    = true;
        }
    }

    // All samples are outside the canvas on the same side (or the value map is
    // degenerate): nothing can become visible, so skip emitting any line.
    if (usedBuckets == 0 && !(startAnchor.valid && endAnchor.valid))
        return true;

    qreal borderMargin = 0.0;
    QRectF borderClipDevice;
    if (hasBorder) {
        borderMargin = QwtPainter::effectivePenWidth(pen);
        if (!std::isfinite(borderMargin) || borderMargin <= 0.0 || borderMargin > qwtTubeMaxCanvasCoordinate)
            return false;

        const QRectF borderClipLogical =
            canvasRect.adjusted(-borderMargin, -borderMargin, borderMargin, borderMargin);
        borderClipDevice = deviceTransform.mapRect(borderClipLogical);
        if (!qwtIsFiniteTubeCoordinate(borderClipDevice.left(), qwtTubeMaxCanvasCoordinate)
            || !qwtIsFiniteTubeCoordinate(borderClipDevice.top(), qwtTubeMaxCanvasCoordinate)
            || !qwtIsFiniteTubeCoordinate(borderClipDevice.right(), qwtTubeMaxCanvasCoordinate)
            || !qwtIsFiniteTubeCoordinate(borderClipDevice.bottom(), qwtTubeMaxCanvasCoordinate)) {
            return false;
        }
    }

    // Build the node sequence in traversal order: entering anchor (optional),
    // buckets in value order, leaving anchor (optional).
    QVector< QwtTubeNode > nodes;
    nodes.reserve(usedBuckets + 2);

    const auto appendAnchor = [&nodes](const QwtTubeAnchor& anchor) {
        QwtTubeNode node;
        node.value      = anchor.value;
        node.lowerFirst = node.lowerLast = anchor.lower;
        node.upperFirst = node.upperLast = anchor.upper;
        nodes.append(node);
    };

    const auto appendBucket = [&nodes](const QwtTubeBucket& bucket) {
        QwtTubeNode node;
        node.value      = bucket.value;
        node.lowerFirst = bucket.lowerFirst;
        node.upperFirst = bucket.upperFirst;
        node.lowerLast  = bucket.lowerLast;
        node.upperLast  = bucket.upperLast;
        node.lowerMin   = bucket.lowerMin;
        node.lowerMax   = bucket.lowerMax;
        node.upperMin   = bucket.upperMin;
        node.upperMax   = bucket.upperMax;
        node.inRange    = true;
        nodes.append(node);
    };

    if (startAnchor.valid)
        appendAnchor(startAnchor);

    if (decreasing) {
        for (int i = pixelCount - 1; i >= 0; i--) {
            if (buckets[ i ].used)
                appendBucket(buckets[ i ]);
        }
    } else {
        for (int i = 0; i < pixelCount; i++) {
            if (buckets[ i ].used)
                appendBucket(buckets[ i ]);
        }
    }

    if (endAnchor.valid)
        appendAnchor(endAnchor);

    const int nodeCount = static_cast<int>(nodes.size());

    const auto toDevicePoint = [vertical](double valueDev, double intervalDev) {
        return vertical ? QPointF(valueDev, intervalDev) : QPointF(intervalDev, valueDev);
    };

    // Convert device coordinates directly back to logical coordinates by
    // dividing by the device scale. Multiplying with the inverted matrix
    // instead can introduce a sub-ulp error at fractional device pixel ratios,
    // which is enough to shift a 1-device-pixel wide line into the neighbouring
    // pixel column.
    const double deviceOffsetX = deviceTransform.dx();
    const double deviceOffsetY = deviceTransform.dy();
    const auto deviceToLogical = [&deviceOffsetX, &deviceOffsetY, dprX, dprY](const QPointF& p) {
        return QPointF((p.x() - deviceOffsetX) / dprX, (p.y() - deviceOffsetY) / dprY);
    };

    if (hasFill) {
        painter->save();
        painter->setRenderHint(QPainter::Antialiasing, false);
        painter->setPen(QPen(brush.color(), 1.0 / dprX, Qt::SolidLine, Qt::FlatCap));
        painter->setBrush(Qt::NoBrush);

        const auto emitFillLine = [&](int valuePx, int lowerPx, int upperPx) {
            const int lower = qMax(lowerPx, intervalMinPx);
            const int upper = qMin(upperPx, intervalMaxPx);
            if (lower >= upper)
                return;

            const QPointF p1 = deviceToLogical(toDevicePoint(valuePx, lower));
            const QPointF p2 = deviceToLogical(toDevicePoint(valuePx, upper));
            QwtPainter::drawLine(painter, p1, p2);
        };

        // One fill line per covered bucket, spanning the bucket envelope.
        for (const QwtTubeNode& node : nodes) {
            if (node.inRange)
                emitFillLine(static_cast<int>(node.value), node.lowerMin, node.upperMax);
        }

        // Interpolate one fill line for every empty device pixel between
        // consecutive nodes. The loop is limited to the canvas pixel range.
        const double minGapLimit = static_cast<double>(valueMinPx) - 1.0;
        const double maxGapLimit = static_cast<double>(valueMaxPx) + 1.0;

        for (int i = 1; i < nodeCount; i++) {
            const QwtTubeNode& a = nodes[ i - 1 ];
            const QwtTubeNode& b = nodes[ i ];

            const double delta = b.value - a.value;
            if (delta == 0.0)
                continue;

            const double gapLow  = qMax(qMin(a.value, b.value), minGapLimit);
            const double gapHigh = qMin(qMax(a.value, b.value), maxGapLimit);

            const int first = qMax(valueMinPx, static_cast<int>(std::floor(gapLow)) + 1);
            const int last  = qMin(valueMaxPx, static_cast<int>(std::ceil(gapHigh)) - 1);

            for (int v = first; v <= last; v++) {
                const double ratio = (static_cast<double>(v) - a.value) / delta;
                const int lowerPx  = qwtSafeRound(a.lowerLast + ratio * (b.lowerFirst - a.lowerLast));
                const int upperPx  = qwtSafeRound(a.upperLast + ratio * (b.upperFirst - a.upperLast));
                emitFillLine(v, lowerPx, upperPx);
            }
        }

        painter->restore();
    }

    if (hasBorder) {
        painter->save();

        // The boundary is emitted as separate segments. For wide flat-capped
        // pens flat caps would leave small notches at the joints, so the local
        // pen uses square caps to let adjacent segments overlap. Center line
        // geometry, line width, color and pen style stay unchanged; the
        // caller's pen object is not modified.
        QPen borderPen = pen;
        if (borderPen.capStyle() == Qt::FlatCap && QwtPainter::effectivePenWidth(borderPen) > 1.0)
            borderPen.setCapStyle(Qt::SquareCap);
        painter->setPen(borderPen);
        painter->setBrush(Qt::NoBrush);

        const auto emitBorderLine = [&](double value1, double interval1, double value2, double interval2) {
            const QPointF d1 = toDevicePoint(value1, interval1);
            const QPointF d2 = toDevicePoint(value2, interval2);

            double x1 = d1.x();
            double y1 = d1.y();
            double x2 = d2.x();
            double y2 = d2.y();

            if (!qwtClipTubeLine(borderClipDevice, x1, y1, x2, y2))
                return;

            if (x1 == x2 && y1 == y2)
                return;

            const QPointF p1 = deviceToLogical(QPointF(x1, y1));
            const QPointF p2 = deviceToLogical(QPointF(x2, y2));
            QwtPainter::drawLine(painter, p1, p2);
        };

        // Boundary envelopes of the samples inside each device pixel bucket.
        for (const QwtTubeNode& node : nodes) {
            if (!node.inRange)
                continue;

            if (node.lowerMin != node.lowerMax)
                emitBorderLine(node.value, node.lowerMin, node.value, node.lowerMax);
            if (node.upperMin != node.upperMax)
                emitBorderLine(node.value, node.upperMin, node.value, node.upperMax);
        }

        // Connect the boundary exit values of a node with the boundary entry
        // values of the next node. For empty buckets this is the boundary
        // interpolation between both samples, clipped to the border area.
        for (int i = 1; i < nodeCount; i++) {
            const QwtTubeNode& a = nodes[ i - 1 ];
            const QwtTubeNode& b = nodes[ i ];

            emitBorderLine(a.value, a.lowerLast, b.value, b.lowerFirst);
            emitBorderLine(a.value, a.upperLast, b.value, b.upperFirst);
        }

        painter->restore();
    }

    return true;
}
}  // namespace

class QwtPlotIntervalCurve::PrivateData
{
    QWT_DECLARE_PUBLIC(QwtPlotIntervalCurve)
public:
    PrivateData(QwtPlotIntervalCurve* p)
        : q_ptr(p), style(QwtPlotIntervalCurve::Tube), symbol(nullptr), pen(Qt::black), brush(Qt::NoBrush)
    {
        paintAttributes = QwtPlotIntervalCurve::ClipPolygons;
        paintAttributes |= QwtPlotIntervalCurve::ClipSymbol;

        pen.setCapStyle(Qt::FlatCap);
    }

    ~PrivateData()
    {
        delete symbol;
    }

    QwtPlotIntervalCurve::CurveStyle style;
    const QwtIntervalSymbol* symbol;

    QPen pen;
    QBrush brush;
    bool m_userSetPen = false;

    QwtPlotIntervalCurve::PaintAttributes paintAttributes;
};

/**
 * @brief Constructor
 * @param[in] title Title of the curve
 *
 */
QwtPlotIntervalCurve::QwtPlotIntervalCurve(const QwtText& title) : QwtPlotSeriesItem(title), QWT_PIMPL_CONSTRUCT
{
    init();
}

/**
 * @brief Constructor
 * @param[in] title Title of the curve
 *
 */
QwtPlotIntervalCurve::QwtPlotIntervalCurve(const QString& title)
    : QwtPlotSeriesItem(QwtText(title)), QWT_PIMPL_CONSTRUCT
{
    init();
}

/**
 * @brief Destructor
 *
 */
QwtPlotIntervalCurve::~QwtPlotIntervalCurve()
{
}

//! Initialize internal members
void QwtPlotIntervalCurve::init()
{
    setItemAttribute(QwtPlotItem::Legend, true);
    setItemAttribute(QwtPlotItem::AutoScale, true);
    setData(new QwtIntervalSeriesData());

    setZ(19.0);
}

/**
 * @brief Get the runtime type information
 * @return QwtPlotItem::Rtti_PlotIntervalCurve
 *
 */
int QwtPlotIntervalCurve::rtti() const
{
    return QwtPlotIntervalCurve::Rtti_PlotIntervalCurve;
}

/**
 * @brief Attach the interval curve to a plot
 * @details If the pen has not been explicitly set by the user, the interval curve
 *          automatically receives a color from the plot's color cycle.
 *          The brush is set to a semi-transparent version of the same color.
 * @param plot Plot to attach to (nullptr to detach)
 */
void QwtPlotIntervalCurve::attach(QwtPlot* plot)
{
    QWT_D(d);
    if (plot && !d->m_userSetPen && d->pen.color() == QColor(Qt::black)) {
        const QColor c = plot->nextColorForItem(rtti());
        d->pen         = QPen(c, d->pen.widthF(), d->pen.style());
        d->pen.setCapStyle(Qt::FlatCap);
        d->brush = QBrush(QColor(c.red(), c.green(), c.blue(), 128));
    }
    QwtPlotItem::attach(plot);
}

/**
 * @brief Specify an attribute how to draw the curve
 * @param[in] attribute Paint attribute
 * @param[in] on On/Off
 * @sa testPaintAttribute()
 *
 */
void QwtPlotIntervalCurve::setPaintAttribute(PaintAttribute attribute, bool on)
{
    QWT_D(d);
    if (on)
        d->paintAttributes |= attribute;
    else
        d->paintAttributes &= ~attribute;
}

/**
 * @brief Test if a paint attribute is enabled
 * @return True when attribute is enabled
 * @sa PaintAttribute, setPaintAttribute()
 *
 */
bool QwtPlotIntervalCurve::testPaintAttribute(PaintAttribute attribute) const
{
    QWT_DC(d);
    return (d->paintAttributes & attribute);
}

/**
 * @brief Initialize data with an array of samples
 * @param[in] samples Vector of samples
 *
 */
void QwtPlotIntervalCurve::setSamples(const QVector< QwtIntervalSample >& samples)
{
    setData(new QwtIntervalSeriesData(samples));
}

/**
 * @brief Assign a series of samples
 * @details setSamples() is just a wrapper for setData() without any additional
 *          value - beside that it is easier to find for the developer.
 * @param[in] data Data
 * @warning The item takes ownership of the data object, deleting
 *          it when its not used anymore.
 *
 */
void QwtPlotIntervalCurve::setSamples(QwtSeriesData< QwtIntervalSample >* data)
{
    setData(data);
}

/**
 * @brief Set the curve's drawing style
 * @param[in] style Curve style
 * @sa CurveStyle, style()
 *
 */
void QwtPlotIntervalCurve::setStyle(CurveStyle style)
{
    QWT_D(d);
    if (style != d->style) {
        d->style = style;

        legendChanged();
        itemChanged();
    }
}

/**
 * @brief Get the curve's drawing style
 * @return Style of the curve
 * @sa setStyle()
 *
 */
QwtPlotIntervalCurve::CurveStyle QwtPlotIntervalCurve::style() const
{
    QWT_DC(d);
    return d->style;
}

/**
 * @brief Assign a symbol
 * @param[in] symbol Symbol
 * @sa symbol()
 *
 */
void QwtPlotIntervalCurve::setSymbol(const QwtIntervalSymbol* symbol)
{
    QWT_D(d);
    if (symbol != d->symbol) {
        delete d->symbol;
        d->symbol = symbol;

        legendChanged();
        itemChanged();
    }
}

/**
 * @brief Get the current symbol
 * @return Current symbol or nullptr when no symbol has been assigned
 * @sa setSymbol()
 *
 */
const QwtIntervalSymbol* QwtPlotIntervalCurve::symbol() const
{
    QWT_DC(d);
    return d->symbol;
}

/**
 * @brief Build and assign a pen
 * @details In Qt5 the default pen width is 1.0 (0.0 in Qt4) what makes it
 *          non cosmetic (see QPen::isCosmetic()). This method has been introduced
 *          to hide this incompatibility.
 * @param[in] color Pen color
 * @param[in] width Pen width
 * @param[in] style Pen style
 * @sa pen(), brush()
 *
 */
void QwtPlotIntervalCurve::setPen(const QColor& color, qreal width, Qt::PenStyle style)
{
    setPen(QPen(color, width, style));
}

/**
 * @brief Assign a pen
 * @param[in] pen New pen
 * @sa pen(), brush()
 *
 */
void QwtPlotIntervalCurve::setPen(const QPen& pen)
{
    QWT_D(d);
    d->m_userSetPen = true;
    if (pen != d->pen) {
        d->pen = pen;

        legendChanged();
        itemChanged();
    }
}

/**
 * @brief Get the pen used to draw the lines
 * @return Pen used to draw the lines
 * @sa setPen(), brush()
 *
 */
const QPen& QwtPlotIntervalCurve::pen() const
{
    QWT_DC(d);
    return d->pen;
}

/**
 * @brief Assign a brush
 * @details The brush is used to fill the area in Tube style().
 * @param[in] brush Brush
 * @sa brush(), pen(), setStyle(), CurveStyle
 *
 */
void QwtPlotIntervalCurve::setBrush(const QBrush& brush)
{
    QWT_D(d);
    if (brush != d->brush) {
        d->brush = brush;

        legendChanged();
        itemChanged();
    }
}

/**
 * @brief Get the brush used to fill the area in Tube style()
 * @return Brush used to fill the area in Tube style()
 * @sa setBrush(), setStyle(), CurveStyle
 *
 */
const QBrush& QwtPlotIntervalCurve::brush() const
{
    QWT_DC(d);
    return d->brush;
}

/**
 * @brief Get the bounding rectangle of all samples
 * @return Bounding rectangle of all samples. For an empty series the rectangle is invalid.
 *
 */
QRectF QwtPlotIntervalCurve::boundingRect() const
{
    QRectF rect = QwtPlotSeriesItem::boundingRect();
    if (orientation() == Qt::Vertical)
        rect.setRect(rect.y(), rect.x(), rect.height(), rect.width());

    return rect;
}

/**
 * @brief Draw a subset of the samples
 * @param[in] painter Painter
 * @param[in] xMap Maps x-values into pixel coordinates
 * @param[in] yMap Maps y-values into pixel coordinates
 * @param[in] canvasRect Contents rectangle of the canvas
 * @param[in] from Index of the first sample to be painted
 * @param[in] to Index of the last sample to be painted. If to < 0, the series will be painted to its last sample.
 * @sa drawTube(), drawSymbols()
 *
 */
void QwtPlotIntervalCurve::drawSeries(QPainter* painter,
                                      const QwtScaleMap& xMap,
                                      const QwtScaleMap& yMap,
                                      const QRectF& canvasRect,
                                      int from,
                                      int to) const
{
    if (to < 0)
        to = dataSize() - 1;

    if (from < 0)
        from = 0;

    if (from > to)
        return;

    QWT_DC(d);
    switch (d->style) {
    case Tube:
        drawTube(painter, xMap, yMap, canvasRect, from, to);
        break;

    case NoCurve:
    default:
        break;
    }

    if (d->symbol && (d->symbol->style() != QwtIntervalSymbol::NoSymbol)) {
        drawSymbols(painter, *d->symbol, xMap, yMap, canvasRect, from, to);
    }
}

/**
 * @brief Draw a tube
 * @details By default, two curves are built from the upper and lower limits of
 *          the intervals and drawn with pen(). The area between the curves is
 *          filled with brush().
 *
 *          When the opt-in TubeAsLines paint attribute is enabled and the
 *          painter works on an integer pixel device (uniform positive device
 *          pixel ratio, no rotation, no shear), the tube is instead rendered
 *          with one fill line per device pixel along the value axis and with
 *          pixel bucketed border envelopes and connectors. The fill uses
 *          brush().color() including alpha and temporarily disables
 *          antialiasing; the border uses pen() with its current width, color,
 *          style and antialiasing state. See QwtPlotIntervalCurve::TubeAsLines
 *          for the complete fallback conditions, visual differences and the
 *          output line bound (at most 5 * P + 2 lines for P device pixels along
 *          the value axis).
 *
 *          If any precondition of the line renderer is not satisfied, painting
 *          falls back to the complete polygon path without emitting partial
 *          output.
 *
 * @param painter Painter
 * @param xMap Maps x-values into pixel coordinates.
 * @param yMap Maps y-values into pixel coordinates.
 * @param canvasRect Contents rectangle of the canvas
 * @param from Index of the first sample to be painted
 * @param to Index of the last sample to be painted. If to < 0 the
 *          series will be painted to its last sample.
 *
 * @sa drawSeries(), drawSymbols(), QwtPlotIntervalCurve::TubeAsLines
 */
void QwtPlotIntervalCurve::drawTube(QPainter* painter,
                                    const QwtScaleMap& xMap,
                                    const QwtScaleMap& yMap,
                                    const QRectF& canvasRect,
                                    int from,
                                    int to) const
{
    QWT_DC(d);

    if (testPaintAttribute(TubeAsLines) && qwtDrawTubeAsLines(this, painter, xMap, yMap, canvasRect, from, to))
        return;

    const bool doAlign = QwtPainter::roundingAlignment(painter);

    painter->save();

    const size_t size = to - from + 1;
    QPolygonF polygon(2 * size);
    QPointF* points = polygon.data();

    // Pre-scan for first valid sample to seed leading-NaN fallback
    QPointF seedMin, seedMax;
    bool hasValid = false;
    for (uint k = 0; k < size; k++) {
        const QwtIntervalSample s = sample(from + k);
        if (!isSampleNanOrInf(s)) {
            if (orientation() == Qt::Vertical) {
                double x  = xMap.transform(s.value);
                double y1 = yMap.transform(s.interval.minValue());
                double y2 = yMap.transform(s.interval.maxValue());
                if (doAlign) {
                    x  = qwtSafeRoundF(x);
                    y1 = qwtSafeRoundF(y1);
                    y2 = qwtSafeRoundF(y2);
                }
                seedMin = QPointF(x, y1);
                seedMax = QPointF(x, y2);
            } else {
                double y  = yMap.transform(s.value);
                double x1 = xMap.transform(s.interval.minValue());
                double x2 = xMap.transform(s.interval.maxValue());
                if (doAlign) {
                    y  = qwtSafeRoundF(y);
                    x1 = qwtSafeRoundF(x1);
                    x2 = qwtSafeRoundF(x2);
                }
                seedMin = QPointF(x1, y);
                seedMax = QPointF(x2, y);
            }
            hasValid = true;
            break;
        }
    }
    if (!hasValid) {
        painter->restore();
        return;
    }

    for (uint i = 0; i < size; i++) {
        QPointF& minValue = points[ i ];
        QPointF& maxValue = points[ 2 * size - 1 - i ];

        const QwtIntervalSample intervalSample = sample(from + i);

        if (isSampleNanOrInf(intervalSample)) {
            if (i > 0) {
                minValue = points[ i - 1 ];
                maxValue = points[ 2 * size - i ];
            } else {
                minValue = seedMin;
                maxValue = seedMax;
            }
            continue;
        }

        if (orientation() == Qt::Vertical) {
            double x  = xMap.transform(intervalSample.value);
            double y1 = yMap.transform(intervalSample.interval.minValue());
            double y2 = yMap.transform(intervalSample.interval.maxValue());
            if (doAlign) {
                x  = qwtSafeRoundF(x);
                y1 = qwtSafeRoundF(y1);
                y2 = qwtSafeRoundF(y2);
            }

            minValue.rx() = x;
            minValue.ry() = y1;
            maxValue.rx() = x;
            maxValue.ry() = y2;
        } else {
            double y  = yMap.transform(intervalSample.value);
            double x1 = xMap.transform(intervalSample.interval.minValue());
            double x2 = xMap.transform(intervalSample.interval.maxValue());
            if (doAlign) {
                y  = qwtSafeRoundF(y);
                x1 = qwtSafeRoundF(x1);
                x2 = qwtSafeRoundF(x2);
            }

            minValue.rx() = x1;
            minValue.ry() = y;
            maxValue.rx() = x2;
            maxValue.ry() = y;
        }
    }

    if (d->brush.style() != Qt::NoBrush) {
        painter->setPen(QPen(Qt::NoPen));
        painter->setBrush(d->brush);

        if (d->paintAttributes & ClipPolygons) {
            const qreal m     = 1.0;
            const QPolygonF p = QwtClipper::clippedPolygonF(canvasRect.adjusted(-m, -m, m, m), polygon, true);

            QwtPainter::drawPolygon(painter, p);
        } else {
            QwtPainter::drawPolygon(painter, polygon);
        }
    }

    if (d->pen.style() != Qt::NoPen) {
        painter->setPen(d->pen);
        painter->setBrush(Qt::NoBrush);

        if (d->paintAttributes & ClipPolygons) {
            qreal pw              = QwtPainter::effectivePenWidth(painter->pen());
            const QRectF clipRect = canvasRect.adjusted(-pw, -pw, pw, pw);

            QPolygonF p(size);

            std::memcpy(p.data(), points, size * sizeof(QPointF));
            QwtPainter::drawPolyline(painter, QwtClipper::clippedPolygonF(clipRect, p));

            std::memcpy(p.data(), points + size, size * sizeof(QPointF));
            QwtPainter::drawPolyline(painter, QwtClipper::clippedPolygonF(clipRect, p));
        } else {
            QwtPainter::drawPolyline(painter, points, size);
            QwtPainter::drawPolyline(painter, points + size, size);
        }
    }

    painter->restore();
}

/*!
   Draw symbols for a subset of the samples

   @param painter Painter
   @param symbol Interval symbol
   @param xMap x map
   @param yMap y map
   @param canvasRect Contents rectangle of the canvas
   @param from Index of the first sample to be painted
   @param to Index of the last sample to be painted

   @sa setSymbol(), drawSeries(), drawTube()
 */
void QwtPlotIntervalCurve::drawSymbols(QPainter* painter,
                                       const QwtIntervalSymbol& symbol,
                                       const QwtScaleMap& xMap,
                                       const QwtScaleMap& yMap,
                                       const QRectF& canvasRect,
                                       int from,
                                       int to) const
{
    QWT_DC(d);
    painter->save();

    QPen pen = symbol.pen();
    pen.setCapStyle(Qt::FlatCap);

    painter->setPen(pen);
    painter->setBrush(symbol.brush());

    const QRectF tr = QwtScaleMap::invTransform(xMap, yMap, canvasRect);

    const double xMin = tr.left();
    const double xMax = tr.right();
    const double yMin = tr.top();
    const double yMax = tr.bottom();

    const bool doClip = d->paintAttributes & ClipSymbol;

    for (int i = from; i <= to; i++) {
        const QwtIntervalSample s = sample(i);

        if (isSampleNanOrInf(s))
            continue;

        if (orientation() == Qt::Vertical) {
            if (!doClip || qwtIsVSampleInside(s, xMin, xMax, yMin, yMax)) {
                const double x  = xMap.transform(s.value);
                const double y1 = yMap.transform(s.interval.minValue());
                const double y2 = yMap.transform(s.interval.maxValue());

                symbol.draw(painter, orientation(), QPointF(x, y1), QPointF(x, y2));
            }
        } else {
            if (!doClip || qwtIsHSampleInside(s, xMin, xMax, yMin, yMax)) {
                const double y  = yMap.transform(s.value);
                const double x1 = xMap.transform(s.interval.minValue());
                const double x2 = xMap.transform(s.interval.maxValue());

                symbol.draw(painter, orientation(), QPointF(x1, y), QPointF(x2, y));
            }
        }
    }

    painter->restore();
}

/**
 * @brief Get the icon for the legend
 * @details In case of Tube style() the icon is a plain rectangle filled with the brush().
 *          If a symbol is assigned it is scaled to size.
 * @param[in] index Index of the legend entry (ignored as there is only one)
 * @param[in] size Icon size
 * @return Icon for the legend
 * @sa QwtPlotItem::setLegendIconSize(), QwtPlotItem::legendData()
 *
 */
QwtGraphic QwtPlotIntervalCurve::legendIcon(int index, const QSizeF& size) const
{
    QWT_DC(d);
    Q_UNUSED(index);

    if (size.isEmpty())
        return QwtGraphic();

    QwtGraphic icon;
    icon.setDefaultSize(size);
    icon.setRenderHint(QwtGraphic::RenderPensUnscaled, true);

    QPainter painter(&icon);
    painter.setRenderHint(QPainter::Antialiasing, testRenderHint(QwtPlotItem::RenderAntialiased));

    if (d->style == Tube) {
        QRectF r(0, 0, size.width(), size.height());
        painter.fillRect(r, d->brush);
    }

    if (d->symbol && (d->symbol->style() != QwtIntervalSymbol::NoSymbol)) {
        QPen pen = d->symbol->pen();
        pen.setWidthF(pen.widthF());
        pen.setCapStyle(Qt::FlatCap);

        painter.setPen(pen);
        painter.setBrush(d->symbol->brush());

        if (orientation() == Qt::Vertical) {
            const double x = 0.5 * size.width();

            d->symbol->draw(&painter, orientation(), QPointF(x, 0), QPointF(x, size.height() - 1.0));
        } else {
            const double y = 0.5 * size.height();

            d->symbol->draw(&painter, orientation(), QPointF(0.0, y), QPointF(size.width() - 1.0, y));
        }
    }

    return icon;
}
