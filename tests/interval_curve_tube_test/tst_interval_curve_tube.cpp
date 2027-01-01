/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *
 * Functional tests and benchmark for QwtPlotIntervalCurve::TubeAsLines.
 *****************************************************************************/

#include "baseline_scenes.h"
#include "tube_test_utils.h"

#include <QApplication>
#include <QElapsedTimer>
#include <QImage>
#include <QLinearGradient>
#include <QPair>
#include <QPixmap>
#include <QStringList>
#include <QTest>
#include <QTextStream>
#include <QwtPlot>
#include <qwt_color_cycle.h>
#include <qwt_plot_renderer.h>

#include <algorithm>
#include <cmath>
#include <cstdio>

using namespace tube_test;

namespace
{
CurveSpec bandSpec(bool descending = false, int count = 160)
{
    CurveSpec spec;
    spec.samples = makeBandSamples(count, 0.5, 9.5, descending);
    return spec;
}

QString appendError(const QString& current, const QString& name, const QString& error)
{
    if (error.isEmpty())
        return current;
    const QString entry = QStringLiteral("- %1: %2").arg(name, error);
    return current.isEmpty() ? entry : current + QLatin1Char('\n') + entry;
}

QVector< double > fillDevicePositions(const RecordingResult& result, const CurveSpec& spec)
{
    LineClassification classification;
    classifyExpectedLines(result, spec, classification);

    QVector< double > positions;
    positions.reserve(classification.fill.size());
    for (const RecordedLine& line : classification.fill) {
        const QPointF a = result.deviceTransform.map(line.line.p1());
        const QPointF b = result.deviceTransform.map(line.line.p2());
        positions.append(spec.orientation == Qt::Vertical ? 0.5 * (a.x() + b.x()) : 0.5 * (a.y() + b.y()));
    }
    std::sort(positions.begin(), positions.end());
    return positions;
}

QVector< double > borderDevicePositions(const RecordingResult& result, const CurveSpec& spec, bool xCoordinate)
{
    LineClassification classification;
    classifyExpectedLines(result, spec, classification);

    QVector< double > positions;
    for (const RecordedLine& line : classification.border) {
        const QPointF a = result.deviceTransform.map(line.line.p1());
        const QPointF b = result.deviceTransform.map(line.line.p2());
        positions.append(xCoordinate ? a.x() : a.y());
        positions.append(xCoordinate ? b.x() : b.y());
    }
    return positions;
}

struct BenchmarkMeasurement
{
    int samples = 0;
    bool tubeAsLines = false;
    int frames = 0;
    double minMs = 0.0;
    double medianMs = 0.0;
    double meanMs = 0.0;
    int fillLines = 0;
    int borderLines = 0;
    int polygonCalls = 0;
    int polygonPoints = 0;
    int pixelCount = 0;
    QString error;
};

BenchmarkMeasurement measureBenchmark(int count, bool tubeAsLines)
{
    BenchmarkMeasurement measurement;
    measurement.samples = count;
    measurement.tubeAsLines = tubeAsLines;

    CurveSpec spec;
    spec.samples = makeBenchmarkSamples(count);
    spec.canvasRect = QRectF(0.0, 0.0, 800.0, 600.0);
    spec.logicalSize = QSize(800, 600);
    spec.dpr = 1.0;
    spec.tubeAsLines = tubeAsLines;
    spec.brush = QBrush(QColor(235, 130, 110, 128));
    spec.pen = QPen(QColor(0, 40, 150), 1.0, Qt::SolidLine, Qt::FlatCap);
    spec.clipPolygons = true;

    QwtPlotIntervalCurve curve;
    configureCurve(curve, spec);
    QwtScaleMap xMap, yMap;
    buildScaleMaps(spec, xMap, yMap);

    QImage image(800, 600, QImage::Format_ARGB32_Premultiplied);
    const auto renderFrame = [&]() {
        image.fill(Qt::white);
        QPainter painter(&image);
        painter.setClipRect(spec.canvasRect);
        curve.drawSeries(&painter, xMap, yMap, spec.canvasRect, spec.from, spec.to);
        painter.end();
    };

    renderFrame(); // warm up

    QVector< double > times;
    QElapsedTimer totalTimer;
    totalTimer.start();
    while (times.size() < 5 || (totalTimer.elapsed() < 400 && times.size() < 100)) {
        QElapsedTimer timer;
        timer.start();
        renderFrame();
        times.append(timer.nsecsElapsed() / 1.0e6);
    }

    std::sort(times.begin(), times.end());
    measurement.frames = static_cast< int >(times.size());
    measurement.minMs = times.first();
    measurement.medianMs = times[ times.size() / 2 ];
    double sum = 0.0;
    for (double t : times)
        sum += t;
    measurement.meanMs = sum / times.size();

    const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true, QRect(), QRect(), false);
    measurement.pixelCount = valuePixelCount(spec.canvasRect, spec.dpr);

    if (tubeAsLines) {
        LineClassification classification;
        measurement.error = classifyExpectedLines(recorded, spec, classification);
        measurement.fillLines = classification.fill.size();
        measurement.borderLines = classification.border.size();
        const QString boundError = checkLineUpperBound(recorded, spec);
        if (measurement.error.isEmpty())
            measurement.error = boundError;
    } else {
        measurement.polygonCalls = recorded.polygonCalls;
        measurement.polygonPoints = recorded.polygonPoints;
    }

    return measurement;
}

int runBenchmark()
{
    QwtPainter::setRoundingAlignment(true);

    QTextStream out(stdout);
    out << "QwtTubeAsLines benchmark (Release, vertical orientation, 800x600 QImage, dpr=1, ClipPolygons=on)\n";
    out << "| samples | path | frames | median ms | mean ms | min ms | fill lines | border lines | "
           "polygon calls | polygon vertices | P |\n";
    out << "|---:|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|\n";
    out.flush();

    const int sampleCounts[] = { 10000, 100000, 1000000 };
    for (int i = 0; i < 3; i++) {
        for (int mode = 0; mode < 2; mode++) {
            const bool tubeAsLines = (mode == 1);
            const BenchmarkMeasurement m = measureBenchmark(sampleCounts[ i ], tubeAsLines);
            if (!m.error.isEmpty())
                out << "ERROR: " << m.error << "\n";
            out << "| " << m.samples << " | " << (tubeAsLines ? "TubeAsLines" : "default polygon") << " | " << m.frames
                << " | " << QString::number(m.medianMs, 'f', 3) << " | " << QString::number(m.meanMs, 'f', 3) << " | "
                << QString::number(m.minMs, 'f', 3) << " | " << m.fillLines << " | " << m.borderLines << " | "
                << m.polygonCalls << " | " << m.polygonPoints << " | " << m.pixelCount << " |\n";
            out.flush();
        }
    }
    return 0;
}
} // namespace

class TestIntervalCurveTube : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();
    void testPaintAttributeBitAndDefaults();
    void testDefaultPathProperties();
    void testFallbackMatrix();
    void testFallbackEnginesAndTransforms();
    void testVerticalAscendingDescending();
    void testHorizontalAscendingDescending();
    void testReversedAxes();
    void testDenseSamePixelEnvelope();
    void testDevicePixelBucketing();
    void testOffsetCanvasWithDpr();
    void testTranslatedDeviceTransform();
    void testAlphaAndColorPreservation();
    void testNoPenNoBrushCombinations();
    void testOffscreenClipping();
    void testThickPenAndClipPolygons();
    void testFromToSubset();
    void testConstantValue();
    void testAntialiasedBorder();
    void testFullPlotWithColorCycle();
    void testLineCountBoundStress();
};

void TestIntervalCurveTube::initTestCase()
{
    QwtPainter::setRoundingAlignment(true);
    QCOMPARE(int(QwtPlotIntervalCurve::TubeAsLines), 0x10);
    QCOMPARE(int(QwtPlotIntervalCurve::ClipPolygons), 0x01);
    QCOMPARE(int(QwtPlotIntervalCurve::ClipSymbol), 0x02);
}

void TestIntervalCurveTube::testPaintAttributeBitAndDefaults()
{
    QwtPlotIntervalCurve curve;
    QVERIFY(!curve.testPaintAttribute(QwtPlotIntervalCurve::TubeAsLines));
    QVERIFY(curve.testPaintAttribute(QwtPlotIntervalCurve::ClipPolygons));
    QVERIFY(curve.testPaintAttribute(QwtPlotIntervalCurve::ClipSymbol));

    curve.setPaintAttribute(QwtPlotIntervalCurve::TubeAsLines, true);
    QVERIFY(curve.testPaintAttribute(QwtPlotIntervalCurve::TubeAsLines));
    QVERIFY(curve.testPaintAttribute(QwtPlotIntervalCurve::ClipPolygons));
    QVERIFY(curve.testPaintAttribute(QwtPlotIntervalCurve::ClipSymbol));

    curve.setPaintAttribute(QwtPlotIntervalCurve::TubeAsLines, false);
    QVERIFY(!curve.testPaintAttribute(QwtPlotIntervalCurve::TubeAsLines));
    QVERIFY(curve.testPaintAttribute(QwtPlotIntervalCurve::ClipPolygons));

    // The attributes are independent bits.
    QCOMPARE(int(QwtPlotIntervalCurve::ClipPolygons) & int(QwtPlotIntervalCurve::TubeAsLines), 0);
    QCOMPARE(int(QwtPlotIntervalCurve::ClipSymbol) & int(QwtPlotIntervalCurve::TubeAsLines), 0);
}

void TestIntervalCurveTube::testDefaultPathProperties()
{
    /*
        The default Tube path consists of one fill polygon and two border
        polylines. QwtPainter::polylineSplitting(), enabled by default, splits
        raster polylines into chunks at the QwtPainter layer, so disable it
        while counting the polygon calls belonging to the interval curve.
     */
    struct PolylineSplittingGuard
    {
        explicit PolylineSplittingGuard(bool on)
            : saved(QwtPainter::polylineSplitting())
        {
            QwtPainter::setPolylineSplitting(on);
        }

        ~PolylineSplittingGuard()
        {
            QwtPainter::setPolylineSplitting(saved);
        }

        bool saved;
    };

    const PolylineSplittingGuard splittingGuard(false);

    CurveSpec spec = bandSpec(false, 24);
    spec.clipPolygons = false;
    spec.tubeAsLines = false;

    const RecordingResult result = drawRecorded(spec, QPaintEngine::Raster, true);
    QCOMPARE(result.lineCount, 0);
    QCOMPARE(result.lineCalls, 0);
    QCOMPARE(result.polygonCalls, 3);
    // fill polygon: 2 * N points, two border polylines: N points each
    QCOMPARE(result.polygonPoints, 4 * spec.samples.size());
    QCOMPARE(result.polygons.size(), 3);
    QCOMPARE(result.polygons[ 0 ].mode, QPaintEngine::OddEvenMode);
    QCOMPARE(result.polygons[ 0 ].points.size(), 2 * spec.samples.size());
    QCOMPARE(result.polygons[ 1 ].mode, QPaintEngine::PolylineMode);
    QCOMPARE(result.polygons[ 1 ].points.size(), spec.samples.size());
    QCOMPARE(result.polygons[ 2 ].mode, QPaintEngine::PolylineMode);
    QCOMPARE(result.polygons[ 2 ].points.size(), spec.samples.size());

    // With ClipPolygons the polygon is clipped, but still drawn as polygons.
    spec.clipPolygons = true;
    const RecordingResult clipped = drawRecorded(spec, QPaintEngine::Raster, true);
    QCOMPARE(clipped.lineCount, 0);
    QVERIFY(clipped.polygonCalls >= 2);
}

void TestIntervalCurveTube::testFallbackMatrix()
{
    const CurveSpec base = bandSpec(false, 80);
    QVector< QPair< QString, CurveSpec > > cases;

    const auto add = [&cases](const QString& name, const CurveSpec& spec) {
        cases.append(qMakePair(name, spec));
    };

    {
        CurveSpec s = base;
        s.samples.clear();
        add(QStringLiteral("empty"), s);
    }
    {
        CurveSpec s = base;
        s.samples = QVector< QwtIntervalSample >() << QwtIntervalSample(5.0, 3.0, 7.0);
        add(QStringLiteral("single_sample"), s);
    }
    {
        CurveSpec s = base;
        s.samples[ 10 ].value = qQNaN();
        add(QStringLiteral("nan_value"), s);
    }
    {
        CurveSpec s = base;
        s.samples[ 10 ].interval = QwtInterval(qQNaN(), 5.0);
        add(QStringLiteral("nan_interval_min"), s);
    }
    {
        CurveSpec s = base;
        s.samples[ 10 ].interval = QwtInterval(2.0, qQNaN());
        add(QStringLiteral("nan_interval_max"), s);
    }
    {
        CurveSpec s = base;
        s.samples[ 10 ].interval = QwtInterval(2.0, qInf());
        add(QStringLiteral("inf_interval_max"), s);
    }
    {
        CurveSpec s = base;
        s.samples[ 10 ].value = -qInf();
        add(QStringLiteral("neg_inf_value"), s);
    }
    {
        CurveSpec s = base;
        s.samples[ 20 ].value = s.samples[ 19 ].value - 0.5;
        add(QStringLiteral("non_monotonic_starting_up"), s);
    }
    {
        CurveSpec s = base;
        std::reverse(s.samples.begin(), s.samples.end());
        s.samples[ 20 ].value = s.samples[ 19 ].value + 0.5;
        add(QStringLiteral("non_monotonic_starting_down"), s);
    }
    {
        CurveSpec s = base;
        s.samples[ 30 ].value = s.samples[ 31 ].value;
        s.samples[ 31 ].value = s.samples[ 30 ].value - 0.1;
        add(QStringLiteral("non_monotonic_plateau_break"), s);
    }
    {
        CurveSpec s = base;
        QLinearGradient gradient(0.0, 0.0, 1.0, 1.0);
        gradient.setCoordinateMode(QGradient::ObjectMode);
        gradient.setColorAt(0.0, QColor(255, 0, 0, 160));
        gradient.setColorAt(1.0, QColor(0, 0, 255, 160));
        s.brush = QBrush(gradient);
        add(QStringLiteral("gradient_brush"), s);
    }
    {
        CurveSpec s = base;
        QPixmap texture(4, 4);
        texture.fill(Qt::yellow);
        s.brush = QBrush(texture);
        add(QStringLiteral("texture_brush"), s);
    }
    {
        CurveSpec s = base;
        s.brush = QBrush(Qt::Dense4Pattern);
        add(QStringLiteral("pattern_brush"), s);
    }
    {
        CurveSpec s = base;
        s.pen = QPen(Qt::NoPen);
        s.brush = QBrush(Qt::NoBrush);
        add(QStringLiteral("no_pen_no_brush"), s);
    }
    {
        CurveSpec s = base;
        s.worldTransform = QTransform().translate(160.0, 120.0).rotate(25.0).translate(-160.0, -120.0);
        add(QStringLiteral("rotated_painter"), s);
    }
    {
        CurveSpec s = base;
        s.worldTransform = QTransform::fromScale(1.5, 0.75);
        add(QStringLiteral("nonuniform_scaled_painter"), s);
    }
    {
        CurveSpec s = base;
        s.worldTransform = QTransform::fromScale(0.8, 0.8);
        add(QStringLiteral("uniform_scaled_painter"), s);
    }
    {
        CurveSpec s = base;
        s.samples.clear();
        for (int i = 0; i < 10; i++)
            s.samples.append(QwtIntervalSample(1.0e13 + i, 1.0e13, 1.0e13 + 2.0));
        add(QStringLiteral("huge_finite_coordinates"), s);
    }
    {
        CurveSpec s = base;
        s.samples = QVector< QwtIntervalSample >() << QwtIntervalSample(1.0e308, 2.0, 3.0)
                                                    << QwtIntervalSample(1.0e308, 4.0, 5.0);
        add(QStringLiteral("mapped_overflow"), s);
    }
    {
        CurveSpec s = base;
        s.from = 10;
        s.to = 10;
        add(QStringLiteral("single_sample_subset"), s);
    }
    {
        CurveSpec s = base;
        s.from = 10;
        s.to = 12;
        s.samples[ 11 ].value = s.samples[ 10 ].value - 0.25;
        add(QStringLiteral("non_monotonic_subset"), s);
    }
    {
        CurveSpec s = base;
        s.from = 9;
        s.to = 12;
        s.samples[ 10 ].value = qQNaN();
        add(QStringLiteral("nan_inside_subset"), s);
    }

    QString failures;
    for (const auto& item : cases) {
        const QString error = verifyFallbackImage(item.second);
        failures = appendError(failures, item.first, error);
    }
    QVERIFY2(failures.isEmpty(), qPrintable(failures));
}

void TestIntervalCurveTube::testFallbackEnginesAndTransforms()
{
    const CurveSpec base = bandSpec(false, 80);
    QString failures;

    // Vector paint engines are never pixel aligned and must use the polygon path.
    failures = appendError(failures, QStringLiteral("SVG engine"), verifyFallbackOnEngine(base, QPaintEngine::SVG));
    failures = appendError(failures, QStringLiteral("PDF engine"), verifyFallbackOnEngine(base, QPaintEngine::Pdf));

    // Global rounding alignment off.
    {
        QwtPainter::setRoundingAlignment(false);
        const QString error = verifyFallbackImage(base);
        QwtPainter::setRoundingAlignment(true);
        failures = appendError(failures, QStringLiteral("roundingAlignment(false)"), error);
    }

    // View/window transforms scale the device transform beyond the device
    // pixel ratio, so both non-uniform and uniform view scaling fall back.
    {
        CurveSpec off = base;
        off.tubeAsLines = false;
        CurveSpec on = base;
        on.tubeAsLines = true;

        const QRect viewport(0, 0, 320, 240);
        const QRect nonUniformWindow(0, 0, 160, 240);
        const QImage imageOff = renderImageWithViewTransform(off, viewport, nonUniformWindow);
        const QImage imageOn = renderImageWithViewTransform(on, viewport, nonUniformWindow);
        if (!imagesEqual(imageOff, imageOn)) {
            failures = appendError(failures, QStringLiteral("non-uniform view transform"),
                                   QStringLiteral("images differ"));
        }
        const RecordingResult recOff = drawRecorded(off, QPaintEngine::Raster, false, viewport, nonUniformWindow);
        const RecordingResult recOn = drawRecorded(on, QPaintEngine::Raster, false, viewport, nonUniformWindow);
        if (recOn.lineCount != 0 || recOn.polygonCalls != recOff.polygonCalls)
            failures = appendError(failures, QStringLiteral("non-uniform view transform"),
                                   QStringLiteral("unexpected draw calls on=%1 off=%2 lines=%3")
                                       .arg(recOn.polygonCalls)
                                       .arg(recOff.polygonCalls)
                                       .arg(recOn.lineCount));

        const QRect uniformWindow(0, 0, 160, 120);
        const QImage uniformOff = renderImageWithViewTransform(off, viewport, uniformWindow);
        const QImage uniformOn = renderImageWithViewTransform(on, viewport, uniformWindow);
        if (!imagesEqual(uniformOff, uniformOn))
            failures = appendError(failures, QStringLiteral("uniform view transform"), QStringLiteral("images differ"));
        const RecordingResult urecOn = drawRecorded(on, QPaintEngine::Raster, false, viewport, uniformWindow);
        if (urecOn.lineCount != 0)
            failures = appendError(failures, QStringLiteral("uniform view transform"),
                                   QStringLiteral("emitted %1 direct lines").arg(urecOn.lineCount));
    }

    QVERIFY2(failures.isEmpty(), qPrintable(failures));
}

void TestIntervalCurveTube::testVerticalAscendingDescending()
{
    for (int descending = 0; descending < 2; descending++) {
        CurveSpec spec = bandSpec(descending != 0, 160);
        spec.tubeAsLines = true;

        const QString context =
            descending ? QStringLiteral("vertical descending") : QStringLiteral("vertical ascending");
        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(context + QStringLiteral(": ") + pathError));
        QCOMPARE(stats.pixelCount, 320);
        // Device columns 16..304 are covered, including interpolated gaps.
        QCOMPARE(stats.fill, 289);
        QVERIFY(stats.border > 0);
        QVERIFY(stats.border <= 4 * stats.pixelCount + 2);

        const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true);
        const QVector< double > positions = fillDevicePositions(recorded, spec);
        QCOMPARE(positions.size(), 289);
        QVERIFY(qAbs(positions.first() - 16.0) < 0.01);
        QVERIFY(qAbs(positions.last() - 304.0) < 0.01);
        for (int i = 1; i < positions.size(); i++)
            QVERIFY(positions[ i ] > positions[ i - 1 ]);

        VerificationOptions options;
        options.context = context;
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }
}

void TestIntervalCurveTube::testHorizontalAscendingDescending()
{
    for (int descending = 0; descending < 2; descending++) {
        CurveSpec spec = bandSpec(descending != 0, 160);
        spec.orientation = Qt::Horizontal;
        spec.tubeAsLines = true;

        const QString context =
            descending ? QStringLiteral("horizontal descending") : QStringLiteral("horizontal ascending");
        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(context + QStringLiteral(": ") + pathError));
        QCOMPARE(stats.pixelCount, 240);
        // Data values 0.5..9.5 map to device rows 228..12.
        QCOMPARE(stats.fill, 217);
        QVERIFY(stats.border > 0);

        const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true);
        const QVector< double > positions = fillDevicePositions(recorded, spec);
        QCOMPARE(positions.size(), 217);
        QVERIFY(qAbs(positions.first() - 12.0) < 0.01);
        QVERIFY(qAbs(positions.last() - 228.0) < 0.01);

        VerificationOptions options;
        options.context = context;
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }
}

void TestIntervalCurveTube::testReversedAxes()
{
    struct Case
    {
        const char* name;
        Qt::Orientation orientation;
        bool valueReversed;
        bool intervalReversed;
        bool descending;
        int expectedFill;
    };

    const Case cases[] = {
        { "vertical value axis reversed", Qt::Vertical, true, false, false, 289 },
        { "vertical interval axis reversed", Qt::Vertical, false, true, false, 289 },
        { "vertical both axes reversed descending", Qt::Vertical, true, true, true, 289 },
        { "vertical value axis reversed descending", Qt::Vertical, true, false, true, 289 },
        { "horizontal value axis reversed", Qt::Horizontal, true, false, false, 217 },
        { "horizontal interval axis reversed", Qt::Horizontal, false, true, false, 217 },
        { "horizontal both axes reversed descending", Qt::Horizontal, true, true, true, 217 },
    };

    QString failures;
    for (const Case& c : cases) {
        CurveSpec spec = bandSpec(c.descending, 160);
        spec.orientation = c.orientation;
        spec.valueAxisReversed = c.valueReversed;
        spec.intervalAxisReversed = c.intervalReversed;
        spec.tubeAsLines = true;

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        if (!pathError.isEmpty()) {
            failures = appendError(failures, QString::fromLatin1(c.name), pathError);
            continue;
        }
        if (stats.fill != c.expectedFill) {
            failures = appendError(failures, QString::fromLatin1(c.name),
                                   QStringLiteral("fill lines %1, expected %2").arg(stats.fill).arg(c.expectedFill));
        }

        VerificationOptions options;
        options.context = QString::fromLatin1(c.name);
        options.dilateRadius = 5;
        const QString imageError = verifyActiveTube(spec, options);
        if (!imageError.isEmpty())
            failures = appendError(failures, QString::fromLatin1(c.name), imageError);
    }
    QVERIFY2(failures.isEmpty(), qPrintable(failures));
}

void TestIntervalCurveTube::testDenseSamePixelEnvelope()
{
    CurveSpec spec;
    spec.tubeAsLines = true;
    spec.canvasRect = QRectF(0.0, 0.0, 320.0, 240.0);
    spec.logicalSize = QSize(320, 240);

    for (int i = 0; i < 2000; i++) {
        const double x = 4.999 + 0.002 * double(i) / 1999.0;
        const double center = 5.0 + 1.2 * std::sin(i * 0.13);
        const double half = 0.5 + 0.4 * std::sin(i * 0.31);
        spec.samples.append(QwtIntervalSample(x, center - half, center + half));
    }

    // Expected envelope in device pixels for the single bucket at x = 160.
    QwtScaleMap xMap, yMap;
    buildScaleMaps(spec, xMap, yMap);
    int expectedLower = 1000000;
    int expectedUpper = -1000000;
    for (const QwtIntervalSample& sample : qwt_as_const(spec.samples)) {
        const int xPx = qwtSafeRound(xMap.transform(sample.value));
        QCOMPARE(xPx, 160);
        const double y1 = yMap.transform(sample.interval.minValue());
        const double y2 = yMap.transform(sample.interval.maxValue());
        expectedLower = qMin(expectedLower, qwtSafeRound(qMin(y1, y2)));
        expectedUpper = qMax(expectedUpper, qwtSafeRound(qMax(y1, y2)));
    }
    QVERIFY(expectedUpper - expectedLower > 20);

    // Fill only: one line for the single bucket, spanning the whole envelope.
    {
        CurveSpec fillOnly = spec;
        fillOnly.pen = QPen(Qt::NoPen);
        fillOnly.brush = QBrush(QColor(235, 130, 110));

        LineStats stats;
        const QString pathError = checkActiveLinePath(fillOnly, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
        QCOMPARE(stats.fill, 1);
        QCOMPARE(stats.border, 0);

        const RecordingResult recorded = drawRecorded(fillOnly, QPaintEngine::Raster, true);
        LineClassification classification;
        classifyExpectedLines(recorded, fillOnly, classification);
        QCOMPARE(classification.fill.size(), 1);
        const QLineF fillLine = classification.fill.first().line;
        const QPointF a = recorded.deviceTransform.map(fillLine.p1());
        const QPointF b = recorded.deviceTransform.map(fillLine.p2());
        QVERIFY(qAbs(a.x() - 160.0) < 0.01);
        QVERIFY(qAbs(b.x() - 160.0) < 0.01);
        QVERIFY(qAbs(qMin(a.y(), b.y()) - expectedLower) < 0.01);
        QVERIFY(qAbs(qMax(a.y(), b.y()) - expectedUpper) < 0.01);

        const QImage image = renderImage(fillOnly);
        const QRgb fillColor = blendedOverWhite(fillOnly.brush.color());
        for (int y = expectedLower; y < expectedUpper; y++)
            QCOMPARE(image.pixel(160, y), fillColor);
        if (expectedLower > 0)
            QVERIFY(isBackground(image.pixel(160, expectedLower - 1)));
        if (expectedUpper < image.height())
            QVERIFY(isBackground(image.pixel(160, expectedUpper)));
        QVERIFY(isBackground(image.pixel(159, (expectedLower + expectedUpper) / 2)));
        QVERIFY(isBackground(image.pixel(161, (expectedLower + expectedUpper) / 2)));

        VerificationOptions options;
        options.context = QStringLiteral("dense fill only");
        options.checkCoverage = false;
        const QString imageError = verifyActiveTube(fillOnly, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }

    // Fill and border: two vertical boundary envelopes, no connectors because
    // there is only one bucket.
    {
        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
        QCOMPARE(stats.fill, 1);
        QCOMPARE(stats.border, 2);

        VerificationOptions options;
        options.context = QStringLiteral("dense fill+border");
        options.checkCoverage = false;
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }
}

void TestIntervalCurveTube::testDevicePixelBucketing()
{
    const qreal dpRatios[] = { 1.0, 1.5, 2.0 };
    QString failures;

    for (qreal dpr : dpRatios) {
        CurveSpec spec;
        spec.tubeAsLines = true;
        spec.canvasRect = QRectF(0.0, 0.0, 100.0, 60.0);
        spec.logicalSize = QSize(100, 60);
        spec.dpr = dpr;
        spec.pen = QPen(Qt::NoPen);
        spec.brush = QBrush(QColor(235, 130, 110, 128));
        spec.samples = QVector< QwtIntervalSample >() << QwtIntervalSample(2.0, 4.0, 6.0)
                                                       << QwtIntervalSample(8.0, 4.0, 6.0);

        const int expectedFill = qRound(60.0 * dpr) + 1;
        const int expectedPixelCount = qRound(100.0 * dpr);
        const double firstDevice = 20.0 * dpr;
        const double lastDevice = 80.0 * dpr;

        const QString name = QStringLiteral("dpr=%1").arg(dpr);
        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        if (!pathError.isEmpty()) {
            failures = appendError(failures, name, pathError);
            continue;
        }

        if (stats.fill != expectedFill) {
            failures = appendError(failures, name,
                                   QStringLiteral("fill lines %1, expected %2").arg(stats.fill).arg(expectedFill));
        }
        if (stats.pixelCount != expectedPixelCount) {
            failures = appendError(failures, name,
                                   QStringLiteral("pixel count %1, expected %2")
                                       .arg(stats.pixelCount)
                                       .arg(expectedPixelCount));
        }

        const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true);
        const QVector< double > positions = fillDevicePositions(recorded, spec);
        if (positions.size() != expectedFill) {
            failures = appendError(failures, name,
                                   QStringLiteral("recorded fill positions %1, expected %2")
                                       .arg(positions.size())
                                       .arg(expectedFill));
        } else {
            if (qAbs(positions.first() - firstDevice) > 0.001)
                failures = appendError(failures, name,
                                       QStringLiteral("first fill x %1, expected %2")
                                           .arg(positions.first())
                                           .arg(firstDevice));
            if (qAbs(positions.last() - lastDevice) > 0.001)
                failures = appendError(failures, name,
                                       QStringLiteral("last fill x %1, expected %2")
                                           .arg(positions.last())
                                           .arg(lastDevice));
            for (int i = 0; i < positions.size(); i++) {
                if (qAbs(positions[ i ] - (firstDevice + i)) > 0.001) {
                    failures = appendError(failures, name,
                                           QStringLiteral("fill x[%1]=%2, expected %3, not one line per device pixel")
                                               .arg(i)
                                               .arg(positions[ i ])
                                               .arg(firstDevice + i));
                    break;
                }
            }
        }

        const QImage image = renderImage(spec);
        const QRgb expectedColor = blendedOverWhite(spec.brush.color());
        const int midY = qRound(30.0 * dpr);
        int coloredColumns = 0;
        for (int x = 0; x < image.width(); x++) {
            const QRgb pixel = image.pixel(x, midY);
            if (colorDistance(pixel, expectedColor) <= 1)
                coloredColumns++;
            else if (!isBackground(pixel))
                failures = appendError(failures, name,
                                       QStringLiteral("unexpected pixel (%1,%2) #%3")
                                           .arg(x)
                                           .arg(midY)
                                           .arg(pixel, 8, 16, QLatin1Char('0')));
        }
        if (coloredColumns != expectedFill) {
            failures = appendError(failures, name,
                                   QStringLiteral("image fill columns %1, expected %2")
                                       .arg(coloredColumns)
                                       .arg(expectedFill));
        }
        if (firstDevice >= 1.0 && !isBackground(image.pixel(qRound(firstDevice) - 1, midY)))
            failures = appendError(failures, name, QStringLiteral("fill leaked left of the first sample"));
        if (!isBackground(image.pixel(qRound(lastDevice) + 1, midY)))
            failures = appendError(failures, name, QStringLiteral("fill leaked right of the last sample"));

        VerificationOptions options;
        options.context = name + QStringLiteral(" image");
        const QString imageError = verifyActiveTube(spec, options);
        if (!imageError.isEmpty())
            failures = appendError(failures, name, imageError);
    }

    QVERIFY2(failures.isEmpty(), qPrintable(failures));
}

void TestIntervalCurveTube::testOffsetCanvasWithDpr()
{
    const qreal dpRatios[] = { 1.5, 2.0 };
    QString failures;

    for (qreal dpr : dpRatios) {
        CurveSpec spec = bandSpec(false, 160);
        spec.tubeAsLines = true;
        spec.canvasRect = QRectF(8.0, 8.0, 304.0, 224.0);
        spec.logicalSize = QSize(320, 240);
        spec.dpr = dpr;

        QwtScaleMap xMap, yMap;
        buildScaleMaps(spec, xMap, yMap);
        const int firstPx = qwtSafeRound(xMap.transform(spec.samples.first().value) * dpr);
        const int lastPx = qwtSafeRound(xMap.transform(spec.samples.last().value) * dpr);
        const int expectedFill = lastPx - firstPx + 1;

        LineStats stats;
        const QString name = QStringLiteral("offset canvas dpr=%1").arg(dpr);
        const QString pathError = checkActiveLinePath(spec, &stats);
        if (!pathError.isEmpty()) {
            failures = appendError(failures, name, pathError);
            continue;
        }
        if (stats.fill != expectedFill)
            failures = appendError(failures, name,
                                   QStringLiteral("fill lines %1, expected %2").arg(stats.fill).arg(expectedFill));
        if (stats.pixelCount != qRound(304.0 * dpr))
            failures = appendError(failures, name,
                                   QStringLiteral("pixel count %1, expected %2")
                                       .arg(stats.pixelCount)
                                       .arg(qRound(304.0 * dpr)));

        VerificationOptions options;
        options.context = name;
        options.dilateRadius = 6;
        const QString imageError = verifyActiveTube(spec, options);
        if (!imageError.isEmpty())
            failures = appendError(failures, name, imageError);
    }

    QVERIFY2(failures.isEmpty(), qPrintable(failures));
}

void TestIntervalCurveTube::testTranslatedDeviceTransform()
{
    CurveSpec spec = bandSpec(false, 80);
    spec.tubeAsLines = true;
    spec.clipToCanvas = false;

    const QRect viewport(10, 5, 320, 240);
    const QRect window(0, 0, 320, 240);
    const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true, viewport, window);

    QCOMPARE(recorded.deviceTransform.type(), QTransform::TxTranslate);
    QCOMPARE(recorded.deviceTransform.dx(), 10.0);
    QCOMPARE(recorded.deviceTransform.dy(), 5.0);

    const QString boundsError = checkLineBounds(recorded, spec);
    QVERIFY2(boundsError.isEmpty(), qPrintable(boundsError));
    const QString boundError = checkLineUpperBound(recorded, spec);
    QVERIFY2(boundError.isEmpty(), qPrintable(boundError));

    LineClassification classification;
    const QString classifyError = classifyExpectedLines(recorded, spec, classification);
    QVERIFY2(classifyError.isEmpty(), qPrintable(classifyError));
    QCOMPARE(classification.fill.size(), 289);
    QVERIFY(!classification.border.isEmpty());
}

void TestIntervalCurveTube::testAlphaAndColorPreservation()
{
    // Semi-transparent solid brush: every covered pixel must be blended once,
    // with the brush alpha preserved, and fill lines must keep alpha 128.
    {
        CurveSpec spec = bandSpec(false, 160);
        spec.tubeAsLines = true;
        spec.pen = QPen(Qt::NoPen);
        spec.brush = QBrush(QColor(235, 130, 110, 128));

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
        QCOMPARE(stats.fill, 289);
        QCOMPARE(stats.border, 0);

        const QImage image = renderImage(spec);
        const QRgb expected = blendedOverWhite(spec.brush.color());
        int columnsWithFill = 0;
        for (int x = 0; x < image.width(); x++) {
            bool hasFill = false;
            for (int y = 0; y < image.height(); y++) {
                const QRgb pixel = image.pixel(x, y);
                if (isBackground(pixel))
                    continue;
                if (colorDistance(pixel, expected) > 1) {
                    QFAIL(qPrintable(QStringLiteral("unexpected alpha blend at (%1,%2): #%3 expected #%4")
                                         .arg(x)
                                         .arg(y)
                                         .arg(pixel, 8, 16, QLatin1Char('0'))
                                         .arg(expected, 8, 16, QLatin1Char('0'))));
                }
                hasFill = true;
            }
            if (hasFill)
                columnsWithFill++;
        }
        QCOMPARE(columnsWithFill, 289);

        VerificationOptions options;
        options.context = QStringLiteral("semi-transparent fill");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }

    // Default attach() color cycle: pen and semi-transparent brush color must
    // be picked up by the line renderer unchanged.
    {
        QwtPlot plot;
        auto* curve = new QwtPlotIntervalCurve(QStringLiteral("Tube"));
        curve->setSamples(bandSpec(false, 80).samples);
        curve->attach(&plot);

        QCOMPARE(curve->brush().color().alpha(), 128);
        QCOMPARE(curve->pen().color().alpha(), 255);
        QCOMPARE(curve->brush().color().rgb() & 0x00ffffff, curve->pen().color().rgb() & 0x00ffffff);
        QVERIFY(curve->pen().color() == plot.colorCycle().color(0));

        CurveSpec spec = bandSpec(false, 80);
        spec.tubeAsLines = true;
        spec.pen = curve->pen();
        spec.brush = curve->brush();

        const QString pathError = checkActiveLinePath(spec);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));

        VerificationOptions options;
        options.context = QStringLiteral("color cycle");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }
}

void TestIntervalCurveTube::testNoPenNoBrushCombinations()
{
    const CurveSpec base = bandSpec(false, 40);

    // Fill only.
    {
        CurveSpec spec = base;
        spec.tubeAsLines = true;
        spec.pen = QPen(Qt::NoPen);

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
        QVERIFY(stats.fill > 0);
        QCOMPARE(stats.border, 0);

        VerificationOptions options;
        options.context = QStringLiteral("fill only");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }

    // Border only.
    {
        CurveSpec spec = base;
        spec.tubeAsLines = true;
        spec.brush = QBrush(Qt::NoBrush);

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
        QCOMPARE(stats.fill, 0);
        QVERIFY(stats.border > 0);

        VerificationOptions options;
        options.context = QStringLiteral("border only");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }

    // Neither pen nor brush: no output at all, still no fallback or crash.
    {
        CurveSpec spec = base;
        spec.tubeAsLines = true;
        spec.pen = QPen(Qt::NoPen);
        spec.brush = QBrush(Qt::NoBrush);

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
        QCOMPARE(stats.fill, 0);
        QCOMPARE(stats.border, 0);

        const QImage image = renderImage(spec);
        QCOMPARE(nonBackgroundCount(image), 0);

        VerificationOptions options;
        options.context = QStringLiteral("no pen no brush");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }
}

void TestIntervalCurveTube::testOffscreenClipping()
{
    QString failures;

    // Entirely off-canvas on one side: no lines at all and a blank image.
    {
        const QVector< QPair< QString, CurveSpec > > cases = {
            { QStringLiteral("all_below"), [&]() {
                  CurveSpec s = bandSpec(false, 20);
                  s.samples = makeBandSamples(20, -9.0, -1.0);
                  return s;
              }() },
            { QStringLiteral("all_above"), [&]() {
                  CurveSpec s = bandSpec(false, 20);
                  s.samples = makeBandSamples(20, 12.0, 18.0);
                  return s;
              }() },
            { QStringLiteral("horizontal_all_below"), [&]() {
                  CurveSpec s = bandSpec(false, 20);
                  s.orientation = Qt::Horizontal;
                  s.samples = makeBandSamples(20, -9.0, -1.0);
                  return s;
              }() },
            { QStringLiteral("horizontal_all_above"), [&]() {
                  CurveSpec s = bandSpec(false, 20);
                  s.orientation = Qt::Horizontal;
                  s.samples = makeBandSamples(20, 12.0, 18.0);
                  return s;
              }() },
            { QStringLiteral("all_huge_offscreen"), [&]() {
                  CurveSpec s = bandSpec(false, 2);
                  s.samples = QVector< QwtIntervalSample >() << QwtIntervalSample(1.0e6, 4.0, 6.0)
                                                               << QwtIntervalSample(1.0e6 + 1.0, 5.0, 7.0);
                  return s;
              }() },
        };

        for (const auto& item : cases) {
            CurveSpec spec = item.second;
            spec.tubeAsLines = true;
            const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true);
            if (recorded.lineCount != 0 || recorded.polygonCalls != 0) {
                failures = appendError(failures, item.first,
                                       QStringLiteral("emitted %1 lines and %2 polygon calls for off-screen data")
                                           .arg(recorded.lineCount)
                                           .arg(recorded.polygonCalls));
            }
            const QImage image = renderImage(spec);
            if (nonBackgroundCount(image) != 0)
                failures = appendError(failures, item.first, QStringLiteral("off-screen data painted pixels"));
        }
    }

    // Partial and spanning data: clipped to the canvas, with interpolated gaps.
    struct PartialCase
    {
        QString name;
        CurveSpec spec;
        int expectedFill;
        double expectedFirst;
        double expectedLast;
    };

    QVector< PartialCase > partialCases;
    {
        PartialCase c;
        c.name = QStringLiteral("partial_left");
        c.spec = bandSpec(false, 80);
        c.spec.samples = makeBandSamples(80, -4.0, 6.0);
        c.expectedFill = 193;
        c.expectedFirst = 0.0;
        c.expectedLast = 192.0;
        partialCases.append(c);
    }
    {
        PartialCase c;
        c.name = QStringLiteral("partial_right");
        c.spec = bandSpec(false, 80);
        c.spec.samples = makeBandSamples(80, 4.0, 14.0);
        c.expectedFill = 192;
        c.expectedFirst = 128.0;
        c.expectedLast = 319.0;
        partialCases.append(c);
    }
    {
        PartialCase c;
        c.name = QStringLiteral("spanning");
        c.spec = bandSpec(false, 80);
        c.spec.samples = makeBandSamples(80, -4.0, 14.0);
        c.expectedFill = 320;
        c.expectedFirst = 0.0;
        c.expectedLast = 319.0;
        partialCases.append(c);
    }
    {
        PartialCase c;
        c.name = QStringLiteral("horizontal_spanning");
        c.spec = bandSpec(false, 80);
        c.spec.orientation = Qt::Horizontal;
        c.spec.samples = makeBandSamples(80, -4.0, 14.0);
        c.expectedFill = 240;
        c.expectedFirst = 0.0;
        c.expectedLast = 239.0;
        partialCases.append(c);
    }
    {
        PartialCase c;
        c.name = QStringLiteral("huge_offscreen_spanning");
        c.spec = bandSpec(false, 3);
        c.spec.samples = QVector< QwtIntervalSample >() << QwtIntervalSample(-1.0e6, 4.0, 6.0)
                                                       << QwtIntervalSample(5.0, 5.0, 7.0)
                                                       << QwtIntervalSample(1.0e6, 6.0, 8.0);
        c.expectedFill = 320;
        c.expectedFirst = 0.0;
        c.expectedLast = 319.0;
        partialCases.append(c);
    }

    for (PartialCase c : partialCases) {
        c.spec.tubeAsLines = true;
        LineStats stats;
        const QString pathError = checkActiveLinePath(c.spec, &stats);
        if (!pathError.isEmpty()) {
            failures = appendError(failures, c.name, pathError);
            continue;
        }
        if (stats.fill != c.expectedFill) {
            failures = appendError(failures, c.name,
                                   QStringLiteral("fill lines %1, expected %2").arg(stats.fill).arg(c.expectedFill));
        }

        const RecordingResult recorded = drawRecorded(c.spec, QPaintEngine::Raster, true);
        const QVector< double > positions = fillDevicePositions(recorded, c.spec);
        if (!positions.isEmpty()) {
            if (qAbs(positions.first() - c.expectedFirst) > 0.01 || qAbs(positions.last() - c.expectedLast) > 0.01) {
                failures = appendError(failures, c.name,
                                       QStringLiteral("fill range [%1..%2], expected [%3..%4]")
                                           .arg(positions.first())
                                           .arg(positions.last())
                                           .arg(c.expectedFirst)
                                           .arg(c.expectedLast));
            }
        } else {
            failures = appendError(failures, c.name, QStringLiteral("no fill lines recorded"));
        }

        VerificationOptions options;
        options.context = c.name;
        const QString imageError = verifyActiveTube(c.spec, options);
        if (!imageError.isEmpty())
            failures = appendError(failures, c.name, imageError);

        // ClipPolygons=off must not change the clipped line rendering.
        CurveSpec clipOff = c.spec;
        clipOff.clipPolygons = false;
        const QImage withClip = renderImage(c.spec);
        const QImage withoutClip = renderImage(clipOff);
        if (!imagesEqual(withClip, withoutClip))
            failures = appendError(failures, c.name + QStringLiteral(" clip off"), QStringLiteral("image changed"));
        const QString clipError = checkActiveLinePath(clipOff, &stats);
        if (!clipError.isEmpty())
            failures = appendError(failures, c.name + QStringLiteral(" clip off"), clipError);
    }

    QVERIFY2(failures.isEmpty(), qPrintable(failures));
}

void TestIntervalCurveTube::testThickPenAndClipPolygons()
{
    QString failures;

    {
        CurveSpec spec = bandSpec(false, 80);
        spec.tubeAsLines = true;
        spec.pen = QPen(QColor(0, 40, 150), 8.0, Qt::SolidLine, Qt::FlatCap, Qt::BevelJoin);
        spec.brush = QBrush(QColor(235, 130, 110, 128));

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        if (!pathError.isEmpty())
            failures = appendError(failures, QStringLiteral("thick pen"), pathError);
        if (stats.fill != 289)
            failures = appendError(failures, QStringLiteral("thick pen"),
                                   QStringLiteral("fill lines %1, expected 289").arg(stats.fill));
        if (stats.border <= 0)
            failures = appendError(failures, QStringLiteral("thick pen"), QStringLiteral("no border lines"));

        VerificationOptions options;
        options.context = QStringLiteral("thick pen");
        const QString imageError = verifyActiveTube(spec, options);
        if (!imageError.isEmpty())
            failures = appendError(failures, QStringLiteral("thick pen"), imageError);

        // ClipPolygons off is identical for the line renderer.
        CurveSpec clipOff = spec;
        clipOff.clipPolygons = false;
        if (!imagesEqual(renderImage(spec), renderImage(clipOff)))
            failures = appendError(failures, QStringLiteral("thick pen clip off"), QStringLiteral("image changed"));
        const QString clipError = checkActiveLinePath(clipOff, &stats);
        if (!clipError.isEmpty())
            failures = appendError(failures, QStringLiteral("thick pen clip off"), clipError);
    }

    // With a thick pen the border clip margin uses the effective pen width:
    // a connector from an off-screen anchor is allowed to extend 8 px outside
    // the canvas, but not 16 px.
    {
        CurveSpec spec = bandSpec(false, 80);
        spec.tubeAsLines = true;
        spec.samples = QVector< QwtIntervalSample >() << QwtIntervalSample(-2.0, 4.0, 6.0)
                                                       << QwtIntervalSample(5.0, 5.0, 7.0);
        spec.pen = QPen(QColor(0, 40, 150), 8.0, Qt::SolidLine, Qt::FlatCap, Qt::BevelJoin);
        spec.brush = QBrush(QColor(235, 130, 110, 128));

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        if (!pathError.isEmpty())
            failures = appendError(failures, QStringLiteral("thick pen offscreen"), pathError);

        const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true);
        const QVector< double > xPositions = borderDevicePositions(recorded, spec, true);
        double minX = 0.0;
        double maxX = 0.0;
        if (!xPositions.isEmpty()) {
            minX = *std::min_element(xPositions.begin(), xPositions.end());
            maxX = *std::max_element(xPositions.begin(), xPositions.end());
            if (minX < -8.001 || maxX > 320.001)
                failures = appendError(failures, QStringLiteral("thick pen offscreen"),
                                       QStringLiteral("border extent [%1..%2] exceeds canvas +/- 8")
                                           .arg(minX)
                                           .arg(maxX));
        } else {
            failures = appendError(failures, QStringLiteral("thick pen offscreen"), QStringLiteral("no border lines"));
        }
        if (minX > -7.5)
            failures = appendError(failures, QStringLiteral("thick pen offscreen"),
                                   QStringLiteral("border was not clipped at the effective pen width margin (minX=%1)")
                                       .arg(minX));
    }

    QVERIFY2(failures.isEmpty(), qPrintable(failures));
}

void TestIntervalCurveTube::testFromToSubset()
{
    CurveSpec base = bandSpec(false, 200);
    base.samples[ 10 ].value = qQNaN();
    base.samples[ 190 ].interval = QwtInterval(1.0, qInf());
    base.samples[ 191 ].value = qInf();

    // A finite, monotonic subset that excludes the non-finite samples must use
    // the line renderer and only consider the selected samples.
    {
        CurveSpec spec = base;
        spec.tubeAsLines = true;
        spec.from = 40;
        spec.to = 140;

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));

        QwtScaleMap xMap, yMap;
        buildScaleMaps(spec, xMap, yMap);
        const int firstPx = qwtSafeRound(xMap.transform(spec.samples[ 40 ].value));
        const int lastPx = qwtSafeRound(xMap.transform(spec.samples[ 140 ].value));
        QCOMPARE(stats.fill, lastPx - firstPx + 1);
        QVERIFY(stats.border > 0);

        VerificationOptions options;
        options.context = QStringLiteral("subset from/to");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }

    // Two selected samples are still enough for the line renderer.
    {
        CurveSpec spec = base;
        spec.tubeAsLines = true;
        spec.from = 50;
        spec.to = 51;

        const QString pathError = checkActiveLinePath(spec);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));

        VerificationOptions options;
        options.context = QStringLiteral("two-sample subset");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }

    // A single selected sample falls back and matches the polygon path.
    {
        CurveSpec spec = base;
        spec.from = 50;
        spec.to = 50;
        const QString error = verifyFallbackImage(spec);
        QVERIFY2(error.isEmpty(), qPrintable(error));
    }

    // A non-finite sample inside the selected range falls back.
    {
        CurveSpec spec = base;
        spec.from = 9;
        spec.to = 12;
        const QString error = verifyFallbackImage(spec);
        QVERIFY2(error.isEmpty(), qPrintable(error));
    }
}

void TestIntervalCurveTube::testConstantValue()
{
    // All samples share the same value: a single bucket with the full interval
    // envelope and two vertical border lines.
    {
        CurveSpec spec;
        spec.tubeAsLines = true;
        spec.canvasRect = QRectF(0.0, 0.0, 320.0, 240.0);
        spec.logicalSize = QSize(320, 240);
        for (int i = 0; i < 100; i++) {
            const double center = 5.0 + 1.5 * std::sin(i * 0.2);
            const double half = 0.4 + 0.3 * std::sin(i * 0.31);
            spec.samples.append(QwtIntervalSample(5.0, center - half, center + half));
        }

        LineStats stats;
        const QString pathError = checkActiveLinePath(spec, &stats);
        QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
        QCOMPARE(stats.fill, 1);
        QCOMPARE(stats.border, 2);

        VerificationOptions options;
        options.context = QStringLiteral("constant value");
        const QString imageError = verifyActiveTube(spec, options);
        QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
    }

    // Constant value outside the canvas: nothing may be emitted or painted.
    {
        CurveSpec spec;
        spec.tubeAsLines = true;
        for (int i = 0; i < 50; i++)
            spec.samples.append(QwtIntervalSample(-5.0, 4.0, 6.0));

        const RecordingResult recorded = drawRecorded(spec, QPaintEngine::Raster, true);
        QCOMPARE(recorded.lineCount, 0);
        QCOMPARE(recorded.polygonCalls, 0);
        QCOMPARE(nonBackgroundCount(renderImage(spec)), 0);
    }
}

void TestIntervalCurveTube::testAntialiasedBorder()
{
    CurveSpec spec = bandSpec(false, 80);
    spec.tubeAsLines = true;
    spec.antialiased = true;
    spec.pen = QPen(QColor(0, 40, 150), 3.0, Qt::SolidLine, Qt::FlatCap, Qt::BevelJoin);
    spec.brush = QBrush(QColor(235, 130, 110, 160));

    LineStats stats;
    const QString pathError = checkActiveLinePath(spec, &stats);
    QVERIFY2(pathError.isEmpty(), qPrintable(pathError));
    QCOMPARE(stats.fill, 289);
    QVERIFY(stats.border > 0);

    // Fill stays crisp even when the item is antialiased: an interior fill
    // pixel must equal the single alpha blend.
    const QImage image = renderImage(spec);
    const QVector< ReferenceBoundary > reference = referenceBoundaries(spec);
    QVERIFY(!reference.isEmpty());
    int interiorChecked = 0;
    for (int i = 1; i < reference.size(); i++) {
        if (reference[ i ].value == reference[ i - 1 ].value)
            continue;
        const ReferenceBoundary& a = reference[ i - 1 ];
        const ReferenceBoundary& b = reference[ i ];
        if (a.value < 20.0 || b.value > 300.0)
            continue;
        const double ratio = (160.0 - a.value) / (b.value - a.value);
        if (ratio < 0.0 || ratio > 1.0)
            continue;
        const int lower = qRound(a.lower + ratio * (b.lower - a.lower));
        const int upper = qRound(a.upper + ratio * (b.upper - a.upper));
        if (upper - lower < 10)
            continue;
        const int midY = (lower + upper) / 2;
        const QRgb expected = blendedOverWhite(spec.brush.color());
        QVERIFY2(colorDistance(image.pixel(160, midY), expected) <= 2,
                 qPrintable(QStringLiteral("fill pixel (160,%1) is not the crisp single alpha blend").arg(midY)));
        interiorChecked++;
        break;
    }
    QVERIFY(interiorChecked > 0);

    VerificationOptions options;
    options.context = QStringLiteral("antialiased border");
    options.checkColors = false; // antialiased border pixels are blended
    options.checkBorder = false;
    const QString imageError = verifyActiveTube(spec, options);
    QVERIFY2(imageError.isEmpty(), qPrintable(imageError));
}

void TestIntervalCurveTube::testFullPlotWithColorCycle()
{
    QwtPlot plot;
    plot.resize(480, 360);
    plot.setAxisScale(QwtAxis::XBottom, 0.0, 10.0);
    plot.setAxisScale(QwtAxis::YLeft, 0.0, 10.0);

    auto* curve = new QwtPlotIntervalCurve(QStringLiteral("Tube"));
    curve->setSamples(makeBandSamples(120, 0.5, 9.5));
    curve->attach(&plot);
    QCOMPARE(curve->brush().color().alpha(), 128);
    plot.replot();

    const auto renderPlot = [&plot]() {
        QImage image(520, 400, QImage::Format_ARGB32_Premultiplied);
        image.fill(Qt::white);
        image.setDotsPerMeterX(qRound(plot.logicalDpiX() / 0.0254));
        image.setDotsPerMeterY(qRound(plot.logicalDpiY() / 0.0254));
        QwtPlotRenderer renderer;
        renderer.setDiscardFlag(QwtPlotRenderer::DiscardBackground, false);
        renderer.renderTo(&plot, image);
        return image;
    };

    const QImage defaultImage = renderPlot();

    curve->setPaintAttribute(QwtPlotIntervalCurve::TubeAsLines, true);
    const QImage image = renderPlot();

    QVERIFY(nonBackgroundCount(image) > 0);
    QVERIFY(nonBackgroundCount(defaultImage) > 0);
    QVERIFY2(!imagesEqual(defaultImage, image),
             "TubeAsLines produced the identical full plot image; the line path was probably not used");
}

void TestIntervalCurveTube::testLineCountBoundStress()
{
    struct Pattern
    {
        const char* name;
        QVector< QwtIntervalSample > samples;
    };

    QVector< Pattern > patterns;
    patterns.append({ "dense_spanning", makeBandSamples(3000, -3.0, 13.0) });
    patterns.append({ "dense_same_pixel", makeDenseBandSamples(1000, 4.999, 5.001) });
    patterns.append({ "sparse", makeBandSamples(7, 0.2, 9.8) });
    patterns.append({ "jump", QVector< QwtIntervalSample >() << QwtIntervalSample(-2.0, 2.0, 4.0)
                                                              << QwtIntervalSample(12.0, 7.0, 9.0) });
    patterns.append({ "constant", [&]() {
                         QVector< QwtIntervalSample > samples;
                         for (int i = 0; i < 200; i++) {
                             const double center = 5.0 + 1.0 * std::sin(i * 0.2);
                             const double half = 0.4 + 0.3 * std::sin(i * 0.31);
                             samples.append(QwtIntervalSample(5.0, center - half, center + half));
                         }
                         return samples;
                     }() });
    patterns.append({ "descending_dense", makeBandSamples(3000, 0.5, 9.5, true) });

    const qreal dpRatios[] = { 1.0, 1.5, 2.0 };
    const bool reversals[][2] = { { false, false }, { true, false }, { false, true }, { true, true } };

    QString failures;
    int cases = 0;
    for (const Pattern& pattern : patterns) {
        for (Qt::Orientation orientation : { Qt::Vertical, Qt::Horizontal }) {
            for (qreal dpr : dpRatios) {
                for (const auto& reversal : reversals) {
                    CurveSpec spec;
                    spec.tubeAsLines = true;
                    spec.samples = pattern.samples;
                    spec.orientation = orientation;
                    spec.valueAxisReversed = reversal[ 0 ];
                    spec.intervalAxisReversed = reversal[ 1 ];
                    spec.dpr = dpr;
                    spec.clipPolygons = (cases % 2) == 0;
                    spec.pen = QPen(QColor(0, 40, 150), (cases % 5 == 0) ? 5.0 : 1.0,
                                    Qt::SolidLine, Qt::FlatCap, Qt::BevelJoin);

                    const QString name = QStringLiteral("%1/%2/dpr=%3/rev=%4%5")
                                             .arg(QString::fromLatin1(pattern.name),
                                                  orientation == Qt::Vertical
                                                      ? QStringLiteral("vertical")
                                                      : QStringLiteral("horizontal"))
                                             .arg(dpr)
                                             .arg(reversal[ 0 ] ? 1 : 0)
                                             .arg(reversal[ 1 ] ? 1 : 0);
                    const QString error = checkActiveLinePath(spec, nullptr, true);
                    if (!error.isEmpty())
                        failures = appendError(failures, name, error);
                    cases++;
                }
            }
        }
    }
    QVERIFY2(failures.isEmpty(),
             qPrintable(QStringLiteral("%1 of %2 stress cases failed:\n%3")
                            .arg(failures.count('\n') + 1)
                            .arg(cases)
                            .arg(failures)));
}

int main(int argc, char** argv)
{
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "offscreen");

    QApplication app(argc, argv);
    QwtPainter::setRoundingAlignment(true);

    QStringList args;
    for (int i = 1; i < argc; i++)
        args.append(QString::fromLocal8Bit(argv[ i ]));

    if (args.contains(QStringLiteral("--benchmark")))
        return runBenchmark();

    const int dumpIndex = args.indexOf(QStringLiteral("--dump-default"));
    if (dumpIndex >= 0) {
        const QString dir = (dumpIndex + 1 < args.size()) ? args[ dumpIndex + 1 ] : QStringLiteral("build/baseline");
        return baseline_scenes::dumpDefaultRenders(dir);
    }

    TestIntervalCurveTube test;
    return QTest::qExec(&test, argc, argv);
}

#include "tst_interval_curve_tube.moc"
