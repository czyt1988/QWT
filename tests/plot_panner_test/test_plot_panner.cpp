/******************************************************************************
 * Qwt Widget Library
 * Unit tests for pixel-accurate panning with hidden axes
 *****************************************************************************/

#include "test_plot_panner.h"

#include <QApplication>
#include <QTest>

#include "qwt_axis.h"
#include "qwt_plot.h"
#include "qwt_plot_curve.h"
#include "qwt_plot_panner.h"
#include "qwt_scale_map.h"

#include <cmath>

namespace
{
QwtPlot* createPlot(bool xVisible, bool yVisible)
{
    QwtPlot* plot = new QwtPlot();
    plot->resize(720, 520);

    QwtPlotCurve* curve = new QwtPlotCurve();
    QVector< QPointF > samples;
    samples << QPointF(0.0, -50.0) << QPointF(50.0, 0.0) << QPointF(100.0, 50.0);
    curve->setSamples(samples);
    curve->attach(plot);

    plot->setAxisScale(QwtAxis::XBottom, 0.0, 100.0);
    plot->setAxisScale(QwtAxis::YLeft, -50.0, 50.0);
    plot->setAxisVisible(QwtAxis::XBottom, xVisible);
    plot->setAxisVisible(QwtAxis::YLeft, yVisible);

    plot->show();
    (void)QTest::qWaitForWindowExposed(plot);
    plot->replot();
    QApplication::processEvents();

    return plot;
}

void verifyPanRange(QwtPlot* plot, QwtAxisId axis, const QPoint& offset, const char* description)
{
    const QwtScaleMap before        = plot->canvasMap(axis);
    const double pixels             = QwtAxis::isXAxis(axis) ? offset.x() : offset.y();
    const double expectedScaleShift = -pixels * (before.s2() - before.s1()) / (before.p2() - before.p1());

    plot->panCanvas(offset);
    plot->updateAxes();

    const QwtScaleMap after = plot->canvasMap(axis);
    const double scaleShift = after.s1() - before.s1();
    QVERIFY2(std::fabs(scaleShift - expectedScaleShift) <= 1.0e-6,
             qPrintable(QStringLiteral("%1: expected range shift %2, got %3")
                            .arg(QString::fromLatin1(description))
                            .arg(expectedScaleShift)
                            .arg(scaleShift)));
}

void verifyPixelShift(const QwtScaleMap& before,
                      const QwtScaleMap& after,
                      double probeValue,
                      double expectedPixels,
                      const char* description)
{
    const double actualPixels = after.transform(probeValue) - before.transform(probeValue);
    const double error        = std::fabs(actualPixels - expectedPixels);
    QVERIFY2(error <= 0.01,
             qPrintable(QStringLiteral("%1: expected %2 px, got %3 px")
                            .arg(QString::fromLatin1(description))
                            .arg(expectedPixels)
                            .arg(actualPixels)));
}
}

void TestPlotPanner::testVisibleXAxisPan()
{
    QwtPlot* plot = createPlot(true, true);
    verifyPanRange(plot, QwtAxis::XBottom, QPoint(40, 0), "visible x axis");
    delete plot;
}

void TestPlotPanner::testHiddenXAxisPan()
{
    QwtPlot* plot = createPlot(false, true);
    verifyPanRange(plot, QwtAxis::XBottom, QPoint(40, 0), "hidden x axis");
    delete plot;
}

void TestPlotPanner::testHiddenYAxisPan()
{
    QwtPlot* plot = createPlot(true, false);
    verifyPanRange(plot, QwtAxis::YLeft, QPoint(0, 30), "hidden y axis");
    delete plot;
}

void TestPlotPanner::testPannerDragWithHiddenXAxis()
{
    QwtPlot* plot         = createPlot(false, true);
    QwtPlotPanner* panner = new QwtPlotPanner(plot->canvas());
    panner->setEnabled(true);

    const QPoint start       = plot->canvas()->rect().center();
    const QPoint end         = start + QPoint(40, 0);
    const QwtScaleMap before = plot->canvasMap(QwtAxis::XBottom);

    QTest::mousePress(plot->canvas(), Qt::LeftButton, Qt::NoModifier, start);
    QTest::mouseMove(plot->canvas(), end, 10);
    QTest::mouseRelease(plot->canvas(), Qt::LeftButton, Qt::NoModifier, end);
    QApplication::processEvents();

    const QwtScaleMap after = plot->canvasMap(QwtAxis::XBottom);
    verifyPixelShift(before, after, 50.0, 40.0, "panner drag with hidden x axis");
    delete plot;
}

QTEST_MAIN(TestPlotPanner)
