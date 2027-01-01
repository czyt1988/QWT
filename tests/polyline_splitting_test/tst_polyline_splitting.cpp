/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2026   ChenZongYan <czy.t@163.com>
 *
 * Tests for raster polyline splitting in QwtPainter::drawPolyline() (Q63-03).
 *
 * Qwt 6.3 splits a polyline into chunks of at most 6 segments (7 points)
 * whenever polylineSplitting() is enabled and the paint engine is a raster
 * engine. The old condition (pointCount > 3 and either a thick pen or
 * qwtIsRasterPaintEngineBuggy()) is gone:
 *
 *  - command layout: the chunks, their overlap at the shared vertices and the
 *    boundary point counts (N = 0, 1, 2, 3, 6, 7, 8, 12, 13, 14) are checked
 *    with a recording paint engine; disabling the property restores a single
 *    QPainter::drawPolyline() call;
 *  - SVG and PDF paint engines are not split;
 *  - real QImage regression: 1px, thick, translucent, antialiased, round/miter
 *    joins and device pixel ratio 2;
 *  - long polyline benchmark for 100k and 1M points (informational only, see
 *    BENCHMARK.md for recorded numbers).
 *****************************************************************************/

#include <QColor>
#include <QElapsedTimer>
#include <QImage>
#include <QPaintDevice>
#include <QPaintEngine>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPolygon>
#include <QPolygonF>
#include <QRect>
#include <QSysInfo>
#include <QTest>
#include <QVector>

#include <algorithm>
#include <cmath>
#include <limits>

#include <qwt_painter.h>

namespace
{
constexpr qreal PI = 3.14159265358979323846;

/*
    Restores the global QwtPainter::polylineSplitting() state, even when a
    QVERIFY() fails and the test function returns early.
 */
class SplittingGuard
{
public:
    explicit SplittingGuard(bool enabled) : m_previous(QwtPainter::polylineSplitting())
    {
        QwtPainter::setPolylineSplitting(enabled);
    }

    ~SplittingGuard()
    {
        QwtPainter::setPolylineSplitting(m_previous);
    }

private:
    const bool m_previous;
};

/*
    Paint engine recording the primitive commands QPainter emits. The engine
    claims all features, so QPainter passes polylines through as
    drawPolygon(..., PolylineMode) instead of emulating them.
 */
class RecordingEngine : public QPaintEngine
{
public:
    explicit RecordingEngine(QPaintEngine::Type type) : QPaintEngine(QPaintEngine::AllFeatures), m_type(type)
    {
    }

    bool begin(QPaintDevice*) override
    {
        return true;
    }
    bool end() override
    {
        return true;
    }
    void updateState(const QPaintEngineState&) override
    {
    }

    Type type() const override
    {
        return m_type;
    }

    void drawPixmap(const QRectF&, const QPixmap&, const QRectF&) override
    {
    }

    void drawPolygon(const QPointF* points, int count, PolygonDrawMode mode) override
    {
        Q_UNUSED(points);

        if (mode == PolylineMode) {
            polylineSizes.append(count);
            polylinePoints += count;
        } else {
            polygonCalls++;
            polygonPoints += count;
        }
    }

    void drawPath(const QPainterPath& path) override
    {
        pathCalls++;
        pathElements += path.elementCount();
    }

    void drawLines(const QLineF*, int count) override
    {
        lineCalls++;
        lineCount += count;
    }

    void drawLines(const QLine*, int count) override
    {
        lineCalls++;
        lineCount += count;
    }

    void drawPoints(const QPointF*, int count) override
    {
        pointCalls++;
        pointCount += count;
    }

    void drawPoints(const QPoint*, int count) override
    {
        pointCalls++;
        pointCount += count;
    }

    QVector< int > polylineSizes;
    int polylinePoints = 0;
    int polygonCalls   = 0;
    int polygonPoints  = 0;
    int pathCalls      = 0;
    int pathElements   = 0;
    int lineCalls      = 0;
    int lineCount      = 0;
    int pointCalls     = 0;
    int pointCount     = 0;

private:
    const QPaintEngine::Type m_type;
};

class RecordingDevice : public QPaintDevice
{
public:
    explicit RecordingDevice(QPaintEngine::Type type) : m_engine(type)
    {
    }

    QPaintEngine* paintEngine() const override
    {
        return const_cast< RecordingEngine* >(&m_engine);
    }

    int metric(PaintDeviceMetric metric) const override
    {
        switch (metric) {
        case PdmWidth:
            return 800;
        case PdmHeight:
            return 600;
        case PdmDepth:
            return 32;
        case PdmDevicePixelRatio:
            return 1;
        case PdmDevicePixelRatioScaled:
            return 1 * devicePixelRatioFScale();
        case PdmDpiX:
        case PdmDpiY:
            return 96;
        case PdmPhysicalDpiX:
        case PdmPhysicalDpiY:
            return 96;
        default:
            return QPaintDevice::metric(metric);
        }
    }

    const RecordingEngine* engine() const
    {
        return &m_engine;
    }

private:
    mutable RecordingEngine m_engine;
};

struct DrawRecord
{
    QVector< int > polylineSizes;
    int polylinePoints = 0;
    int polygonCalls   = 0;
    int pathCalls      = 0;
    int lineCalls      = 0;
    int pointCalls     = 0;
};

QPolygonF makePolygon(int pointCount)
{
    QPolygonF polygon;
    polygon.reserve(pointCount);

    for (int i = 0; i < pointCount; i++) {
        const qreal t = (pointCount > 1) ? qreal(i) / qreal(pointCount - 1) : 0.0;
        polygon += QPointF(8.0 + 240.0 * t, 64.0 + 40.0 * std::sin(t * 6.0 * PI));
    }

    return polygon;
}

/*
    The deterministic command layout of the splitting loop in
    QwtPainter::drawPolyline(): chunks of 6 segments (7 points), overlapping
    at one vertex. Chunks with less than 2 points are ignored by QPainter, so
    they never reach the paint engine.
 */
QVector< int > expectedRasterChunks(int pointCount)
{
    QVector< int > chunks;

    for (int i = 0; i < pointCount; i += 6) {
        const int chunkSize = qMin(7, pointCount - i);
        if (chunkSize >= 2)
            chunks += chunkSize;
    }

    return chunks;
}

template< typename Polygon >
DrawRecord recordPolyline(const Polygon& polygon, qreal penWidth, bool splitting, QPaintEngine::Type type)
{
    RecordingDevice device(type);

    {
        const SplittingGuard guard(splitting);
        QPainter painter(&device);
        painter.setPen(QPen(Qt::black, penWidth));
        QwtPainter::drawPolyline(&painter, polygon);
    }

    const RecordingEngine* engine = device.engine();

    DrawRecord record;
    record.polylineSizes  = engine->polylineSizes;
    record.polylinePoints = engine->polylinePoints;
    record.polygonCalls   = engine->polygonCalls;
    record.pathCalls      = engine->pathCalls;
    record.lineCalls      = engine->lineCalls;
    record.pointCalls     = engine->pointCalls;
    return record;
}

enum class LineShape
{
    Straight,
    Wave,
    Zigzag
};

QPolygonF makeLine(LineShape shape, int pointCount)
{
    QPolygonF polygon;
    polygon.reserve(pointCount);

    for (int i = 0; i < pointCount; i++) {
        const qreal t = (pointCount > 1) ? qreal(i) / qreal(pointCount - 1) : 0.0;
        const qreal x = 8.0 + 240.0 * t;

        qreal y = 64.0;
        if (shape == LineShape::Wave) {
            y = 64.0 + 40.0 * std::sin(t * 6.0 * PI);
        } else if (shape == LineShape::Zigzag) {
            // a sharp sawtooth with a vertex at every sample
            y = (i % 2 == 0) ? 24.0 : 104.0;
        }

        polygon += QPointF(x, y);
    }

    return polygon;
}

struct RenderSpec
{
    const char* name;
    LineShape shape;
    int pointCount;
    qreal penWidth;
    QColor color;
    Qt::PenCapStyle cap;
    Qt::PenJoinStyle join;
    bool antialiasing;
    qreal devicePixelRatio;
    QColor background;
};

RenderSpec lineSpec(const char* name,
                    LineShape shape,
                    int pointCount,
                    qreal penWidth,
                    const QColor& color,
                    bool antialiasing,
                    qreal devicePixelRatio   = 1.0,
                    const QColor& background = QColor(Qt::white))
{
    return { name,          shape,         pointCount,   penWidth,         color,
             Qt::SquareCap, Qt::BevelJoin, antialiasing, devicePixelRatio, background };
}

RenderSpec styledLineSpec(const char* name,
                          LineShape shape,
                          int pointCount,
                          qreal penWidth,
                          const QColor& color,
                          Qt::PenCapStyle cap,
                          Qt::PenJoinStyle join,
                          bool antialiasing,
                          qreal devicePixelRatio   = 1.0,
                          const QColor& background = QColor(Qt::white))
{
    return { name, shape, pointCount, penWidth, color, cap, join, antialiasing, devicePixelRatio, background };
}

QImage renderImage(const RenderSpec& spec, bool splitting)
{
    QImage image(qRound(256.0 * spec.devicePixelRatio),
                 qRound(128.0 * spec.devicePixelRatio),
                 QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(spec.devicePixelRatio);
    image.fill(spec.background);

    const QPolygonF polygon = makeLine(spec.shape, spec.pointCount);

    {
        const SplittingGuard guard(splitting);
        QPainter painter(&image);
        painter.setRenderHint(QPainter::Antialiasing, spec.antialiasing);
        painter.setPen(QPen(spec.color, spec.penWidth, Qt::SolidLine, spec.cap, spec.join));
        QwtPainter::drawPolyline(&painter, polygon);
    }

    return image;
}

int countPaintedPixels(const QImage& image, const QColor& background)
{
    const QImage argb = image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    const QRgb bg     = background.rgba();

    int count = 0;
    for (int y = 0; y < argb.height(); y++) {
        const QRgb* line = reinterpret_cast< const QRgb* >(argb.constScanLine(y));
        for (int x = 0; x < argb.width(); x++) {
            if (line[ x ] != bg)
                count++;
        }
    }

    return count;
}

struct ImageDiff
{
    int differingPixels    = 0;
    int maxChannelDelta    = 0;
    int splitOnlyPainted   = 0;
    int unsplitOnlyPainted = 0;
    QRect bounds;
};

ImageDiff compareImages(const QImage& splitImage, const QImage& unsplitImage, const QColor& background)
{
    const QImage a = splitImage.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    const QImage b = unsplitImage.convertToFormat(QImage::Format_ARGB32_Premultiplied);

    ImageDiff diff;
    const QRgb bg = background.rgba();

    for (int y = 0; y < a.height(); y++) {
        const QRgb* aLine = reinterpret_cast< const QRgb* >(a.constScanLine(y));
        const QRgb* bLine = reinterpret_cast< const QRgb* >(b.constScanLine(y));

        for (int x = 0; x < a.width(); x++) {
            const QRgb pa = aLine[ x ];
            const QRgb pb = bLine[ x ];

            if (pa == pb)
                continue;

            diff.differingPixels++;
            diff.bounds |= QRect(x, y, 1, 1);

            const int deltas[ 4 ] = { qAbs(qRed(pa) - qRed(pb)),
                                      qAbs(qGreen(pa) - qGreen(pb)),
                                      qAbs(qBlue(pa) - qBlue(pb)),
                                      qAbs(qAlpha(pa) - qAlpha(pb)) };
            for (int delta : deltas)
                diff.maxChannelDelta = qMax(diff.maxChannelDelta, delta);

            const bool aPainted = (pa != bg);
            const bool bPainted = (pb != bg);
            if (aPainted && !bPainted)
                diff.splitOnlyPainted++;
            else if (!aPainted && bPainted)
                diff.unsplitOnlyPainted++;
        }
    }

    return diff;
}

qreal pointToSegmentDistance(const QPointF& point, const QPointF& a, const QPointF& b)
{
    const QPointF ab          = b - a;
    const qreal lengthSquared = ab.x() * ab.x() + ab.y() * ab.y();

    qreal t = 0.0;
    if (lengthSquared > 0.0) {
        const QPointF ap = point - a;
        t                = qBound(0.0, (ap.x() * ab.x() + ap.y() * ab.y()) / lengthSquared, 1.0);
    }

    const QPointF nearest = a + ab * t;
    return std::hypot(point.x() - nearest.x(), point.y() - nearest.y());
}

/*
    Where do the pixels that differ between splitting on and off live?

    maxJoinDistance: distance to the nearest vertex shared by two chunks
                     ( vertex indices 6, 12, 18, ... ).
    maxLineDistance: distance to the polyline itself.

    Distances are measured in device pixels.
 */
struct DifferenceGeometry
{
    qreal maxJoinDistance = 0.0;
    qreal maxLineDistance = 0.0;
};

DifferenceGeometry
analyzeDifferenceGeometry(const QImage& splitImage, const QImage& unsplitImage, const QPolygonF& polygon, qreal dpr)
{
    const QImage a = splitImage.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    const QImage b = unsplitImage.convertToFormat(QImage::Format_ARGB32_Premultiplied);

    QVector< QPointF > joins;
    for (int i = 6; i < polygon.size(); i += 6)
        joins += QPointF(polygon.at(i).x() * dpr, polygon.at(i).y() * dpr);

    QVector< QPointF > points;
    points.reserve(polygon.size());
    for (const QPointF& point : polygon)
        points += QPointF(point.x() * dpr, point.y() * dpr);

    const qreal INF = std::numeric_limits< qreal >::infinity();

    DifferenceGeometry geometry;
    bool any = false;

    for (int y = 0; y < a.height(); y++) {
        const QRgb* aLine = reinterpret_cast< const QRgb* >(a.constScanLine(y));
        const QRgb* bLine = reinterpret_cast< const QRgb* >(b.constScanLine(y));

        for (int x = 0; x < a.width(); x++) {
            if (aLine[ x ] == bLine[ x ])
                continue;

            any = true;
            const QPointF pixel(x + 0.5, y + 0.5);

            qreal joinDistance = INF;
            for (const QPointF& join : joins)
                joinDistance = qMin(joinDistance, std::hypot(pixel.x() - join.x(), pixel.y() - join.y()));

            qreal lineDistance = INF;
            for (int i = 1; i < points.size(); i++)
                lineDistance = qMin(lineDistance, pointToSegmentDistance(pixel, points.at(i - 1), points.at(i)));

            geometry.maxJoinDistance = qMax(geometry.maxJoinDistance, joinDistance);
            geometry.maxLineDistance = qMax(geometry.maxLineDistance, lineDistance);
        }
    }

    if (!any)
        return DifferenceGeometry();

    return geometry;
}

QPolygonF makeBenchmarkPolygon(int pointCount, int width, int height)
{
    QPolygonF polygon;
    polygon.reserve(pointCount);

    for (int i = 0; i < pointCount; i++) {
        const qreal t = qreal(i) / qreal(pointCount - 1);
        const qreal x = 20.0 + qreal(width - 40) * t;
        const qreal y = qreal(height) * 0.5 + qreal(height) * 0.32 * std::sin(t * 40.0 * PI)
                        + qreal(height) * 0.06 * std::sin(t * 400.0 * PI);
        polygon += QPointF(x, y);
    }

    return polygon;
}
}  // namespace

class TestPolylineSplitting : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();
    void cleanupTestCase();

    void rasterCommandLayout_data();
    void rasterCommandLayout();
    void rasterChunkBoundaries_data();
    void rasterChunkBoundaries();
    void integerPolylineOverloadsSplit();

    void vectorEnginesIgnoreSplitting_data();
    void vectorEnginesIgnoreSplitting();

    void singleChunkImagesIdentical();
    void smoothLineImageRegression();
    void sharpZigzagImageRegression();

    void benchmarkLongPolylines();
};

void TestPolylineSplitting::initTestCase()
{
    QwtPainter::setPolylineSplitting(true);
    QVERIFY(QwtPainter::polylineSplitting());

    // The real image regression relies on QImage using the raster engine.
    QImage image(16, 16, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);
    {
        QPainter painter(&image);
        QVERIFY(painter.paintEngine() != nullptr);
        QVERIFY(painter.paintEngine()->type() == QPaintEngine::Raster);
    }

    qInfo().noquote() << QString("Qt %1, %2, CPU %3")
                             .arg(qVersion())
                             .arg(QSysInfo::prettyProductName())
                             .arg(QSysInfo::currentCpuArchitecture());
}

void TestPolylineSplitting::cleanupTestCase()
{
    // Every test uses SplittingGuard, the default must be restored.
    QVERIFY(QwtPainter::polylineSplitting());
}

void TestPolylineSplitting::rasterCommandLayout_data()
{
    QTest::addColumn< int >("pointCount");
    QTest::addColumn< qreal >("penWidth");
    QTest::addColumn< bool >("splitting");
    QTest::addColumn< QVector< int > >("expectedChunks");

    // 1px polylines are split as well, independent of the pen width.
    for (int n : { 4, 8, 20, 100 }) {
        QTest::addRow("1px_n%d_on", n) << n << 1.0 << true << expectedRasterChunks(n);
        QTest::addRow("1px_n%d_off", n) << n << 1.0 << false << QVector< int > { n };
    }

    // Thick polylines used to be the only ones split.
    for (int n : { 8, 20, 100 }) {
        QTest::addRow("3px_n%d_on", n) << n << 3.0 << true << expectedRasterChunks(n);
        QTest::addRow("3px_n%d_off", n) << n << 3.0 << false << QVector< int > { n };
    }
}

void TestPolylineSplitting::rasterCommandLayout()
{
    QFETCH(int, pointCount);
    QFETCH(qreal, penWidth);
    QFETCH(bool, splitting);
    QFETCH(QVector< int >, expectedChunks);

    const QPolygonF polygon = makePolygon(pointCount);
    const DrawRecord record = recordPolyline(polygon, penWidth, splitting, QPaintEngine::Raster);

    QCOMPARE(record.polylineSizes, expectedChunks);
    QCOMPARE(record.polygonCalls, 0);
    QCOMPARE(record.pathCalls, 0);
    QCOMPARE(record.lineCalls, 0);
    QCOMPARE(record.pointCalls, 0);

    int totalPoints = 0;
    for (int chunk : record.polylineSizes)
        totalPoints += chunk;
    QCOMPARE(record.polylinePoints, totalPoints);

    if (splitting) {
        for (int chunk : record.polylineSizes)
            QVERIFY2(chunk <= 7, "A chunk must not exceed splitSize + 1 points");
    } else {
        // Off means one single QPainter::drawPolyline() call with all points.
        QCOMPARE(record.polylineSizes.size(), 1);
        QCOMPARE(record.polylinePoints, pointCount);
    }
}

void TestPolylineSplitting::rasterChunkBoundaries_data()
{
    QTest::addColumn< int >("pointCount");
    QTest::addColumn< bool >("splitting");
    QTest::addColumn< QVector< int > >("expectedChunks");

    // Boundary cases of the splitting loop ( splitSize = 6 ):
    // N=2/3/7 fit into a single chunk, N=8 starts the second chunk.
    QTest::addRow("n0_on") << 0 << true << QVector< int > {};
    QTest::addRow("n1_on") << 1 << true << QVector< int > {};
    QTest::addRow("n2_on") << 2 << true << QVector< int > { 2 };
    QTest::addRow("n3_on") << 3 << true << QVector< int > { 3 };
    QTest::addRow("n6_on") << 6 << true << QVector< int > { 6 };
    QTest::addRow("n7_on") << 7 << true << QVector< int > { 7 };
    QTest::addRow("n8_on") << 8 << true << QVector< int > { 7, 2 };
    QTest::addRow("n12_on") << 12 << true << QVector< int > { 7, 6 };
    // The trailing chunk of N=13 contains a single point and is ignored by QPainter.
    QTest::addRow("n13_on") << 13 << true << QVector< int > { 7, 7 };
    QTest::addRow("n14_on") << 14 << true << QVector< int > { 7, 7, 2 };

    QTest::addRow("n0_off") << 0 << false << QVector< int > {};
    QTest::addRow("n1_off") << 1 << false << QVector< int > {};
    QTest::addRow("n2_off") << 2 << false << QVector< int > { 2 };
    QTest::addRow("n3_off") << 3 << false << QVector< int > { 3 };
    QTest::addRow("n7_off") << 7 << false << QVector< int > { 7 };
    QTest::addRow("n8_off") << 8 << false << QVector< int > { 8 };
    QTest::addRow("n13_off") << 13 << false << QVector< int > { 13 };
}

void TestPolylineSplitting::rasterChunkBoundaries()
{
    QFETCH(int, pointCount);
    QFETCH(bool, splitting);
    QFETCH(QVector< int >, expectedChunks);

    const QPolygonF polygon = makePolygon(pointCount);
    const DrawRecord record = recordPolyline(polygon, 1.0, splitting, QPaintEngine::Raster);

    QCOMPARE(record.polylineSizes, expectedChunks);
    QCOMPARE(record.polygonCalls, 0);
    QCOMPARE(record.pathCalls, 0);
    QCOMPARE(record.lineCalls, 0);
    QCOMPARE(record.pointCalls, 0);
}

void TestPolylineSplitting::integerPolylineOverloadsSplit()
{
    const int pointCount = 20;
    QPolygon polygon;
    for (int i = 0; i < pointCount; i++)
        polygon += QPoint(i * 10, (i % 3) * 10);

    const QVector< int > expected = expectedRasterChunks(pointCount);
    int expectedPoints            = 0;
    for (int n : expected)
        expectedPoints += n;

    const DrawRecord split = recordPolyline(polygon, 1.0, true, QPaintEngine::Raster);
    QCOMPARE(split.polylineSizes, expected);
    QCOMPARE(split.polylinePoints, expectedPoints);
    QCOMPARE(split.polygonCalls, 0);
    QCOMPARE(split.pathCalls, 0);
    QCOMPARE(split.lineCalls, 0);
    QCOMPARE(split.pointCalls, 0);

    const DrawRecord unsplit = recordPolyline(polygon, 1.0, false, QPaintEngine::Raster);
    QCOMPARE(unsplit.polylineSizes, QVector< int > { pointCount });
    QCOMPARE(unsplit.polylinePoints, pointCount);

    const DrawRecord vector = recordPolyline(polygon, 3.0, true, QPaintEngine::SVG);
    QCOMPARE(vector.polylineSizes, QVector< int > { pointCount });
    QCOMPARE(vector.polylinePoints, pointCount);
}

void TestPolylineSplitting::vectorEnginesIgnoreSplitting_data()
{
    QTest::addColumn< int >("engineType");
    QTest::addColumn< int >("pointCount");
    QTest::addColumn< qreal >("penWidth");
    QTest::addColumn< bool >("splitting");

    for (int engineType : { int(QPaintEngine::SVG), int(QPaintEngine::Pdf) }) {
        const char* engineName = (engineType == int(QPaintEngine::SVG)) ? "svg" : "pdf";

        for (int n : { 0, 1, 2, 3, 7, 8, 13, 20, 100 }) {
            for (qreal width : { 1.0, 3.0 }) {
                for (bool splitting : { true, false }) {
                    QTest::addRow("%s_n%d_w%d_%s", engineName, n, int(width), splitting ? "on" : "off")
                        << engineType << n << width << splitting;
                }
            }
        }
    }
}

void TestPolylineSplitting::vectorEnginesIgnoreSplitting()
{
    QFETCH(int, engineType);
    QFETCH(int, pointCount);
    QFETCH(qreal, penWidth);
    QFETCH(bool, splitting);

    const QPaintEngine::Type type = static_cast< QPaintEngine::Type >(engineType);
    const QPolygonF polygon       = makePolygon(pointCount);
    const DrawRecord record       = recordPolyline(polygon, penWidth, splitting, type);

    QVector< int > expected;
    if (pointCount >= 2)
        expected += pointCount;

    QCOMPARE(record.polylineSizes, expected);
    QCOMPARE(record.polylinePoints, pointCount >= 2 ? pointCount : 0);
    QCOMPARE(record.polygonCalls, 0);
    QCOMPARE(record.pathCalls, 0);
    QCOMPARE(record.lineCalls, 0);
    QCOMPARE(record.pointCalls, 0);
}

/*
    N <= 7 produces at most one chunk, so splitting on and off must issue the
    exact same QPainter command and therefore render identical images.
    N <= 1 does not paint at all.
 */
void TestPolylineSplitting::singleChunkImagesIdentical()
{
    for (LineShape shape : { LineShape::Wave, LineShape::Zigzag }) {
        for (int pointCount : { 0, 1, 2, 3, 6, 7 }) {
            for (qreal penWidth : { 1.0, 3.0 }) {
                for (bool antialiasing : { false, true }) {
                    for (qreal dpr : { 1.0, 2.0 }) {
                        const RenderSpec spec =
                            lineSpec("", shape, pointCount, penWidth, QColor(0, 0, 255, 128), antialiasing, dpr);

                        const QImage split   = renderImage(spec, true);
                        const QImage unsplit = renderImage(spec, false);

                        const QString what =
                            QStringLiteral("shape=%1 n=%2 w=%3 aa=%4 dpr=%5")
                                .arg(shape == LineShape::Wave ? QStringLiteral("wave") : QStringLiteral("zigzag"))
                                .arg(pointCount)
                                .arg(penWidth)
                                .arg(antialiasing)
                                .arg(dpr);

                        const QString sizeMessage = QStringLiteral("image size differs: ") + what;

                        QVERIFY2(split == unsplit, qPrintable(QStringLiteral("single-chunk image differs: ") + what));
                        QVERIFY2(split.size() == unsplit.size(), qPrintable(sizeMessage));
                        QCOMPARE(split.devicePixelRatio(), dpr);

                        const int painted = countPaintedPixels(split, spec.background);
                        if (pointCount <= 1)
                            QVERIFY2(painted == 0, qPrintable(QStringLiteral("N <= 1 must not paint: ") + what));
                        else
                            QVERIFY2(painted > 0, qPrintable(QStringLiteral("N >= 2 must paint: ") + what));
                    }
                }
            }
        }
    }
}

/*
    Smooth wave/straight polylines: splitting may only change pixels around
    the chunk joins ( vertices 6, 12, 18, ... ) and must not remove painted
    pixels when antialiasing is off.
 */
void TestPolylineSplitting::smoothLineImageRegression()
{
    const QColor translucent(0, 0, 255, 128);

    const QVector< RenderSpec > specs = {
        lineSpec("1px_noaa_opaque", LineShape::Wave, 300, 1.0, QColor(Qt::black), false),
        lineSpec("1px_noaa_alpha", LineShape::Wave, 300, 1.0, translucent, false),
        lineSpec("1px_aa_alpha", LineShape::Wave, 300, 1.0, translucent, true),
        lineSpec("1px_noaa_alpha_dpr2", LineShape::Wave, 300, 1.0, translucent, false, 2.0),
        lineSpec("1px_aa_alpha_dpr2", LineShape::Wave, 300, 1.0, translucent, true, 2.0),
        lineSpec("1px_noaa_alpha_transparent", LineShape::Wave, 300, 1.0, translucent, false, 1.0, Qt::transparent),
        lineSpec("3px_noaa_opaque", LineShape::Wave, 300, 3.0, QColor(Qt::black), false),
        lineSpec("3px_noaa_alpha", LineShape::Wave, 300, 3.0, translucent, false),
        lineSpec("3px_aa_alpha", LineShape::Wave, 300, 3.0, translucent, true),
        styledLineSpec("3px_aa_miter", LineShape::Wave, 300, 3.0, translucent, Qt::SquareCap, Qt::MiterJoin, true),
        styledLineSpec("3px_noaa_round", LineShape::Wave, 300, 3.0, translucent, Qt::RoundCap, Qt::RoundJoin, false),
        lineSpec("3px_aa_alpha_dpr2", LineShape::Wave, 300, 3.0, translucent, true, 2.0),
        lineSpec("7px_noaa_alpha", LineShape::Wave, 300, 7.0, translucent, false),
        lineSpec("7px_aa_alpha", LineShape::Wave, 300, 7.0, translucent, true),
        lineSpec("straight_1px_noaa_alpha", LineShape::Straight, 300, 1.0, translucent, false),
        lineSpec("straight_3px_aa_alpha", LineShape::Straight, 300, 3.0, translucent, true),
    };

    for (const RenderSpec& spec : specs) {
        const QImage split   = renderImage(spec, true);
        const QImage unsplit = renderImage(spec, false);

        QVERIFY2(split.size() == unsplit.size(), spec.name);
        QCOMPARE(split.devicePixelRatio(), spec.devicePixelRatio);
        QCOMPARE(unsplit.devicePixelRatio(), spec.devicePixelRatio);

        const QPolygonF polygon           = makeLine(spec.shape, spec.pointCount);
        const ImageDiff diff              = compareImages(split, unsplit, spec.background);
        const DifferenceGeometry geometry = analyzeDifferenceGeometry(split, unsplit, polygon, spec.devicePixelRatio);

        // A join of a pen extends about penWidth/2 from the vertex; square or
        // miter caps and the antialiasing fringe add a few more pixels.
        // penWidth + 5 logical pixels is a concrete bound that is deliberately
        // generous for the Qt versions and pen styles below.
        const qreal joinRadius = (spec.penWidth + 5.0) * spec.devicePixelRatio;

        // Translucent pens always change at their overlapping joins; thick
        // opaque pens add square cap pixels at the chunk boundaries. A plain
        // 1px opaque line only changes where splitting fixes join holes, which
        // is recorded below but not required to be visible on every Qt build.
        const bool translucent       = (spec.color.alpha() < 255);
        const bool requireDifference = translucent || (spec.penWidth > 1.0);

        if (requireDifference) {
            QVERIFY2(diff.differingPixels > 0,
                     qPrintable(QStringLiteral("%1: splitting did not change any pixel").arg(spec.name)));
        }

        if (diff.differingPixels > 0) {
            QVERIFY2(
                geometry.maxJoinDistance <= joinRadius,
                qPrintable(QStringLiteral(
                               "%1: a differing pixel is %2 device px away from the nearest chunk join (allowed %3)")
                               .arg(spec.name)
                               .arg(geometry.maxJoinDistance, 0, 'f', 2)
                               .arg(joinRadius, 0, 'f', 2)));
        }

        if (!spec.antialiasing) {
            const QString removed =
                QStringLiteral("%1: splitting removed %2 painted pixel(s)").arg(spec.name).arg(diff.unsplitOnlyPainted);
            QVERIFY2(diff.unsplitOnlyPainted == 0, qPrintable(removed));
        }

        qInfo().noquote() << QString("image %1: differing=%2 maxChannelDelta=%3 maxJoinDistance=%4px "
                                     "(allowed %5px) splitOnlyPainted=%6 unsplitOnlyPainted=%7")
                                 .arg(spec.name)
                                 .arg(diff.differingPixels)
                                 .arg(diff.maxChannelDelta)
                                 .arg(geometry.maxJoinDistance, 0, 'f', 2)
                                 .arg(joinRadius, 0, 'f', 2)
                                 .arg(diff.splitOnlyPainted)
                                 .arg(diff.unsplitOnlyPainted);
    }
}

/*
    Sharp zigzag: adjacent arms of a thick pen overlap along their length, so
    the differences are not confined to the chunk joins. They must still stay
    inside the stroke footprint of the polyline ( no stray geometry ).
 */
void TestPolylineSplitting::sharpZigzagImageRegression()
{
    const QColor translucent(0, 0, 255, 128);

    const QVector< RenderSpec > specs = {
        lineSpec("zigzag_1px_noaa_alpha", LineShape::Zigzag, 60, 1.0, translucent, false),
        lineSpec("zigzag_1px_aa_alpha", LineShape::Zigzag, 60, 1.0, translucent, true),
        lineSpec("zigzag_3px_noaa_alpha", LineShape::Zigzag, 60, 3.0, translucent, false),
        lineSpec("zigzag_3px_aa_alpha", LineShape::Zigzag, 60, 3.0, translucent, true),
        lineSpec("zigzag_1px_noaa_alpha_dpr2", LineShape::Zigzag, 60, 1.0, translucent, false, 2.0),
    };

    for (const RenderSpec& spec : specs) {
        const QImage split   = renderImage(spec, true);
        const QImage unsplit = renderImage(spec, false);

        QVERIFY2(split.size() == unsplit.size(), spec.name);
        QCOMPARE(split.devicePixelRatio(), spec.devicePixelRatio);

        const QPolygonF polygon           = makeLine(spec.shape, spec.pointCount);
        const ImageDiff diff              = compareImages(split, unsplit, spec.background);
        const DifferenceGeometry geometry = analyzeDifferenceGeometry(split, unsplit, polygon, spec.devicePixelRatio);

        // A square cap can reach penWidth / sqrt(2) from the centerline; the
        // antialiasing fringe adds at most about one pixel.
        const qreal footprintRadius = (spec.penWidth / std::sqrt(2.0) + 2.5) * spec.devicePixelRatio;

        QVERIFY2(diff.differingPixels > 0,
                 qPrintable(QStringLiteral("%1: splitting did not change any pixel").arg(spec.name)));

        QVERIFY2(geometry.maxLineDistance <= footprintRadius,
                 qPrintable(QStringLiteral("%1: a differing pixel is %2 device px away from the polyline (allowed %3)")
                                .arg(spec.name)
                                .arg(geometry.maxLineDistance, 0, 'f', 2)
                                .arg(footprintRadius, 0, 'f', 2)));

        if (!spec.antialiasing) {
            const QString removed =
                QStringLiteral("%1: splitting removed %2 painted pixel(s)").arg(spec.name).arg(diff.unsplitOnlyPainted);
            QVERIFY2(diff.unsplitOnlyPainted == 0, qPrintable(removed));
        }

        qInfo().noquote() << QString("image %1: differing=%2 maxChannelDelta=%3 maxLineDistance=%4px "
                                     "(allowed %5px) splitOnlyPainted=%6 unsplitOnlyPainted=%7")
                                 .arg(spec.name)
                                 .arg(diff.differingPixels)
                                 .arg(diff.maxChannelDelta)
                                 .arg(geometry.maxLineDistance, 0, 'f', 2)
                                 .arg(footprintRadius, 0, 'f', 2)
                                 .arg(diff.splitOnlyPainted)
                                 .arg(diff.unsplitOnlyPainted);
    }
}

/*
    Long polyline benchmark. Only recorded as QINFO / BENCHMARK.md, timings are
    not asserted: they depend on the machine, Qt version and load.
 */
void TestPolylineSplitting::benchmarkLongPolylines()
{
    const int width  = 1024;
    const int height = 512;

    struct BenchmarkCase
    {
        int pointCount;
        qreal penWidth;
        bool antialiasing;
        bool translucent;
        int runs;
    };

    const QVector< BenchmarkCase > cases = {
        { 100000, 1.0, true, true, 3 },   { 100000, 1.0, false, true, 3 },  { 100000, 3.0, false, true, 3 },
        { 100000, 3.0, true, true, 3 },   { 100000, 7.0, false, true, 3 },  { 1000000, 1.0, true, true, 3 },
        { 1000000, 1.0, false, true, 3 }, { 1000000, 3.0, false, true, 3 },
    };

    for (const BenchmarkCase& c : cases) {
        const QPolygonF polygon = makeBenchmarkPolygon(c.pointCount, width, height);

        QVector< qint64 > onTimes;
        QVector< qint64 > offTimes;
        onTimes.reserve(c.runs);
        offTimes.reserve(c.runs);

        for (int run = 0; run < c.runs; run++) {
            // Alternate which state draws first to reduce order bias.
            const bool onFirst = (run % 2 == 1);

            for (int pass = 0; pass < 2; pass++) {
                const bool splitting = (pass == 0) ? onFirst : !onFirst;

                QImage image(width, height, QImage::Format_ARGB32_Premultiplied);
                image.fill(Qt::white);

                QElapsedTimer timer;
                timer.start();

                {
                    const SplittingGuard guard(splitting);
                    QPainter painter(&image);
                    painter.setRenderHint(QPainter::Antialiasing, c.antialiasing);
                    painter.setPen(QPen(c.translucent ? QColor(0, 0, 255, 128) : QColor(0, 0, 255), c.penWidth));
                    QwtPainter::drawPolyline(&painter, polygon);
                }

                const qint64 elapsed = timer.nsecsElapsed();
                if (splitting)
                    onTimes += elapsed;
                else
                    offTimes += elapsed;

                if (run == 0)
                    QVERIFY2(countPaintedPixels(image, QColor(Qt::white)) > 0, "benchmark image is empty");
            }
        }

        std::sort(onTimes.begin(), onTimes.end());
        std::sort(offTimes.begin(), offTimes.end());

        const qint64 onMin     = onTimes.first();
        const qint64 offMin    = offTimes.first();
        const qint64 onMedian  = onTimes.at(onTimes.size() / 2);
        const qint64 offMedian = offTimes.at(offTimes.size() / 2);
        const qreal ratio      = (offMedian > 0) ? qreal(onMedian) / qreal(offMedian) : 0.0;

        qInfo().noquote()
            << QString(
                   "benchmark N=%1 pen=%2px %3%4: split on median %5 ms (min %6), off median %7 ms (min %8), on/off %9")
                   .arg(c.pointCount)
                   .arg(c.penWidth, 0, 'f', 1)
                   .arg(c.antialiasing ? "AA" : "noAA")
                   .arg(c.translucent ? " alpha" : " opaque")
                   .arg(onMedian / 1.0e6, 0, 'f', 2)
                   .arg(onMin / 1.0e6, 0, 'f', 2)
                   .arg(offMedian / 1.0e6, 0, 'f', 2)
                   .arg(offMin / 1.0e6, 0, 'f', 2)
                   .arg(ratio, 0, 'f', 2);
    }
}

QTEST_MAIN(TestPolylineSplitting)

#include "tst_polyline_splitting.moc"
