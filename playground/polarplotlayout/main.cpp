/******************************************************************************
 * Qwt Widget Library
 * Reproducer for redundant LayoutRequest / repaint churn and squeezed geometry
 * on QwtPolarPlot
 *****************************************************************************/

#include <QApplication>
#include <QEvent>
#include <QLabel>
#include <QMainWindow>
#include <QPushButton>
#include <QSplitter>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <cmath>
#include <cstdio>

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

class PolarEventMonitor : public QObject
{
public:
    explicit PolarEventMonitor(QObject* parent = nullptr) : QObject(parent)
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

        if (qobject_cast< QwtPolarPlot* >(watched) || qobject_cast< QwtPolarCanvas* >(watched)) {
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

QwtPolarPlot* createPolarAntennaPlot(QWidget* parent, bool includePendingEmptyCurve)
{
    QwtPolarPlot* plot = new QwtPolarPlot(QwtText(QStringLiteral("2D Polar Radiation Pattern")), parent);
    plot->setPlotBackground(Qt::white);
    plot->setScale(QwtPolar::Azimuth, 0.0, 360.0, 30.0);
    plot->setScale(QwtPolar::Radius, -60.0, 0.0, 10.0);

    QwtPolarGrid* grid = new QwtPolarGrid();
    grid->attach(plot);

    QVector< QwtPointPolar > mainSamples;
    QVector< QwtPointPolar > auxSamples;
    for (int deg = 0; deg <= 360; deg += 3) {
        const double rad  = deg * (3.14159265358979323846 / 180.0);
        const double main = -40.0 + 40.0 * std::abs(std::cos(2.0 * rad));
        const double aux  = -45.0 + 30.0 * std::abs(std::sin(rad));
        mainSamples.push_back(QwtPointPolar(static_cast< double >(deg), main));
        auxSamples.push_back(QwtPointPolar(static_cast< double >(deg), aux));
    }

    QwtPolarCurve* mainCurve = new QwtPolarCurve(QStringLiteral("Main Lobe (dB)"));
    mainCurve->setPen(QPen(QColor(2, 132, 199), 2.0));
    mainCurve->setData(new ArrayPolarSeries(mainSamples));
    mainCurve->setItemAttribute(QwtPolarItem::Legend, true);
    mainCurve->attach(plot);

    QwtPolarCurve* auxCurve = new QwtPolarCurve(QStringLiteral("Guard Channel (dB)"));
    auxCurve->setPen(QPen(QColor(217, 119, 6), 1.6));
    auxCurve->setData(new ArrayPolarSeries(auxSamples));
    auxCurve->setItemAttribute(QwtPolarItem::Legend, true);
    auxCurve->attach(plot);

    if (includePendingEmptyCurve) {
        QwtPolarCurve* pendingCurve = new QwtPolarCurve(QStringLiteral("Pending Telemetry Stream"));
        pendingCurve->setItemAttribute(QwtPolarItem::Legend, true);
        pendingCurve->attach(plot);
    }

    plot->insertLegend(new QwtLegend(), QwtPolarPlot::BottomLegend);
    return plot;
}

QString formatPolarDiagnostics(const QString& label, const QwtPolarPlot* plot)
{
    if (!plot)
        return QString();

    const QRectF cr = plot->plotLayout()->canvasRect();
    return QStringLiteral("%1: visible=%2 plot=%3x%4 canvasRect=%5x%6 canvasWidget=%7x%8")
        .arg(label)
        .arg(plot->isVisible() ? QStringLiteral("true") : QStringLiteral("false"))
        .arg(plot->width())
        .arg(plot->height())
        .arg(cr.width(), 0, 'f', 1)
        .arg(cr.height(), 0, 'f', 1)
        .arg(plot->canvas()->width())
        .arg(plot->canvas()->height());
}
}  // namespace

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    const bool verifyMode = app.arguments().contains(QStringLiteral("--verify"));

    PolarEventMonitor monitor;
    app.installEventFilter(&monitor);

    QMainWindow window;
    window.setWindowTitle(QStringLiteral("QwtPolarPlot Layout & Replot Coalescing Monitor"));
    window.resize(920, 600);

    QTabWidget* tabs = new QTabWidget(&window);
    window.setCentralWidget(tabs);

    QWidget* overviewPage   = new QWidget(tabs);
    QVBoxLayout* overviewLy = new QVBoxLayout(overviewPage);

    QLabel* descriptionLabel = new QLabel(
        QStringLiteral(
            "Startup state: Tab 1 holds an unshown QwtPolarPlot with title, BottomLegend, "
            "and an initially empty telemetry curve; Tab 2 holds a collapsible QSplitter "
            "QwtPolarPlot.\n\n"
            "Verifies zero idle LayoutRequest/Paint churn, single-pass resize layout with "
            "QwtLegend, coalesced QwtPolarCanvas::replot() updates, and non-negative "
            "canvasRect dimensions when squeezed."),
        overviewPage);
    descriptionLabel->setWordWrap(true);
    overviewLy->addWidget(descriptionLabel);

    QLabel* metricsLabel = new QLabel(QStringLiteral("Measuring idle event rate..."), overviewPage);
    metricsLabel->setStyleSheet(
        QStringLiteral("QLabel { font-family: monospace; padding: 10px; background: #f8fafc; border: 1px solid #cbd5e1; }"));
    overviewLy->addWidget(metricsLabel);
    overviewLy->addStretch(1);
    tabs->addTab(overviewPage, QStringLiteral("0. Idle Event Monitor"));

    QWidget* hiddenPage      = new QWidget(tabs);
    QVBoxLayout* hiddenLy    = new QVBoxLayout(hiddenPage);
    QwtPolarPlot* hiddenPlot = createPolarAntennaPlot(hiddenPage, true);
    hiddenLy->addWidget(hiddenPlot);
    tabs->addTab(hiddenPage, QStringLiteral("1. Hidden Polar Plot + Legend"));

    QWidget* splitterPage      = new QWidget(tabs);
    QVBoxLayout* splitterLy    = new QVBoxLayout(splitterPage);
    QSplitter* splitter        = new QSplitter(Qt::Horizontal, splitterPage);
    QLabel* sidePanel          = new QLabel(QStringLiteral("Drag handle right to squeeze polar plot ->"), splitter);
    QwtPolarPlot* splitterPlot = createPolarAntennaPlot(splitter, false);
    splitterPlot->setMinimumSize(0, 0);
    splitter->addWidget(sidePanel);
    splitter->addWidget(splitterPlot);
    QPushButton* squeezeBtn = new QPushButton(QStringLiteral("Squeeze Polar Pane to 80x30"), splitterPage);
    QObject::connect(squeezeBtn, &QPushButton::clicked, splitterPlot, [ splitter, splitterPlot ]() {
        QList< int > sizes;
        sizes << 820 << 80;
        splitter->setSizes(sizes);
        splitterPlot->resize(80, 30);
    });
    splitterLy->addWidget(squeezeBtn);
    splitterLy->addWidget(splitter, 1);
    tabs->addTab(splitterPage, QStringLiteral("2. Squeezed Splitter Polar Plot"));

    window.show();
    hiddenPlot->replot();

    if (verifyMode) {
        QTimer::singleShot(80, &app, [ & ]() {
            splitterPlot->resize(80, 30);
            hiddenPlot->replot();
            monitor.reset();
            monitor.active = true;
        });

        QTimer::singleShot(330, &app, [ & ]() {
            monitor.active = false;
            const QRectF squeezedCr = splitterPlot->plotLayout()->canvasRect();
            const bool nonNegative  = (squeezedCr.width() >= 0.0) && (squeezedCr.height() >= 0.0);

            std::printf("Idle 250 ms sample: layoutRequests=%d paintEvents=%d nonNegativeCanvas=%s\n%s\n%s\n",
                        monitor.layoutRequests,
                        monitor.paintEvents,
                        nonNegative ? "true" : "false",
                        formatPolarDiagnostics(QStringLiteral("hiddenPlot"), hiddenPlot).toUtf8().constData(),
                        formatPolarDiagnostics(QStringLiteral("splitterPlot"), splitterPlot).toUtf8().constData());
            std::fflush(stdout);

            const bool ok = (monitor.layoutRequests == 0) && (monitor.paintEvents == 0) && nonNegative;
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

        metricsLabel->setText(
            QStringLiteral("QwtPolar idle rate: LayoutRequest = %1 / s | Paint = %2 / s\n\n%3\n%4")
                .arg(reqPerSec)
                .arg(paintPerSec)
                .arg(formatPolarDiagnostics(QStringLiteral("Tab 1 Polar"), hiddenPlot))
                .arg(formatPolarDiagnostics(QStringLiteral("Tab 2 Splitter Polar"), splitterPlot)));
    });
    monitor.active = true;
    sampleTimer->start();

    return app.exec();
}
