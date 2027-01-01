#include <QtTest/QtTest>
#include <QImage>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QVector>

#include <cmath>
#include <limits>

#include "qwt_painter.h"
#include "qwt_scale_map.h"
#include "qwt_scale_engine.h"
#include "qwt_transform.h"
#include "qwt_plot_curve.h"
#include "qwt_plot_marker.h"
#include "qwt_plot_histogram.h"
#include "qwt_samples.h"

namespace
{

int countNonBackgroundPixels(const QImage& image, QRgb background)
{
    int count = 0;
    for (int y = 0; y < image.height(); ++y) {
        const QRgb* row = reinterpret_cast< const QRgb* >(image.constScanLine(y));
        for (int x = 0; x < image.width(); ++x) {
            if (row[ x ] != background)
                ++count;
        }
    }
    return count;
}

QImage createCanvasImage(int width, int height)
{
    QImage image(width, height, QImage::Format_ARGB32_Premultiplied);
    image.setDevicePixelRatio(1.0);
    image.fill(Qt::white);
    return image;
}

}  // namespace

class DeepZoomRoundTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();
    void testSafeRoundHelpers();
    void testSticksDeepZoomAndOutliers();
    void testSticksLogScaleZeroBaseline();
    void testLinesStepsDotsMarkerHistogramDeepZoom();
};

void DeepZoomRoundTest::initTestCase()
{
    QwtPainter::setRoundingAlignment(true);
}

void DeepZoomRoundTest::testSafeRoundHelpers()
{
    const double nanVal = std::numeric_limits< double >::quiet_NaN();
    const double posInf = std::numeric_limits< double >::infinity();
    const double negInf = -std::numeric_limits< double >::infinity();

    QCOMPARE(qwtSafeRound(0.0), 0);
    QCOMPARE(qwtSafeRound(2.4), 2);
    QCOMPARE(qwtSafeRound(2.5), 3);
    QCOMPARE(qwtSafeRound(-2.4), -2);
    QCOMPARE(qwtSafeRound(-2.5), -3);
    QCOMPARE(qwtSafeRound(nanVal), 0);
    QCOMPARE(qwtSafeRound(posInf), 0);
    QCOMPARE(qwtSafeRound(negInf), 0);
    QCOMPARE(qwtSafeRound(1.0e12), 100000000);
    QCOMPARE(qwtSafeRound(-1.0e12), -100000000);

    QCOMPARE(qwtSafeRoundF(0.0), 0.0);
    QCOMPARE(qwtSafeRoundF(2.5), 3.0);
    QCOMPARE(qwtSafeRoundF(-2.5), -3.0);
    QCOMPARE(qwtSafeRoundF(nanVal), 0.0);
    QCOMPARE(qwtSafeRoundF(posInf), 0.0);
    QCOMPARE(qwtSafeRoundF(negInf), 0.0);
    QCOMPARE(qwtSafeRoundF(4.0e10), 1.0e8);
    QCOMPARE(qwtSafeRoundF(-4.0e10), -1.0e8);
}

void DeepZoomRoundTest::testSticksDeepZoomAndOutliers()
{
    const QRectF canvasRect(0.0, 0.0, 500.0, 500.0);
    const double nanVal = std::numeric_limits< double >::quiet_NaN();
    const double posInf = std::numeric_limits< double >::infinity();
    const double negInf = -std::numeric_limits< double >::infinity();

    // Vertical sticks: baseline = 0.0, Y zoomed to [100.0, 100.0 + 1e-6] -> y0 > 4e10,
    // X in nanosecond scale [1e18, 1e18 + 1e6], plus extreme outliers and NaN/Inf.
    {
        QwtScaleMap xMap;
        xMap.setPaintInterval(canvasRect.left(), canvasRect.right());
        xMap.setScaleInterval(1.0e18, 1.0e18 + 1.0e6);

        QwtScaleMap yMap;
        yMap.setPaintInterval(canvasRect.bottom(), canvasRect.top());
        yMap.setScaleInterval(100.0, 100.0 + 1.0e-6);

        QVERIFY(yMap.transform(0.0) > 4.0e10);

        QVector< QPointF > samples;
        samples << QPointF(1.0e18 + 1.0e5, 100.0 + 5.0e-7)
                << QPointF(1.0e18 + 5.0e5, 100.0 + 2.0e-7)
                << QPointF(1.0e18 + 7.0e5, 1.0e15)
                << QPointF(1.0e18 + 8.0e5, -1.0e15)
                << QPointF(-1.0e15, 100.0 + 5.0e-7)
                << QPointF(1.0e18 + 9.0e5, nanVal)
                << QPointF(1.0e18 + 9.5e5, posInf)
                << QPointF(1.0e18 + 9.8e5, negInf);

        QwtPlotCurve curve;
        curve.setStyle(QwtPlotCurve::Sticks);
        curve.setOrientation(Qt::Vertical);
        curve.setBaseline(0.0);
        curve.setPen(QPen(Qt::blue, 1.0));
        curve.setSamples(samples);

        for (bool antialias : { false, true }) {
            QImage image = createCanvasImage(500, 500);
            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, antialias);
            curve.draw(&painter, xMap, yMap, canvasRect);
            painter.end();

            QVERIFY(countNonBackgroundPixels(image, qRgb(255, 255, 255)) > 0);
        }
    }

    // Horizontal sticks: baseline = 0.0, X zoomed to [100.0, 100.0 + 1e-6] -> x0 < -4e10,
    // Y in nanosecond scale [1e18, 1e18 + 1e6], plus outliers and NaN/Inf.
    {
        QwtScaleMap xMap;
        xMap.setPaintInterval(canvasRect.left(), canvasRect.right());
        xMap.setScaleInterval(100.0, 100.0 + 1.0e-6);

        QwtScaleMap yMap;
        yMap.setPaintInterval(canvasRect.bottom(), canvasRect.top());
        yMap.setScaleInterval(1.0e18, 1.0e18 + 1.0e6);

        QVERIFY(xMap.transform(0.0) < -4.0e10);

        QVector< QPointF > samples;
        samples << QPointF(100.0 + 5.0e-7, 1.0e18 + 2.0e5)
                << QPointF(1.0e15, 1.0e18 + 4.0e5)
                << QPointF(-1.0e15, 1.0e18 + 6.0e5)
                << QPointF(nanVal, 1.0e18 + 7.0e5)
                << QPointF(posInf, 1.0e18 + 8.0e5)
                << QPointF(negInf, 1.0e18 + 9.0e5);

        QwtPlotCurve curve;
        curve.setStyle(QwtPlotCurve::Sticks);
        curve.setOrientation(Qt::Horizontal);
        curve.setBaseline(0.0);
        curve.setPen(QPen(Qt::red, 1.0));
        curve.setSamples(samples);

        for (bool antialias : { false, true }) {
            QImage image = createCanvasImage(500, 500);
            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, antialias);
            curve.draw(&painter, xMap, yMap, canvasRect);
            painter.end();

            QVERIFY(countNonBackgroundPixels(image, qRgb(255, 255, 255)) > 0);
        }
    }
}

void DeepZoomRoundTest::testSticksLogScaleZeroBaseline()
{
    const QRectF canvasRect(0.0, 0.0, 500.0, 500.0);

    QwtScaleMap xMap;
    xMap.setPaintInterval(canvasRect.left(), canvasRect.right());
    xMap.setScaleInterval(0.0, 10.0);

    QwtLogScaleEngine logEngine;
    QwtScaleMap yMap;
    yMap.setTransformation(logEngine.transformation());
    yMap.setPaintInterval(canvasRect.bottom(), canvasRect.top());
    yMap.setScaleInterval(1.0, 1000.0);

    QVector< QPointF > samples;
    samples << QPointF(2.0, 10.0)
            << QPointF(5.0, 100.0)
            << QPointF(8.0, 500.0)
            << QPointF(9.0, 0.0);

    QwtPlotCurve curve;
    curve.setStyle(QwtPlotCurve::Sticks);
    curve.setOrientation(Qt::Vertical);
    curve.setBaseline(0.0);
    curve.setPen(QPen(Qt::darkGreen, 1.0));
    curve.setSamples(samples);

    for (bool antialias : { false, true }) {
        QImage image = createCanvasImage(500, 500);
        QPainter painter(&image);
        painter.setRenderHint(QPainter::Antialiasing, antialias);
        curve.draw(&painter, xMap, yMap, canvasRect);
        painter.end();

        QVERIFY(countNonBackgroundPixels(image, qRgb(255, 255, 255)) > 0);
    }
}

void DeepZoomRoundTest::testLinesStepsDotsMarkerHistogramDeepZoom()
{
    const QRectF canvasRect(0.0, 0.0, 500.0, 500.0);

    QwtScaleMap xMap;
    xMap.setPaintInterval(canvasRect.left(), canvasRect.right());
    xMap.setScaleInterval(100.0, 100.0 + 1.0e-7);

    QwtScaleMap yMap;
    yMap.setPaintInterval(canvasRect.bottom(), canvasRect.top());
    yMap.setScaleInterval(100.0, 100.0 + 1.0e-7);

    // Mapped baseline and outlier coordinates exceed 1e11.
    QVERIFY(std::abs(yMap.transform(0.0)) > 1.0e11);
    QVERIFY(std::abs(xMap.transform(0.0)) > 1.0e11);

    // Build dense samples with many points per pixel column plus extreme outliers
    // so adaptive/pixel/aggressive downsampling and closePolyline all exercise overflow paths.
    QVector< QPointF > samples;
    samples.reserve(4000);
    for (int i = 0; i < 4000; ++i) {
        const double t = static_cast< double >(i) / 3999.0;
        const double x = 100.0 + t * 1.0e-7;
        double y       = 100.0 + (0.2 + 0.6 * std::sin(t * 25.0)) * 1.0e-7;
        if (i % 500 == 0)
            y = 1.0e6;
        else if (i % 500 == 250)
            y = -1.0e6;
        samples.append(QPointF(x, y));
    }

    const QVector< QwtPlotCurve::PaintAttribute > filterModes = {
        QwtPlotCurve::FilterPointsAdaptive,
        QwtPlotCurve::FilterPointsPixel,
        QwtPlotCurve::FilterPointsAggressive
    };

    for (bool antialias : { false, true }) {
        // 1. Lines with each filter mode and filled brush (exercises closePolyline).
        for (QwtPlotCurve::PaintAttribute mode : filterModes) {
            QwtPlotCurve curve;
            curve.setStyle(QwtPlotCurve::Lines);
            curve.setPen(QPen(Qt::blue, 1.0));
            curve.setBrush(QBrush(QColor(0, 128, 255, 64)));
            curve.setBaseline(0.0);
            curve.setPaintAttribute(QwtPlotCurve::ClipPolygons, true);
            curve.setPaintAttribute(QwtPlotCurve::FilterPointsAdaptive, false);
            curve.setPaintAttribute(QwtPlotCurve::FilterPointsPixel, false);
            curve.setPaintAttribute(QwtPlotCurve::FilterPointsAggressive, false);
            curve.setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);
            curve.setPaintAttribute(QwtPlotCurve::FilterPointsMinMaxLTTB, false);
            curve.setPaintAttribute(mode, true);
            curve.setSamples(samples);

            QImage image = createCanvasImage(500, 500);
            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, antialias);
            curve.draw(&painter, xMap, yMap, canvasRect);
            painter.end();
        }

        // 2. Steps
        {
            QwtPlotCurve curve;
            curve.setStyle(QwtPlotCurve::Steps);
            curve.setPen(QPen(Qt::darkBlue, 1.0));
            curve.setBrush(QBrush(QColor(0, 0, 200, 40)));
            curve.setBaseline(0.0);
            curve.setSamples(samples);

            QImage image = createCanvasImage(500, 500);
            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, antialias);
            curve.draw(&painter, xMap, yMap, canvasRect);
            painter.end();
        }

        // 3. Dots (both standard and MinimizeMemory)
        for (bool minimizeMem : { false, true }) {
            QwtPlotCurve curve;
            curve.setStyle(QwtPlotCurve::Dots);
            curve.setPen(QPen(Qt::black, 1.0));
            curve.setPaintAttribute(QwtPlotCurve::MinimizeMemory, minimizeMem);
            curve.setSamples(samples);

            QImage image = createCanvasImage(500, 500);
            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, antialias);
            curve.draw(&painter, xMap, yMap, canvasRect);
            painter.end();
        }

        // 4. QwtPlotMarker far off-screen (> 1e11 px)
        {
            QwtPlotMarker marker;
            marker.setLineStyle(QwtPlotMarker::Cross);
            marker.setLinePen(QPen(Qt::magenta, 1.0));
            marker.setValue(0.0, 0.0);

            QImage image = createCanvasImage(500, 500);
            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, antialias);
            marker.draw(&painter, xMap, yMap, canvasRect);
            painter.end();
        }

        // 5. QwtPlotHistogram (Outline, Columns, Lines) with off-screen baseline (> 1e11 px)
        QVector< QwtIntervalSample > histSamples;
        histSamples << QwtIntervalSample(100.0 + 5.0e-8, QwtInterval(100.0 + 1.0e-8, 100.0 + 4.0e-8))
                    << QwtIntervalSample(1.0e6, QwtInterval(100.0 + 4.0e-8, 100.0 + 7.0e-8))
                    << QwtIntervalSample(-1.0e6, QwtInterval(100.0 + 7.0e-8, 100.0 + 9.0e-8));

        const QVector< QwtPlotHistogram::HistogramStyle > histStyles = {
            QwtPlotHistogram::Outline,
            QwtPlotHistogram::Columns,
            QwtPlotHistogram::Lines
        };

        for (QwtPlotHistogram::HistogramStyle style : histStyles) {
            QwtPlotHistogram hist;
            hist.setStyle(style);
            hist.setBaseline(0.0);
            hist.setPen(QPen(Qt::darkCyan, 1.0));
            hist.setBrush(QBrush(QColor(0, 180, 180, 80)));
            hist.setSamples(histSamples);

            QImage image = createCanvasImage(500, 500);
            QPainter painter(&image);
            painter.setRenderHint(QPainter::Antialiasing, antialias);
            hist.draw(&painter, xMap, yMap, canvasRect);
            painter.end();
        }
    }
}

QTEST_MAIN(DeepZoomRoundTest)
#include "tst_deep_zoom_round.moc"
