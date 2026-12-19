/******************************************************************************
 * Qwt Widget Library
 * Unit tests for QwtPolarPlot layout convergence, replot coalescing, and
 * null-series safety
 *****************************************************************************/

#include "test_polar_plot_layout.h"

#include <QApplication>
#include <QEvent>
#include <QLabel>
#include <QMainWindow>
#include <QPixmap>
#include <QSplitter>
#include <QStackedWidget>
#include <QTest>
#include <QVBoxLayout>
#include <QWidget>

#include "qwt_legend.h"
#include "qwt_point_polar.h"
#include "qwt_polar_canvas.h"
#include "qwt_polar_curve.h"
#include "qwt_polar_grid.h"
#include "qwt_polar_layout.h"
#include "qwt_polar_plot.h"
#include "qwt_series_data.h"

namespace
{
class ArrayPolarSeries final : public QwtArraySeriesData< QwtPointPolar >
{
public:
    explicit ArrayPolarSeries(const QVector< QwtPointPolar >& samples)
        : QwtArraySeriesData< QwtPointPolar >(samples)
    {
    }

    QRectF boundingRect() const override
    {
        if (cachedBoundingRect.width() < 0.0)
            cachedBoundingRect = qwtBoundingRect(*this);
        return cachedBoundingRect;
    }
};

class PolarEventCounter : public QObject
{
public:
    explicit PolarEventCounter(QObject* rootFilter = nullptr) : m_root(rootFilter)
    {
    }

    void reset()
    {
        layoutRequests = 0;
        paintEvents    = 0;
        canvasPaints   = 0;
    }

    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (!watched || !event)
            return false;

        if (m_root) {
            bool insideRoot = false;
            for (QObject* p = watched; p != nullptr; p = p->parent()) {
                if (p == m_root) {
                    insideRoot = true;
                    break;
                }
            }
            if (!insideRoot)
                return false;
        }

        if (qobject_cast< QwtPolarPlot* >(watched) || qobject_cast< QwtPolarCanvas* >(watched)) {
            if (event->type() == QEvent::LayoutRequest)
                ++layoutRequests;
            else if (event->type() == QEvent::Paint) {
                ++paintEvents;
                if (qobject_cast< QwtPolarCanvas* >(watched))
                    ++canvasPaints;
            }
        }
        return false;
    }

    int layoutRequests { 0 };
    int paintEvents { 0 };
    int canvasPaints { 0 };

private:
    QObject* m_root { nullptr };
};

QwtPolarPlot* createPopulatedPolarPlot(QWidget* parent)
{
    QwtPolarPlot* plot = new QwtPolarPlot(QwtText(QStringLiteral("Polar Pattern")), parent);
    plot->setScale(QwtPolar::Azimuth, 0.0, 360.0, 30.0);
    plot->setScale(QwtPolar::Radius, -60.0, 0.0, 10.0);
    plot->insertLegend(new QwtLegend(), QwtPolarPlot::BottomLegend);

    QwtPolarGrid* grid = new QwtPolarGrid();
    grid->attach(plot);

    QVector< QwtPointPolar > pts;
    pts << QwtPointPolar(0.0, -5.0) << QwtPointPolar(90.0, -20.0) << QwtPointPolar(180.0, -12.0);

    for (int i = 0; i < 4; ++i) {
        QwtPolarCurve* curve = new QwtPolarCurve(QStringLiteral("Channel %1").arg(i + 1));
        curve->setData(new ArrayPolarSeries(pts));
        curve->setItemAttribute(QwtPolarItem::Legend, true);
        curve->attach(plot);
    }

    return plot;
}
}  // namespace

void TestPolarPlotLayout::testSingleLayoutPassOnResizeWithLegend()
{
    QMainWindow window;
    window.resize(520, 420);

    QwtPolarPlot* plot = createPopulatedPolarPlot(&window);
    window.setCentralWidget(plot);
    window.show();
    QApplication::processEvents();
    QTest::qWait(40);

    int layoutChangedCount = 0;
    QObject::connect(plot, &QwtPolarPlot::layoutChanged, [ & ]() {
        ++layoutChangedCount;
    });

    PolarEventCounter spy(&window);
    qApp->installEventFilter(&spy);

    window.resize(360, 280);
    QApplication::processEvents();
    QTest::qWait(40);

    qApp->removeEventFilter(&spy);

    QCOMPARE(layoutChangedCount, 1);
    QCOMPARE(spy.layoutRequests, 0);
}

void TestPolarPlotLayout::testHiddenPolarPlotWithLegendAndEmptyCurveStaysIdle()
{
    // Verify default radial autoscaling + drawing do not dereference nullptr
    // on a QwtPolarCurve before setData() is called, and that a hidden
    // QwtPolarPlot inside QStackedWidget produces zero idle events.
    QMainWindow window;
    window.resize(840, 560);

    QStackedWidget* stack = new QStackedWidget(&window);
    window.setCentralWidget(stack);
    stack->addWidget(new QWidget(stack));

    QwtPolarPlot* hiddenPolar = new QwtPolarPlot(QwtText(QStringLiteral("Hidden Polar")), stack);
    hiddenPolar->insertLegend(new QwtLegend(), QwtPolarPlot::BottomLegend);

    QwtPolarGrid* grid = new QwtPolarGrid();
    grid->attach(hiddenPolar);

    QwtPolarCurve* emptyCurve = new QwtPolarCurve(QStringLiteral("Empty Curve"));
    emptyCurve->setItemAttribute(QwtPolarItem::Legend, true);
    emptyCurve->attach(hiddenPolar);
    QCOMPARE(emptyCurve->dataSize(), static_cast< size_t >(0));
    QVERIFY(!emptyCurve->boundingInterval(QwtPolar::ScaleRadius).isValid());

    stack->addWidget(hiddenPolar);

    window.show();
    hiddenPolar->replot();
    QApplication::processEvents();
    QTest::qWait(40);

    QVERIFY(!hiddenPolar->isVisible());

    PolarEventCounter spy(&window);
    qApp->installEventFilter(&spy);

    hiddenPolar->replot();
    hiddenPolar->replot();
    QTest::qWait(150);

    qApp->removeEventFilter(&spy);

    QCOMPARE(spy.layoutRequests, 0);
    QCOMPARE(spy.paintEvents, 0);
}

void TestPolarPlotLayout::testSqueezedSplitterPolarPlotKeepsNonNegativeCanvas()
{
    QWidget container;
    container.resize(800, 500);

    QVBoxLayout* rootLayout = new QVBoxLayout(&container);
    QSplitter* splitter     = new QSplitter(Qt::Horizontal, &container);
    QLabel* leftPane        = new QLabel(QStringLiteral("Telemetry Controls"), splitter);
    QwtPolarPlot* polarPlot = createPopulatedPolarPlot(splitter);
    polarPlot->setMinimumSize(0, 0);

    splitter->addWidget(leftPane);
    splitter->addWidget(polarPlot);
    splitter->setCollapsible(1, true);
    rootLayout->addWidget(splitter);

    container.show();
    QList< int > sizes;
    sizes << 760 << 40;
    splitter->setSizes(sizes);
    polarPlot->resize(80, 24);

    QApplication::processEvents();
    QTest::qWait(40);

    const QRectF cr = polarPlot->plotLayout()->canvasRect();
    QVERIFY2(cr.width() >= 0.0 && cr.height() >= 0.0,
             qPrintable(QStringLiteral("Negative canvasRect on squeezed QwtPolarPlot: %1x%2")
                            .arg(cr.width())
                            .arg(cr.height())));

    PolarEventCounter spy(&container);
    qApp->installEventFilter(&spy);
    QTest::qWait(150);
    qApp->removeEventFilter(&spy);

    QCOMPARE(spy.layoutRequests, 0);
    QCOMPARE(spy.paintEvents, 0);
}

void TestPolarPlotLayout::testBurstAutoReplotCoalescesAndImmediatePaintWorks()
{
    QMainWindow window;
    window.resize(480, 420);

    QwtPolarPlot* plot = createPopulatedPolarPlot(&window);
    plot->setAutoReplot(true);
    window.setCentralWidget(plot);
    window.show();
    QApplication::processEvents();
    QTest::qWait(40);

    PolarEventCounter spy(&window);
    qApp->installEventFilter(&spy);

    // Six consecutive property updates within a single event-loop turn
    plot->setAzimuthOrigin(0.25);
    plot->setScale(QwtPolar::Azimuth, 0.0, 360.0, 45.0);
    plot->setScale(QwtPolar::Radius, -80.0, 0.0, 20.0);
    plot->setScaleMaxMinor(QwtPolar::Azimuth, 3);
    plot->setScaleMaxMajor(QwtPolar::Radius, 8);  // unchanged value: must not trigger autoRefresh
    plot->setPlotBackground(QColor(250, 250, 252));

    // Before returning to the event loop, zero synchronous canvas paints occurred
    QCOMPARE(spy.canvasPaints, 0);

    QApplication::processEvents();
    QCOMPARE(spy.canvasPaints, 1);

    // Opt-in ImmediatePaint must still paint synchronously inside replot()
    spy.reset();
    plot->canvas()->setPaintAttribute(QwtPolarCanvas::ImmediatePaint, true);
    plot->replot();
    QCOMPARE(spy.canvasPaints, 1);

    qApp->removeEventFilter(&spy);
}

void TestPolarPlotLayout::testUnzoomRestoresSquareCanvasAndHiddenGrabSettlesLayout()
{
    QMainWindow window;
    window.resize(640, 360);

    QwtPolarPlot* plot = createPopulatedPolarPlot(&window);
    window.setCentralWidget(plot);
    window.show();
    QApplication::processEvents();

    plot->zoom(QwtPointPolar(45.0, -20.0), 0.5);
    QVERIFY(plot->canvas()->width() > plot->canvas()->height());

    plot->unzoom();
    QCOMPARE(plot->canvas()->width(), plot->canvas()->height());

    // Hidden plot with newly added legend item settles layout before grab()
    QWidget host;
    host.resize(640, 480);
    QwtPolarPlot* hiddenPlot = createPopulatedPolarPlot(&host);
    hiddenPlot->resize(520, 400);
    hiddenPlot->hide();
    host.show();
    QApplication::processEvents();

    QwtPolarCurve* extraCurve = new QwtPolarCurve(QStringLiteral("Extra Beam"));
    extraCurve->setItemAttribute(QwtPolarItem::Legend, true);
    extraCurve->attach(hiddenPlot);
    hiddenPlot->replot();

    const QPixmap snap = hiddenPlot->grab();
    QVERIFY(!snap.isNull());
    QVERIFY(hiddenPlot->legend()->height() > 10);
}

QTEST_MAIN(TestPolarPlotLayout)
