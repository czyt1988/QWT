/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *
 * Shared rendering, recording and image verification helpers for the
 * TubeAsLines tests and benchmark.
 *****************************************************************************/

#ifndef QWT_INTERVAL_CURVE_TUBE_TEST_UTILS_H
#define QWT_INTERVAL_CURVE_TUBE_TEST_UTILS_H

#include "recording_paintdevice.h"

#include <QImage>
#include <QPen>
#include <QTransform>
#include <QVector>
#include <QtMath>

#include <qwt_painter.h>
#include <qwt_plot_intervalcurve.h>
#include <qwt_samples.h>
#include <qwt_scale_map.h>

#include <algorithm>
#include <cmath>
#include <cstring>

namespace tube_test
{
struct CurveSpec
{
    QVector< QwtIntervalSample > samples;
    Qt::Orientation orientation = Qt::Vertical;
    bool valueAxisReversed = false;
    bool intervalAxisReversed = false;
    bool clipPolygons = true;
    bool antialiased = false;
    bool tubeAsLines = false;
    QPen pen = QPen(QColor(0, 40, 150), 1.0, Qt::SolidLine, Qt::FlatCap, Qt::BevelJoin);
    QBrush brush = QBrush(QColor(235, 130, 110));
    QRectF canvasRect = QRectF(0.0, 0.0, 320.0, 240.0);
    QSize logicalSize = QSize(320, 240);
    qreal dpr = 1.0;
    int from = 0;
    int to = -1;
    bool clipToCanvas = true;
    QTransform worldTransform;
};

inline void configureCurve(QwtPlotIntervalCurve& curve, const CurveSpec& spec)
{
    curve.setOrientation(spec.orientation);
    curve.setSamples(spec.samples);
    curve.setPaintAttribute(QwtPlotIntervalCurve::ClipPolygons, spec.clipPolygons);
    curve.setPaintAttribute(QwtPlotIntervalCurve::ClipSymbol, true);
    if (spec.tubeAsLines)
        curve.setPaintAttribute(QwtPlotIntervalCurve::TubeAsLines, true);
    curve.setPen(spec.pen);
    curve.setBrush(spec.brush);
    curve.setRenderHint(QwtPlotItem::RenderAntialiased, spec.antialiased);
}

inline void buildScaleMaps(const CurveSpec& spec, QwtScaleMap& xMap, QwtScaleMap& yMap)
{
    const QRectF r = spec.canvasRect;
    const bool vertical = spec.orientation == Qt::Vertical;

    xMap.setScaleInterval(0.0, 10.0);
    yMap.setScaleInterval(0.0, 10.0);

    const bool xReversed = vertical ? spec.valueAxisReversed : spec.intervalAxisReversed;
    const bool yReversed = vertical ? spec.intervalAxisReversed : spec.valueAxisReversed;

    if (xReversed)
        xMap.setPaintInterval(r.right(), r.left());
    else
        xMap.setPaintInterval(r.left(), r.right());

    if (yReversed)
        yMap.setPaintInterval(r.top(), r.bottom());
    else
        yMap.setPaintInterval(r.bottom(), r.top());
}

inline QImage renderImage(const CurveSpec& spec)
{
    const int deviceWidth = qMax(1, qRound(spec.logicalSize.width() * spec.dpr));
    const int deviceHeight = qMax(1, qRound(spec.logicalSize.height() * spec.dpr));

    QImage image(deviceWidth, deviceHeight, QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(spec.dpr);
    image.fill(Qt::white);

    QPainter painter(&image);
    if (spec.antialiased)
        painter.setRenderHint(QPainter::Antialiasing, true);
    if (spec.clipToCanvas)
        painter.setClipRect(spec.canvasRect);
    if (!spec.worldTransform.isIdentity())
        painter.setWorldTransform(spec.worldTransform);

    QwtPlotIntervalCurve curve;
    configureCurve(curve, spec);
    QwtScaleMap xMap, yMap;
    buildScaleMaps(spec, xMap, yMap);
    curve.drawSeries(&painter, xMap, yMap, spec.canvasRect, spec.from, spec.to);
    painter.end();

    return image;
}

inline QImage renderImageWithViewTransform(const CurveSpec& spec, const QRect& viewport, const QRect& window)
{
    const int deviceWidth = qMax(1, qRound(spec.logicalSize.width() * spec.dpr));
    const int deviceHeight = qMax(1, qRound(spec.logicalSize.height() * spec.dpr));

    QImage image(deviceWidth, deviceHeight, QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(spec.dpr);
    image.fill(Qt::white);

    QPainter painter(&image);
    if (spec.clipToCanvas)
        painter.setClipRect(spec.canvasRect);
    painter.setViewport(viewport);
    painter.setWindow(window);

    QwtPlotIntervalCurve curve;
    configureCurve(curve, spec);
    QwtScaleMap xMap, yMap;
    buildScaleMaps(spec, xMap, yMap);
    curve.drawSeries(&painter, xMap, yMap, spec.canvasRect, spec.from, spec.to);
    painter.end();

    return image;
}

inline bool imagesEqual(const QImage& a, const QImage& b)
{
    if (a.size() != b.size())
        return false;

    const QImage ca = a.convertToFormat(QImage::Format_ARGB32);
    const QImage cb = b.convertToFormat(QImage::Format_ARGB32);
    for (int y = 0; y < ca.height(); y++) {
        if (std::memcmp(ca.constScanLine(y), cb.constScanLine(y), static_cast< size_t >(ca.width()) * 4) != 0)
            return false;
    }
    return true;
}

inline QRgb blendOver(const QColor& color, QRgb background)
{
    QImage image(2, 2, QImage::Format_ARGB32_Premultiplied);
    image.fill(QColor::fromRgb(background));
    QPainter painter(&image);
    painter.fillRect(image.rect(), color);
    painter.end();
    return image.pixel(0, 0);
}

inline QRgb blendedOverWhite(const QColor& color)
{
    return blendOver(color, qRgb(255, 255, 255)) | 0xff000000u;
}

inline int colorDistance(QRgb a, QRgb b)
{
    return qAbs(qRed(a) - qRed(b)) + qAbs(qGreen(a) - qGreen(b)) + qAbs(qBlue(a) - qBlue(b));
}

inline bool isBackground(QRgb color, int tolerance = 18)
{
    return colorDistance(color, qRgb(255, 255, 255)) <= tolerance;
}

inline QVector< uchar > nonBackgroundMask(const QImage& image, int tolerance = 18)
{
    const QImage conv = image.convertToFormat(QImage::Format_ARGB32);
    QVector< uchar > mask(conv.width() * conv.height(), 0);
    for (int y = 0; y < conv.height(); y++) {
        const QRgb* line = reinterpret_cast< const QRgb* >(conv.constScanLine(y));
        for (int x = 0; x < conv.width(); x++) {
            if (!isBackground(line[ x ], tolerance))
                mask[ y * conv.width() + x ] = 1;
        }
    }
    return mask;
}

inline int nonBackgroundCount(const QImage& image, int tolerance = 18)
{
    const QImage conv = image.convertToFormat(QImage::Format_ARGB32);
    int count = 0;
    for (int y = 0; y < conv.height(); y++) {
        const QRgb* line = reinterpret_cast< const QRgb* >(conv.constScanLine(y));
        for (int x = 0; x < conv.width(); x++) {
            if (!isBackground(line[ x ], tolerance))
                count++;
        }
    }
    return count;
}

inline bool hasMaskNear(const QVector< uchar >& mask, int width, int height, int x, int y, int radius)
{
    for (int dy = -radius; dy <= radius; dy++) {
        const int py = y + dy;
        if (py < 0 || py >= height)
            continue;
        for (int dx = -radius; dx <= radius; dx++) {
            const int px = x + dx;
            if (px < 0 || px >= width)
                continue;
            if (mask[ py * width + px ])
                return true;
        }
    }
    return false;
}

inline bool hasBorderPixelNear(const QImage& image,
                               int centerX,
                               int centerY,
                               int radius,
                               QRgb borderColor,
                               int tolerance)
{
    const QImage conv = image.convertToFormat(QImage::Format_ARGB32);
    for (int dy = -radius; dy <= radius; dy++) {
        const int y = centerY + dy;
        if (y < 0 || y >= conv.height())
            continue;
        for (int dx = -radius; dx <= radius; dx++) {
            const int x = centerX + dx;
            if (x < 0 || x >= conv.width())
                continue;
            if (colorDistance(conv.pixel(x, y), borderColor) <= tolerance)
                return true;
        }
    }
    return false;
}

inline int valuePixelCount(const QRectF& canvasRect, qreal dpr, Qt::Orientation orientation = Qt::Vertical)
{
    const double begin = (orientation == Qt::Vertical ? canvasRect.left() : canvasRect.top()) * dpr;
    const double end = (orientation == Qt::Vertical ? canvasRect.right() : canvasRect.bottom()) * dpr;
    return static_cast< int >(std::ceil(end)) - static_cast< int >(std::floor(begin));
}

struct RecordingResult
{
    qreal dpr = 1.0;
    QTransform deviceTransform;
    int lineCalls = 0;
    int lineCount = 0;
    int polygonCalls = 0;
    int polygonPoints = 0;
    int pathCalls = 0;
    QVector< RecordedLine > lines;
    QVector< RecordedPolygon > polygons;
};

inline RecordingResult drawRecorded(const CurveSpec& spec,
                                    QPaintEngine::Type type = QPaintEngine::Raster,
                                    bool storeGeometry = true,
                                    const QRect& viewport = QRect(),
                                    const QRect& window = QRect(),
                                    bool storePolygons = true)
{
    const int deviceWidth = qMax(1, qRound(spec.logicalSize.width() * spec.dpr));
    const int deviceHeight = qMax(1, qRound(spec.logicalSize.height() * spec.dpr));

    RecordingDevice device(deviceWidth, deviceHeight, spec.dpr, type);
    device.engine()->storeGeometry = storeGeometry;
    device.engine()->storePolygons = storePolygons;
    device.engine()->reset();

    QPainter painter(&device);
    if (spec.antialiased)
        painter.setRenderHint(QPainter::Antialiasing, true);
    if (spec.clipToCanvas)
        painter.setClipRect(spec.canvasRect);
    if (!spec.worldTransform.isIdentity())
        painter.setWorldTransform(spec.worldTransform);
    if (viewport.isValid() && window.isValid()) {
        painter.setViewport(viewport);
        painter.setWindow(window);
    }

    const QTransform deviceTransform = painter.deviceTransform();

    QwtPlotIntervalCurve curve;
    configureCurve(curve, spec);
    QwtScaleMap xMap, yMap;
    buildScaleMaps(spec, xMap, yMap);
    curve.drawSeries(&painter, xMap, yMap, spec.canvasRect, spec.from, spec.to);
    painter.end();

    RecordingResult result;
    result.dpr = spec.dpr;
    result.deviceTransform = deviceTransform;
    result.lineCalls = device.engine()->lineCalls;
    result.lineCount = device.engine()->lineCount;
    result.polygonCalls = device.engine()->polygonCalls;
    result.polygonPoints = device.engine()->polygonPoints;
    result.pathCalls = device.engine()->pathCalls;
    result.lines = device.engine()->lines;
    result.polygons = device.engine()->polygons;
    return result;
}

struct LineClassification
{
    QVector< RecordedLine > fill;
    QVector< RecordedLine > border;
    QVector< RecordedLine > other;
    QString error;
};

inline LineClassification classifyLines(const RecordingResult& result,
                                        const QColor& fillColor,
                                        const QColor& borderColor)
{
    LineClassification classification;

    for (const RecordedLine& line : result.lines) {
        if (fillColor.isValid() && line.pen.color() == fillColor)
            classification.fill.append(line);
        else if (borderColor.isValid() && line.pen.color() == borderColor)
            classification.border.append(line);
        else
            classification.other.append(line);
    }

    return classification;
}

inline QString classifyExpectedLines(const RecordingResult& result,
                                     const CurveSpec& spec,
                                     LineClassification& classification)
{
    const bool hasFill = spec.brush.style() != Qt::NoBrush;
    const bool hasBorder = spec.pen.style() != Qt::NoPen;

    classification = classifyLines(result,
                                   hasFill ? spec.brush.color() : QColor(),
                                   hasBorder ? spec.pen.color() : QColor());

    if (!classification.other.isEmpty()) {
        return QStringLiteral("%1 unexpected lines with pen color %2 (fill=%3 border=%4)")
            .arg(classification.other.size())
            .arg(classification.other.first().pen.color().name(QColor::HexArgb),
                 hasFill ? spec.brush.color().name(QColor::HexArgb) : QStringLiteral("none"),
                 hasBorder ? spec.pen.color().name(QColor::HexArgb) : QStringLiteral("none"));
    }

    if (!hasFill && !classification.fill.isEmpty())
        return QStringLiteral("%1 fill lines emitted although brush is NoBrush").arg(classification.fill.size());
    if (!hasBorder && !classification.border.isEmpty())
        return QStringLiteral("%1 border lines emitted although pen is NoPen").arg(classification.border.size());

    const double expectedFillWidth = 1.0 / spec.dpr;
    for (const RecordedLine& line : classification.fill) {
        if (line.antialiasing)
            return QStringLiteral("fill line drawn with antialiasing enabled");
        if (qAbs(line.pen.widthF() - expectedFillWidth) > 1.0e-9)
            return QStringLiteral("fill pen width %1, expected %2").arg(line.pen.widthF()).arg(expectedFillWidth);
        if (line.pen.style() != Qt::SolidLine)
            return QStringLiteral("fill pen is not a solid line");
    }

    for (const RecordedLine& line : classification.border) {
        if (line.antialiasing != spec.antialiased)
            return QStringLiteral("border antialiasing %1, expected %2")
                .arg(line.antialiasing)
                .arg(spec.antialiased);
        if (qAbs(line.pen.widthF() - spec.pen.widthF()) > 1.0e-9)
            return QStringLiteral("border pen width %1, expected %2").arg(line.pen.widthF()).arg(spec.pen.widthF());
        if (line.pen.style() != spec.pen.style())
            return QStringLiteral("border pen style %1, expected %2")
                .arg(static_cast< int >(line.pen.style()))
                .arg(static_cast< int >(spec.pen.style()));
    }

    return QString();
}

inline QString checkLineBounds(const RecordingResult& result, const CurveSpec& spec)
{
    if (!spec.worldTransform.isIdentity())
        return QString(); // recorded coordinates are pre-world-transform

    const QTransform dt = result.deviceTransform;
    const QRectF deviceCanvas = dt.mapRect(spec.canvasRect);

    LineClassification classification;
    const QString classifyError = classifyExpectedLines(result, spec, classification);
    if (!classifyError.isEmpty())
        return classifyError;

    const double epsilon = 0.05;

    for (const RecordedLine& record : classification.fill) {
        const QPointF a = dt.map(record.line.p1());
        const QPointF b = dt.map(record.line.p2());

        const double minX = qMin(a.x(), b.x());
        const double maxX = qMax(a.x(), b.x());
        const double minY = qMin(a.y(), b.y());
        const double maxY = qMax(a.y(), b.y());

        if (minX < deviceCanvas.left() - epsilon || maxX > deviceCanvas.right() + epsilon
            || minY < deviceCanvas.top() - epsilon || maxY > deviceCanvas.bottom() + epsilon) {
            return QStringLiteral("fill line (%1,%2)-(%3,%4) leaves canvas (%5,%6,%7,%8)")
                .arg(minX).arg(minY).arg(maxX).arg(maxY)
                .arg(deviceCanvas.left()).arg(deviceCanvas.top()).arg(deviceCanvas.right()).arg(deviceCanvas.bottom());
        }

        if (spec.orientation == Qt::Vertical) {
            if (qAbs(a.x() - b.x()) > 1.0e-9)
                return QStringLiteral("vertical fill line is not vertical");
        } else {
            if (qAbs(a.y() - b.y()) > 1.0e-9)
                return QStringLiteral("horizontal fill line is not horizontal");
        }
    }

    const double margin = (spec.pen.style() != Qt::NoPen)
                              ? QwtPainter::effectivePenWidth(spec.pen) * spec.dpr
                              : 0.0;
    const QRectF borderRect =
        deviceCanvas.adjusted(-margin - epsilon, -margin - epsilon, margin + epsilon, margin + epsilon);

    for (const RecordedLine& record : classification.border) {
        const QPointF a = dt.map(record.line.p1());
        const QPointF b = dt.map(record.line.p2());
        if (!borderRect.contains(a) || !borderRect.contains(b)) {
            return QStringLiteral("border line (%1,%2)-(%3,%4) leaves border clip (%5,%6,%7,%8)")
                .arg(a.x()).arg(a.y()).arg(b.x()).arg(b.y())
                .arg(borderRect.left()).arg(borderRect.top()).arg(borderRect.right()).arg(borderRect.bottom());
        }
    }

    return QString();
}

inline QString checkLineUpperBound(const RecordingResult& result, const CurveSpec& spec)
{
    LineClassification classification;
    const QString classifyError = classifyExpectedLines(result, spec, classification);
    if (!classifyError.isEmpty())
        return classifyError;

    const int pixelCount = valuePixelCount(spec.canvasRect, spec.dpr, spec.orientation);
    if (pixelCount <= 0)
        return QStringLiteral("invalid canvas pixel count %1").arg(pixelCount);

    const int fill = classification.fill.size();
    const int border = classification.border.size();
    const int total = fill + border;

    if (fill > pixelCount + 1)
        return QStringLiteral("fill lines %1 exceed P+1 (%2)").arg(fill).arg(pixelCount + 1);
    if (border > 4 * (pixelCount + 1))
        return QStringLiteral("border lines %1 exceed 4*(P+1) (%2)").arg(border).arg(4 * (pixelCount + 1));
    if (total > 5 * (pixelCount + 1))
        return QStringLiteral("total lines %1 exceed 5*(P+1) (%2)").arg(total).arg(5 * (pixelCount + 1));

    // Stricter internal bound documented on TubeAsLines.
    if (fill > pixelCount)
        return QStringLiteral("fill lines %1 exceed P (%2)").arg(fill).arg(pixelCount);
    if (border > 4 * pixelCount + 2)
        return QStringLiteral("border lines %1 exceed 4*P+2 (%2)").arg(border).arg(4 * pixelCount + 2);
    if (total > 5 * pixelCount + 2)
        return QStringLiteral("total lines %1 exceed 5*P+2 (%2)").arg(total).arg(5 * pixelCount + 2);

    if (result.polygonCalls != 0)
        return QStringLiteral("line renderer emitted %1 polygon calls").arg(result.polygonCalls);
    if (result.pathCalls != 0)
        return QStringLiteral("line renderer emitted %1 path calls").arg(result.pathCalls);

    if ((spec.brush.style() != Qt::NoBrush || spec.pen.style() != Qt::NoPen) && result.lineCalls == 0)
        return QStringLiteral("line renderer emitted no lines at all");

    return QString();
}

struct LineStats
{
    int fill = 0;
    int border = 0;
    int total = 0;
    int pixelCount = 0;
};

inline QString checkActiveLinePath(const CurveSpec& spec, LineStats* stats = nullptr, bool storeGeometry = true)
{
    const RecordingResult result = drawRecorded(spec, QPaintEngine::Raster, storeGeometry);
    const QString boundsError = checkLineBounds(result, spec);
    if (!boundsError.isEmpty())
        return boundsError;

    const QString boundError = checkLineUpperBound(result, spec);
    if (boundError.isEmpty() && stats) {
        LineClassification classification;
        classifyExpectedLines(result, spec, classification);
        stats->fill = classification.fill.size();
        stats->border = classification.border.size();
        stats->total = stats->fill + stats->border;
        stats->pixelCount = valuePixelCount(spec.canvasRect, spec.dpr, spec.orientation);
    }
    return boundError;
}

inline QString verifyFallbackImage(const CurveSpec& spec)
{
    CurveSpec off = spec;
    off.tubeAsLines = false;
    CurveSpec on = spec;
    on.tubeAsLines = true;

    const QImage a = renderImage(off);
    const QImage b = renderImage(on);
    if (!imagesEqual(a, b))
        return QStringLiteral("fallback rendering differs from default polygon path");

    const RecordingResult recordedOff = drawRecorded(off);
    const RecordingResult recordedOn = drawRecorded(on);
    if (recordedOff.lineCount != recordedOn.lineCount || recordedOff.polygonCalls != recordedOn.polygonCalls
        || recordedOff.polygonPoints != recordedOn.polygonPoints) {
        return QStringLiteral(
                   "fallback draw calls differ: off(lines=%1 polygons=%2 points=%3) on(lines=%4 polygons=%5 points=%6)")
            .arg(recordedOff.lineCount)
            .arg(recordedOff.polygonCalls)
            .arg(recordedOff.polygonPoints)
            .arg(recordedOn.lineCount)
            .arg(recordedOn.polygonCalls)
            .arg(recordedOn.polygonPoints);
    }
    if (recordedOn.lineCount != 0)
        return QStringLiteral("fallback unexpectedly emitted %1 direct lines").arg(recordedOn.lineCount);

    return QString();
}

inline QString verifyFallbackOnEngine(const CurveSpec& spec, QPaintEngine::Type type)
{
    CurveSpec off = spec;
    off.tubeAsLines = false;
    CurveSpec on = spec;
    on.tubeAsLines = true;

    const RecordingResult a = drawRecorded(off, type, true);
    const RecordingResult b = drawRecorded(on, type, true);

    if (a.lineCount != b.lineCount || a.polygonCalls != b.polygonCalls || a.polygonPoints != b.polygonPoints
        || a.lines.size() != b.lines.size() || a.polygons.size() != b.polygons.size()) {
        return QStringLiteral(
                   "engine type %1 fallback differs: off(lines=%2 polygons=%3 points=%4) on(lines=%5 polygons=%6 points=%7)")
            .arg(static_cast< int >(type))
            .arg(a.lineCount)
            .arg(a.polygonCalls)
            .arg(a.polygonPoints)
            .arg(b.lineCount)
            .arg(b.polygonCalls)
            .arg(b.polygonPoints);
    }

    if (b.lineCount != 0)
        return QStringLiteral("engine type %1 fallback emitted %2 direct lines")
            .arg(static_cast< int >(type))
            .arg(b.lineCount);

    return QString();
}

struct VerificationOptions
{
    bool checkMissing = true;
    bool checkCoverage = true;
    bool checkBounds = true;
    bool checkColors = true;
    bool checkBorder = true;
    int erodeRadius = 2;
    int dilateRadius = -1;
    int borderSearchRadius = -1;
    QString context;
};

// Reference lower and upper boundary in device coordinates at a vertical
// device value coordinate, from the original samples. Used to verify that the
// rendered border is present at every column.
struct ReferenceBoundary
{
    double value = 0.0;
    double lower = 0.0;
    double upper = 0.0;
};

inline QVector< ReferenceBoundary > referenceBoundaries(const CurveSpec& spec)
{
    QwtScaleMap xMap, yMap;
    buildScaleMaps(spec, xMap, yMap);

    const int from = qMax(0, spec.from);
    const int to = (spec.to < 0) ? spec.samples.size() - 1 : qMin(spec.to, spec.samples.size() - 1);
    const bool vertical = spec.orientation == Qt::Vertical;

    QVector< ReferenceBoundary > points;
    for (int i = from; i <= to; i++) {
        const QwtIntervalSample& sample = spec.samples[ i ];

        double value = 0.0;
        double interval1 = 0.0;
        double interval2 = 0.0;
        if (vertical) {
            value = xMap.transform(sample.value) * spec.dpr;
            interval1 = yMap.transform(sample.interval.minValue()) * spec.dpr;
            interval2 = yMap.transform(sample.interval.maxValue()) * spec.dpr;
        } else {
            value = yMap.transform(sample.value) * spec.dpr;
            interval1 = xMap.transform(sample.interval.minValue()) * spec.dpr;
            interval2 = xMap.transform(sample.interval.maxValue()) * spec.dpr;
        }

        ReferenceBoundary point;
        point.value = std::round(value);
        point.lower = std::round(qMin(interval1, interval2));
        point.upper = std::round(qMax(interval1, interval2));
        points.append(point);
    }

    std::sort(points.begin(), points.end(), [](const ReferenceBoundary& a, const ReferenceBoundary& b) {
        return a.value < b.value;
    });
    return points;
}

inline QString verifyBorderContinuity(const CurveSpec& spec, const QImage& newImage)
{
    const QVector< ReferenceBoundary > points = referenceBoundaries(spec);
    if (points.size() < 2)
        return QString();

    for (int i = 1; i < points.size(); i++) {
        if (points[ i ].value == points[ i - 1 ].value) {
            // Multiple samples mapped to one device pixel: vertical envelopes
            // are checked by the dense-bucket tests instead.
            return QString();
        }
    }

    const bool vertical = spec.orientation == Qt::Vertical;
    const double dpr = spec.dpr;
    const double canvasLeft = spec.canvasRect.left() * dpr;
    const double canvasRight = spec.canvasRect.right() * dpr;
    const double canvasTop = spec.canvasRect.top() * dpr;
    const double canvasBottom = spec.canvasRect.bottom() * dpr;

    const int valueMinPx = static_cast< int >(std::floor(vertical ? canvasLeft : canvasTop));
    const int valueMaxPx = static_cast< int >(std::ceil(vertical ? canvasRight : canvasBottom)) - 1;
    const int intervalMinPx = static_cast< int >(std::floor(vertical ? canvasTop : canvasLeft));
    const int intervalMaxPx = static_cast< int >(std::ceil(vertical ? canvasBottom : canvasRight));

    const QRgb borderColor = spec.pen.color().rgb() | 0xff000000u;
    const int searchRadius = qMax(3, static_cast< int >(std::ceil(spec.pen.widthF() * dpr * 0.5)) + 2);
    const int colorTolerance = 8;

    const int firstValue = qMax(valueMinPx, static_cast< int >(std::ceil(points.first().value)));
    const int lastValue = qMin(valueMaxPx, static_cast< int >(std::floor(points.last().value)));
    if (firstValue > lastValue)
        return QString();

    int segment = 0;
    for (int valuePx = firstValue; valuePx <= lastValue; valuePx++) {
        while (segment + 2 < points.size() && valuePx > points[ segment + 1 ].value)
            segment++;

        const ReferenceBoundary& a = points[ segment ];
        const ReferenceBoundary& b = points[ segment + 1 ];
        const double delta = b.value - a.value;
        if (delta <= 0.0)
            continue;
        const double ratio = qBound(0.0, (static_cast< double >(valuePx) - a.value) / delta, 1.0);
        const double lower = qRound(a.lower + ratio * (b.lower - a.lower));
        const double upper = qRound(a.upper + ratio * (b.upper - a.upper));

        const QPointF lowerPoint = vertical ? QPointF(valuePx, lower) : QPointF(lower, valuePx);
        const QPointF upperPoint = vertical ? QPointF(valuePx, upper) : QPointF(upper, valuePx);

        for (int which = 0; which < 2; which++) {
            const QPointF point = (which == 0) ? lowerPoint : upperPoint;
            const int intervalPx = static_cast< int >(which == 0 ? lower : upper);

            if (intervalPx < intervalMinPx || intervalPx > intervalMaxPx)
                continue;

            const int centerX = static_cast< int >(std::lround(point.x()));
            const int centerY = static_cast< int >(std::lround(point.y()));
            if (!hasBorderPixelNear(newImage, centerX, centerY, searchRadius, borderColor, colorTolerance)) {
                return QStringLiteral("missing border pixel near device (%1,%2) at value pixel %3 (lower=%4 upper=%5)")
                    .arg(centerX)
                    .arg(centerY)
                    .arg(valuePx)
                    .arg(lower)
                    .arg(upper);
            }
        }
    }

    return QString();
}

inline QString verifyActiveTube(const CurveSpec& baseSpec, const VerificationOptions& options = VerificationOptions())
{
    CurveSpec off = baseSpec;
    off.tubeAsLines = false;
    CurveSpec on = baseSpec;
    on.tubeAsLines = true;

    const QImage defaultImage = renderImage(off);
    const QImage newImage = renderImage(on);
    const QString prefix = options.context.isEmpty() ? QString() : options.context + QStringLiteral(": ");

    if (defaultImage.size() != newImage.size())
        return prefix + QStringLiteral("image sizes differ");

    const int width = newImage.width();
    const int height = newImage.height();

    const QVector< uchar > defaultMask = nonBackgroundMask(defaultImage);
    const QVector< uchar > newMask = nonBackgroundMask(newImage);

    int newPixels = 0;
    for (int i = 0; i < newMask.size(); i++)
        newPixels += newMask[ i ];
    if (newPixels == 0 && (on.brush.style() != Qt::NoBrush || on.pen.style() != Qt::NoPen))
        return prefix + QStringLiteral("new path painted nothing");

    if (options.checkBounds) {
        const double left = on.canvasRect.left() * on.dpr;
        const double right = on.canvasRect.right() * on.dpr;
        const double top = on.canvasRect.top() * on.dpr;
        const double bottom = on.canvasRect.bottom() * on.dpr;

        double margin = 2.0;
        if (on.pen.style() != Qt::NoPen)
            margin += QwtPainter::effectivePenWidth(on.pen) * on.dpr * 1.5;

        const double minX = std::floor(left - margin - 0.5);
        const double maxX = std::ceil(right + margin + 0.5);
        const double minY = std::floor(top - margin - 0.5);
        const double maxY = std::ceil(bottom + margin + 0.5);

        const QImage conv = newImage.convertToFormat(QImage::Format_ARGB32);
        for (int y = 0; y < height; y++) {
            const QRgb* line = reinterpret_cast< const QRgb* >(conv.constScanLine(y));
            for (int x = 0; x < width; x++) {
                if (!newMask[ y * width + x ])
                    continue;
                if (x < minX || x > maxX || y < minY || y > maxY) {
                    return prefix
                           + QStringLiteral("painted pixel (%1,%2) outside allowed canvas area [%3..%4] x [%5..%6]")
                                 .arg(x)
                                 .arg(y)
                                 .arg(minX)
                                 .arg(maxX)
                                 .arg(minY)
                                 .arg(maxY);
                }
            }
        }
    }

    if (options.checkColors && !on.antialiased) {
        QVector< QRgb > allowed;
        allowed.append(qRgb(255, 255, 255));

        if (on.brush.style() == Qt::SolidPattern) {
            allowed.append(blendedOverWhite(on.brush.color()));
        }

        const bool borderOpaque = on.pen.style() != Qt::NoPen;
        if (borderOpaque) {
            if (on.pen.color().alpha() == 255) {
                allowed.append(on.pen.color().rgb() | 0xff000000u);
            } else {
                const QRgb overWhite = blendOver(on.pen.color(), qRgb(255, 255, 255)) | 0xff000000u;
                allowed.append(overWhite);
                if (on.brush.style() == Qt::SolidPattern)
                    allowed.append(blendOver(on.pen.color(), blendedOverWhite(on.brush.color())) | 0xff000000u);
            }
        }

        const QImage conv = newImage.convertToFormat(QImage::Format_ARGB32);
        int unexpected = 0;
        QString firstUnexpected;
        for (int y = 0; y < height; y++) {
            const QRgb* line = reinterpret_cast< const QRgb* >(conv.constScanLine(y));
            for (int x = 0; x < width; x++) {
                const QRgb pixel = line[ x ];
                bool ok = false;
                for (const QRgb color : allowed) {
                    if (colorDistance(pixel, color) <= 1) {
                        ok = true;
                        break;
                    }
                }
                if (!ok) {
                    if (unexpected == 0) {
                        firstUnexpected = QStringLiteral("(%1,%2)=#%3 expected one of %4")
                                              .arg(x)
                                              .arg(y)
                                              .arg(pixel, 8, 16, QLatin1Char('0'))
                                              .arg(allowed.size());
                    }
                    unexpected++;
                }
            }
        }
        if (unexpected > 0)
            return prefix
                   + QStringLiteral("%1 pixels with unexpected color, first %2")
                         .arg(unexpected)
                         .arg(firstUnexpected);
    }

    if (options.checkMissing) {
        int missing = 0;
        QString firstMissing;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (!defaultMask[ y * width + x ])
                    continue;

                bool interior = true;
                for (int dy = -options.erodeRadius; dy <= options.erodeRadius && interior; dy++) {
                    for (int dx = -options.erodeRadius; dx <= options.erodeRadius; dx++) {
                        const int px = x + dx;
                        const int py = y + dy;
                        if (px < 0 || px >= width || py < 0 || py >= height || !defaultMask[ py * width + px ]) {
                            interior = false;
                            break;
                        }
                    }
                }
                if (!interior)
                    continue;

                if (!newMask[ y * width + x ]) {
                    if (missing == 0)
                        firstMissing = QStringLiteral("(%1,%2)").arg(x).arg(y);
                    missing++;
                }
            }
        }
        if (missing > 0)
            return prefix + QStringLiteral("%1 default interior pixels are not painted by the line renderer, first %2")
                                .arg(missing)
                                .arg(firstMissing);
    }

    if (options.checkCoverage) {
        const int radius = (options.dilateRadius >= 0)
                               ? options.dilateRadius
                               : (3 + static_cast< int >(std::ceil(2.0 * on.dpr)));

        int extra = 0;
        QString firstExtra;
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                if (!newMask[ y * width + x ])
                    continue;
                if (!hasMaskNear(defaultMask, width, height, x, y, radius)) {
                    if (extra == 0)
                        firstExtra = QStringLiteral("(%1,%2)").arg(x).arg(y);
                    extra++;
                }
            }
        }
        if (extra > 0)
            return prefix + QStringLiteral("%1 painted pixels are not near the default rendering, first %2")
                                .arg(extra)
                                .arg(firstExtra);
    }

    if (options.checkBorder && !on.antialiased && on.pen.style() != Qt::NoPen && on.pen.color().alpha() == 255) {
        const QString borderError = verifyBorderContinuity(on, newImage);
        if (!borderError.isEmpty())
            return prefix + borderError;
    }

    return QString();
}

// ---------------------------------------------------------------------------
// Deterministic sample generators
// ---------------------------------------------------------------------------

inline QVector< QwtIntervalSample > makeBandSamples(int count, double x0, double x1, bool descending = false)
{
    QVector< QwtIntervalSample > samples;
    samples.reserve(count);
    for (int i = 0; i < count; i++) {
        const double t = (count > 1) ? double(i) / double(count - 1) : 0.0;
        const double x = x0 + (x1 - x0) * t;
        const double y = 5.0 + 1.5 * std::sin(x * 1.7) + 0.3 * std::sin(x * 9.0);
        const double half = 0.5 + 0.3 * std::sin(x * 3.1 + 0.4);
        samples.append(QwtIntervalSample(x, y - half, y + half));
    }
    if (descending)
        std::reverse(samples.begin(), samples.end());
    return samples;
}

inline QVector< QwtIntervalSample > makeLinearBandSamples(int count,
                                                          double x0,
                                                          double x1,
                                                          double base,
                                                          double slope,
                                                          double half,
                                                          bool descending = false)
{
    QVector< QwtIntervalSample > samples;
    samples.reserve(count);
    for (int i = 0; i < count; i++) {
        const double t = (count > 1) ? double(i) / double(count - 1) : 0.0;
        const double x = x0 + (x1 - x0) * t;
        const double y = base + slope * x;
        samples.append(QwtIntervalSample(x, y - half, y + half));
    }
    if (descending)
        std::reverse(samples.begin(), samples.end());
    return samples;
}

inline QVector< QwtIntervalSample > makeDenseBandSamples(int count, double x0, double x1)
{
    QVector< QwtIntervalSample > samples;
    samples.reserve(count);
    for (int i = 0; i < count; i++) {
        const double t = (count > 1) ? double(i) / double(count - 1) : 0.0;
        const double x = x0 + (x1 - x0) * t;
        const double y = 5.0 + 1.5 * std::sin(x * 2.3) + 0.5 * std::sin(i * 0.11);
        const double half = 0.5 + 0.35 * std::sin(i * 0.17);
        samples.append(QwtIntervalSample(x, y - half, y + half));
    }
    return samples;
}

inline QVector< QwtIntervalSample > makeBenchmarkSamples(int count)
{
    QVector< QwtIntervalSample > samples;
    samples.reserve(count);
    const double denom = (count > 1) ? double(count - 1) : 1.0;
    for (int i = 0; i < count; i++) {
        const double t = double(i) / denom;
        const double x = 10.0 * t;
        const double y = 5.0 + 1.5 * std::sin(x * 1.7) + 0.3 * std::sin(x * 23.0);
        const double half = 0.5 + 0.35 * std::sin(x * 3.1 + 0.5) + 0.1 * std::cos(i * 0.37);
        samples.append(QwtIntervalSample(x, y - half, y + half));
    }
    return samples;
}

} // namespace tube_test

#endif
