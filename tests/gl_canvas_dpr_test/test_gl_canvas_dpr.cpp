#include "test_gl_canvas_dpr.h"

#include <QApplication>
#include <QOpenGLContext>
#include <QPainter>
#include <QtMath>
#include <QtTest>

#include <qwt_painter.h>
#include <qwt_plot.h>
#include <qwt_plot_item.h>
#include <qwt_plot_opengl_canvas.h>
#include <qwt_scale_map.h>

namespace
{
struct ProbeState
{
    bool painted = false;
    qreal deviceDpr = 0.0;
    qreal qwtDpr = 0.0;
    qreal worldScaleX = 0.0;
    qreal deviceScaleX = 0.0;
};

/*
    Records the state of the painter that QwtPlot uses for the canvas items.
    QwtPointMapper, and therefore the curve reductions and rounding, compute
    their device-pixel budgets from QwtPainter::devicePixelRatio( painter->device() ).
 */
class DprProbeItem : public QwtPlotItem
{
public:
    explicit DprProbeItem(ProbeState* state)
        : QwtPlotItem(QStringLiteral("dpr probe"))
        , m_state(state)
    {
        setZ(10000.0);
        setItemAttribute(QwtPlotItem::Legend, false);
    }

    int rtti() const override
    {
        return QwtPlotItem::Rtti_PlotUserItem;
    }

    void draw(QPainter* painter, const QwtScaleMap&, const QwtScaleMap&, const QRectF&) const override
    {
        if (!m_state || !painter)
            return;

        const QPaintDevice* device = painter->device();
        m_state->painted = true;
        m_state->deviceDpr = device ? device->devicePixelRatioF() : 0.0;
        m_state->qwtDpr = QwtPainter::devicePixelRatio(device);
        m_state->worldScaleX = painter->transform().m11();
        m_state->deviceScaleX = painter->deviceTransform().m11();
    }

private:
    ProbeState* m_state;
};
}

void TestGlCanvasDpr::testPainterSeesCanvasDevicePixelRatio()
{
    ProbeState state;

    QwtPlot plot;
    auto* canvas = new QwtPlotOpenGLCanvas();
    plot.setCanvas(canvas);
    plot.resize(320, 240);

    // QwtPlot owns its attached items and deletes them in its destructor.
    auto* probe = new DprProbeItem(&state);
    probe->attach(&plot);
    plot.show();

    for (int i = 0; i < 100 && !state.painted; i++) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
        QTest::qWait(10);
    }

    if (!state.painted) {
        QOpenGLContext* context = canvas->context();
        if (!context || !context->isValid())
            QSKIP("no OpenGL context available on this platform");
        QFAIL("QwtPlotOpenGLCanvas did not paint a frame");
    }

    const qreal expectedDpr = canvas->devicePixelRatioF();
    QVERIFY(expectedDpr > 0.0);

    const QByteArray scaleFactor = qgetenv("QWT_TEST_SCALE_FACTOR");
    if (!scaleFactor.isEmpty()) {
        const qreal configured = scaleFactor.toDouble();
        QVERIFY2(qAbs(expectedDpr - configured) < 0.01,
                 qPrintable(QStringLiteral("QT_SCALE_FACTOR=%1 but canvas DPR is %2")
                                .arg(configured)
                                .arg(expectedDpr)));
    }

    QVERIFY2(qAbs(state.deviceDpr - expectedDpr) < 0.01,
             qPrintable(QStringLiteral("painter device DPR %1 differs from canvas DPR %2")
                            .arg(state.deviceDpr)
                            .arg(expectedDpr)));
    QVERIFY2(qAbs(state.qwtDpr - expectedDpr) < 0.01,
             qPrintable(QStringLiteral("QwtPainter::devicePixelRatio() returned %1, expected %2")
                            .arg(state.qwtDpr)
                            .arg(expectedDpr)));

    /*
        The ratio must live on the paint device. Keeping a manual painter scale
        would multiply the logical canvas geometry by the ratio a second time.
     */
    QVERIFY2(qAbs(state.worldScaleX - 1.0) < 1e-6,
             qPrintable(QStringLiteral("unexpected world scale %1").arg(state.worldScaleX)));
    QVERIFY2(qAbs(state.deviceScaleX - expectedDpr) < 0.01,
             qPrintable(QStringLiteral("device scale %1 does not match DPR %2")
                            .arg(state.deviceScaleX)
                            .arg(expectedDpr)));
}

int main(int argc, char* argv[])
{
    /*
        QT_SCALE_FACTOR must be set before QApplication is constructed.
        CTest registers one process per ratio (see CMakeLists.txt).
     */
    const QByteArray scaleFactor = qgetenv("QWT_TEST_SCALE_FACTOR");
    if (!scaleFactor.isEmpty())
        qputenv("QT_SCALE_FACTOR", scaleFactor);

    QApplication app(argc, argv);

    TestGlCanvasDpr test;
    return QTest::qExec(&test, argc, argv);
}
