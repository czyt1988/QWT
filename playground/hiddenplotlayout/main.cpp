/******************************************************************************
 * Qwt Widget Library
 * Reproducer for idle QEvent::LayoutRequest loop on hidden/squeezed QwtPlot
 *****************************************************************************/

#include <QApplication>
#include <QElapsedTimer>
#include <QEvent>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QSplitter>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <cstdio>

#include "qwt_legend.h"
#include "qwt_plot.h"
#include "qwt_plot_curve.h"
#include "qwt_plot_grid.h"
#include "qwt_scale_draw.h"
#include "qwt_scale_widget.h"

namespace
{
class PlotEventMonitor : public QObject
{
public:
    explicit PlotEventMonitor(QObject* parent = nullptr) : QObject(parent)
    {
    }

    void reset()
    {
        layoutRequests = 0;
        paintEvents    = 0;
    }

    bool eventFilter(QObject* watched, QEvent* event) override
    {
        if (!active || !watched || !event)
            return false;

        if (qobject_cast< QwtPlot* >(watched) || qobject_cast< QwtScaleWidget* >(watched)) {
            if (event->type() == QEvent::LayoutRequest)
                ++layoutRequests;
            else if (event->type() == QEvent::Paint)
                ++paintEvents;
        }
        return false;
    }

    bool active { false };
    int layoutRequests { 0 };
    int paintEvents { 0 };
};

QwtPlot* createMultiAxisTitledPlot(QWidget* parent)
{
    QwtPlot* plot = new QwtPlot(parent);
    plot->setCanvasBackground(Qt::white);
    plot->setAxisVisible(QwtAxis::YRight, true);
    plot->setAxisTitle(QwtAxis::XBottom, QStringLiteral("Elapsed Time (s)"));
    plot->setAxisTitle(QwtAxis::YLeft, QStringLiteral("Process & Thread CPU Load (%)"));
    plot->setAxisTitle(QwtAxis::YRight, QStringLiteral("Resident Memory RSS (MB)"));

    QwtPlotGrid* grid = new QwtPlotGrid();
    grid->attach(plot);

    QVector< QPointF > cpuSamples;
    QVector< QPointF > budgetSamples;
    QVector< QPointF > rssSamples;
    for (int i = 0; i <= 40; ++i) {
        const double t = i * 0.25;
        cpuSamples.push_back(QPointF(t, 25.0 + 15.0 * (i % 3)));
        budgetSamples.push_back(QPointF(t, 40.0 + 10.0 * (i % 2)));
        rssSamples.push_back(QPointF(t, 180.0 + i * 1.5));
    }

    QwtPlotCurve* cpuCurve = new QwtPlotCurve(QStringLiteral("Process CPU (%)"));
    cpuCurve->setPen(QColor(37, 99, 235), 2.0);
    cpuCurve->setSamples(cpuSamples);
    cpuCurve->setAxes(QwtAxis::XBottom, QwtAxis::YLeft);
    cpuCurve->attach(plot);

    QwtPlotCurve* budgetCurve = new QwtPlotCurve(QStringLiteral("Max Thread Budget (%)"));
    budgetCurve->setPen(QColor(217, 119, 6), 1.8);
    budgetCurve->setSamples(budgetSamples);
    budgetCurve->setAxes(QwtAxis::XBottom, QwtAxis::YLeft);
    budgetCurve->attach(plot);

    QwtPlotCurve* rssCurve = new QwtPlotCurve(QStringLiteral("Memory RSS (MB)"));
    rssCurve->setPen(QColor(5, 150, 105), 2.0);
    rssCurve->setSamples(rssSamples);
    rssCurve->setAxes(QwtAxis::XBottom, QwtAxis::YRight);
    rssCurve->attach(plot);

    plot->insertLegend(new QwtLegend(), QwtPlot::BottomLegend);
    return plot;
}

QString formatPlotDiagnostics(const QString& label, const QwtPlot* plot)
{
    if (!plot)
        return QString();

    QStringList parts;
    parts << QStringLiteral("%1: visible=%2 size=%3x%4")
                 .arg(label)
                 .arg(plot->isVisible() ? QStringLiteral("true") : QStringLiteral("false"))
                 .arg(plot->width())
                 .arg(plot->height());

    const int axes[ 3 ]        = { QwtAxis::YLeft, QwtAxis::YRight, QwtAxis::XBottom };
    const char* axisNames[ 3 ] = { "YLeft", "YRight", "XBottom" };
    for (int i = 0; i < 3; ++i) {
        const QwtScaleWidget* sw = plot->axisWidget(axes[ i ]);
        if (!sw || !plot->isAxisVisible(axes[ i ]))
            continue;
        parts << QStringLiteral("  %1: rect=%2x%3 borderDist=(%4,%5) scaleLen=%6")
                     .arg(QLatin1String(axisNames[ i ]))
                     .arg(sw->width())
                     .arg(sw->height())
                     .arg(sw->startBorderDist())
                     .arg(sw->endBorderDist())
                     .arg(sw->scaleDraw()->length(), 0, 'f', 1);
    }
    return parts.join(QLatin1Char('\n'));
}
}  // namespace

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    const bool verifyMode = app.arguments().contains(QStringLiteral("--verify"));

    PlotEventMonitor monitor;
    app.installEventFilter(&monitor);

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("Qwt Hidden / Squeezed Plot Layout Loop Reproducer"));
    window.resize(920, 600);

    QTabWidget* tabs = new QTabWidget(&window);
    window.setCentralWidget(tabs);

    // Tab 0 (initially visible): live event-rate monitor.
    // Leaving Tab 1 unshown keeps its QwtPlot at the initial 200x200 size while
    // polishing the widget tree, so its 3 titled axes + BottomLegend exceed 200x200
    // and produce zero-span scale rectangles.
    QWidget* overviewPage   = new QWidget(tabs);
    QVBoxLayout* overviewLy = new QVBoxLayout(overviewPage);

    QLabel* descriptionLabel = new QLabel(
        QStringLiteral(
            "Startup state: Tab 1 holds an unshown 200x200 QwtPlot with 3 titled axes "
            "(YLeft, YRight, XBottom) and a BottomLegend. Its axis/legend demands exceed "
            "200x200, squeezing the scale rects to 0 px.\n\n"
            "Before the fix, QwtScaleWidget::layoutScale() passed a negative backbone length "
            "into QwtScaleDraw::setLength(), inverting scaleMap() and oscillating borderDist "
            "inside QwtPlot::doLayout(), which continuously posted QEvent::LayoutRequest at "
            "100% of one CPU core while completely idle."),
        overviewPage);
    descriptionLabel->setWordWrap(true);
    overviewLy->addWidget(descriptionLabel);

    QLabel* metricsLabel = new QLabel(QStringLiteral("Measuring idle event rate..."), overviewPage);
    metricsLabel->setStyleSheet(
        QStringLiteral("QLabel { font-family: monospace; padding: 10px; background: #f8fafc; border: 1px solid #cbd5e1; }"));
    overviewLy->addWidget(metricsLabel);
    overviewLy->addStretch(1);
    tabs->addTab(overviewPage, QStringLiteral("0. Idle Event Monitor (Active at Startup)"));

    // Tab 1 (initially hidden): reproduces the startup 100% CPU loop immediately on window.show()
    QWidget* hiddenTabPage   = new QWidget(tabs);
    QVBoxLayout* hiddenTabLy = new QVBoxLayout(hiddenTabPage);
    QwtPlot* hiddenTabPlot   = createMultiAxisTitledPlot(hiddenTabPage);
    hiddenTabLy->addWidget(hiddenTabPlot);
    tabs->addTab(hiddenTabPage, QStringLiteral("1. Hidden Multi-Axis Plot + Legend"));

    // Tab 2: interactive QSplitter allowing a plot to be collapsed to 0 px width
    QWidget* splitterPage   = new QWidget(tabs);
    QVBoxLayout* splitterLy = new QVBoxLayout(splitterPage);
    QSplitter* splitter     = new QSplitter(Qt::Horizontal, splitterPage);
    QLabel* sidePanel       = new QLabel(QStringLiteral("Drag splitter handle right to collapse the plot ->"), splitter);
    QwtPlot* splitterPlot   = createMultiAxisTitledPlot(splitter);
    splitter->addWidget(sidePanel);
    splitter->addWidget(splitterPlot);
    QPushButton* collapseBtn = new QPushButton(QStringLiteral("Collapse Plot Pane to 0 px"), splitterPage);
    QObject::connect(collapseBtn, &QPushButton::clicked, splitter, [ splitter ]() {
        QList< int > sizes;
        sizes << 800 << 0;
        splitter->setSizes(sizes);
    });
    splitterLy->addWidget(collapseBtn);
    splitterLy->addWidget(splitter, 1);
    tabs->addTab(splitterPage, QStringLiteral("2. Collapsible Splitter Plot"));

    window.show();

    if (verifyMode) {
        // Drain initial polish and startup events, then sample 250 ms of idle event loop.
        QTimer::singleShot(80, &app, [ & ]() {
            monitor.reset();
            monitor.active = true;
        });

        QTimer::singleShot(330, &app, [ & ]() {
            monitor.active = false;

            bool nonNegativeLengths = true;
            const int axes[ 3 ]     = { QwtAxis::YLeft, QwtAxis::YRight, QwtAxis::XBottom };
            for (int i = 0; i < 3; ++i) {
                const QwtScaleWidget* sw = hiddenTabPlot->axisWidget(axes[ i ]);
                if (sw && sw->scaleDraw()->length() < 0.0)
                    nonNegativeLengths = false;
            }

            std::printf("Idle 250 ms sample: layoutRequests=%d paintEvents=%d nonNegativeLengths=%s\n%s\n",
                        monitor.layoutRequests,
                        monitor.paintEvents,
                        nonNegativeLengths ? "true" : "false",
                        formatPlotDiagnostics(QStringLiteral("hiddenTabPlot"), hiddenTabPlot).toUtf8().constData());
            std::fflush(stdout);

            const bool ok = (monitor.layoutRequests == 0) && (monitor.paintEvents == 0) && nonNegativeLengths;
            app.exit(ok ? 0 : 1);
        });

        return app.exec();
    }

    QTimer* sampleTimer = new QTimer(&window);
    sampleTimer->setInterval(500);
    QObject::connect(sampleTimer, &QTimer::timeout, &window, [ & ]() {
        const int reqPerSec   = monitor.layoutRequests * 2;
        const int paintPerSec = monitor.paintEvents * 2;
        monitor.reset();

        const QString report =
            QStringLiteral("Qwt idle rate: LayoutRequest = %1 / s | Paint = %2 / s\n\n%3\n\n%4")
                .arg(reqPerSec)
                .arg(paintPerSec)
                .arg(formatPlotDiagnostics(QStringLiteral("Tab 1 Plot"), hiddenTabPlot))
                .arg(formatPlotDiagnostics(QStringLiteral("Tab 2 Splitter Plot"), splitterPlot));
        metricsLabel->setText(report);
    });
    monitor.active = true;
    sampleTimer->start();

    return app.exec();
}
