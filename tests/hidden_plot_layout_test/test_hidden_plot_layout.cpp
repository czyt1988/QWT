/******************************************************************************
 * Qwt Widget Library
 * Unit tests for squeezed / hidden QwtPlot layout convergence
 *****************************************************************************/

#include "test_hidden_plot_layout.h"

#include <QApplication>
#include <QEvent>
#include <QLabel>
#include <QMainWindow>
#include <QPixmap>
#include <QSplitter>
#include <QTabWidget>
#include <QTest>
#include <QVBoxLayout>
#include <QWidget>

#include "qwt_legend.h"
#include "qwt_plot.h"
#include "qwt_plot_curve.h"
#include "qwt_scale_draw.h"
#include "qwt_scale_map.h"
#include "qwt_scale_widget.h"

namespace
{
class LayoutEventCounter : public QObject
{
public:
    explicit LayoutEventCounter(QObject* rootFilter = nullptr) : m_root(rootFilter)
    {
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

        if (qobject_cast< QwtPlot* >(watched) || qobject_cast< QwtScaleWidget* >(watched)) {
            if (event->type() == QEvent::LayoutRequest)
                ++layoutRequests;
            else if (event->type() == QEvent::Paint)
                ++paintEvents;
        }
        return false;
    }

    int layoutRequests { 0 };
    int paintEvents { 0 };

private:
    QObject* m_root { nullptr };
};

QwtPlot* createSqueezedMultiAxisPlot(QWidget* parent)
{
    QwtPlot* plot = new QwtPlot(parent);
    plot->setAxisVisible(QwtAxis::YRight, true);
    plot->setAxisTitle(QwtAxis::XBottom, QStringLiteral("Elapsed Time (s)"));
    plot->setAxisTitle(QwtAxis::YLeft, QStringLiteral("Process & Thread CPU Load (%)"));
    plot->setAxisTitle(QwtAxis::YRight, QStringLiteral("Resident Memory RSS (MB)"));
    plot->insertLegend(new QwtLegend(), QwtPlot::BottomLegend);

    QVector< QPointF > pts;
    pts << QPointF(0.0, 0.0) << QPointF(50.0, 75.0) << QPointF(100.0, 50.0);

    QwtPlotCurve* c1 = new QwtPlotCurve(QStringLiteral("CPU"));
    c1->setSamples(pts);
    c1->setAxes(QwtAxis::XBottom, QwtAxis::YLeft);
    c1->attach(plot);

    QwtPlotCurve* c2 = new QwtPlotCurve(QStringLiteral("Max Thread Budget (%)"));
    c2->setSamples(pts);
    c2->setAxes(QwtAxis::XBottom, QwtAxis::YLeft);
    c2->attach(plot);

    QwtPlotCurve* c3 = new QwtPlotCurve(QStringLiteral("Memory RSS (MB)"));
    c3->setSamples(pts);
    c3->setAxes(QwtAxis::XBottom, QwtAxis::YRight);
    c3->attach(plot);

    return plot;
}
}  // namespace

void TestHiddenPlotLayout::testZeroSpanScaleLengthStaysNonNegative()
{
    QwtScaleWidget horizontalScale(QwtScaleDraw::BottomScale);
    horizontalScale.setScaleDiv(QwtScaleDiv(0.0, 100.0));
    horizontalScale.resize(0, 40);
    horizontalScale.setBorderDist(10, 20);

    QVERIFY2(horizontalScale.scaleDraw()->length() >= 0.0,
             qPrintable(QStringLiteral("Horizontal scale length became negative: %1")
                            .arg(horizontalScale.scaleDraw()->length())));
    QVERIFY(horizontalScale.scaleDraw()->scaleMap().p1() <= horizontalScale.scaleDraw()->scaleMap().p2());

    int s1 = 0;
    int e1 = 0;
    horizontalScale.getBorderDistHint(s1, e1);
    horizontalScale.setBorderDist(s1, e1);

    int s2 = 0;
    int e2 = 0;
    horizontalScale.getBorderDistHint(s2, e2);
    QCOMPARE(s1, s2);
    QCOMPARE(e1, e2);

    QwtScaleWidget verticalScale(QwtScaleDraw::LeftScale);
    verticalScale.setScaleDiv(QwtScaleDiv(0.0, 100.0));
    verticalScale.resize(40, 0);
    verticalScale.setBorderDist(8, 8);
    QVERIFY2(verticalScale.scaleDraw()->length() >= 0.0,
             qPrintable(QStringLiteral("Vertical scale length became negative: %1")
                            .arg(verticalScale.scaleDraw()->length())));
}

void TestHiddenPlotLayout::testHiddenTabPlotWithTitledAxesAndLegendStaysIdle()
{
    QMainWindow window;
    window.resize(900, 600);

    QTabWidget* tabs = new QTabWidget(&window);
    window.setCentralWidget(tabs);

    QWidget* activePage = new QWidget(tabs);
    tabs->addTab(activePage, QStringLiteral("Active"));

    QWidget* hiddenPage   = new QWidget(tabs);
    QVBoxLayout* hiddenLy = new QVBoxLayout(hiddenPage);
    QwtPlot* hiddenPlot   = createSqueezedMultiAxisPlot(hiddenPage);
    hiddenLy->addWidget(hiddenPlot);
    tabs->addTab(hiddenPage, QStringLiteral("Hidden Plot"));

    window.show();
    QApplication::processEvents();
    QTest::qWait(40);

    QVERIFY(!hiddenPlot->isVisible());

    const int axes[ 3 ] = { QwtAxis::YLeft, QwtAxis::YRight, QwtAxis::XBottom };
    for (int i = 0; i < 3; ++i) {
        const QwtScaleWidget* sw = hiddenPlot->axisWidget(axes[ i ]);
        QVERIFY(sw != nullptr);
        QVERIFY2(sw->scaleDraw()->length() >= 0.0,
                 qPrintable(QStringLiteral("Axis %1 scale length is negative: %2")
                                .arg(axes[ i ])
                                .arg(sw->scaleDraw()->length())));
    }

    LayoutEventCounter spy(&window);
    qApp->installEventFilter(&spy);
    QTest::qWait(160);
    qApp->removeEventFilter(&spy);

    QCOMPARE(spy.layoutRequests, 0);
    QCOMPARE(spy.paintEvents, 0);
}

void TestHiddenPlotLayout::testCollapsedSplitterPlotStaysIdle()
{
    QWidget container;
    container.resize(800, 500);

    QVBoxLayout* rootLayout = new QVBoxLayout(&container);
    QSplitter* splitter     = new QSplitter(Qt::Horizontal, &container);
    QLabel* leftPane        = new QLabel(QStringLiteral("Wide pane"), splitter);
    QwtPlot* collapsedPlot  = createSqueezedMultiAxisPlot(splitter);
    collapsedPlot->setMinimumSize(0, 0);

    splitter->addWidget(leftPane);
    splitter->addWidget(collapsedPlot);
    splitter->setCollapsible(1, true);
    rootLayout->addWidget(splitter);

    container.show();
    QList< int > sizes;
    sizes << 800 << 0;
    splitter->setSizes(sizes);
    collapsedPlot->resize(88, 7);

    QApplication::processEvents();
    QTest::qWait(40);

    LayoutEventCounter spy(&container);
    qApp->installEventFilter(&spy);
    QTest::qWait(160);
    qApp->removeEventFilter(&spy);

    QCOMPARE(spy.layoutRequests, 0);
}

void TestHiddenPlotLayout::testHiddenPlotSettlesPendingLayoutBeforeGrabAndShow()
{
    // Verify that external scale/title updates on a polished hidden QwtPlot
    // still post a single LayoutRequest that settles before replot()/grab()/show().
    QWidget host;
    host.resize(800, 600);

    QwtPlot* plot = new QwtPlot(&host);
    plot->resize(640, 420);
    plot->hide();

    host.show();
    QApplication::processEvents();

    plot->setAxisTitle(QwtAxis::YLeft, QStringLiteral("Amplitude (V)"));
    plot->setAxisScale(QwtAxis::XBottom, 0.0, 1000.0);
    plot->setAxisScale(QwtAxis::YLeft, -50.0, 50.0);
    plot->replot();

    const QPixmap grabbed = plot->grab();
    QVERIFY(!grabbed.isNull());
    QVERIFY(plot->axisWidget(QwtAxis::XBottom)->width() > 100);
    QVERIFY(plot->axisWidget(QwtAxis::YLeft)->height() > 100);
}

QTEST_MAIN(TestHiddenPlotLayout)
