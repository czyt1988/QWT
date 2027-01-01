#include "test_opengl_canvas_samples.h"

#include <QApplication>
#include <QElapsedTimer>
#include <QImage>
#include <QOpenGLContext>
#include <QOpenGLFramebufferObject>
#include <QOpenGLFunctions>
#include <QSurfaceFormat>
#include <QtTest>

#include <type_traits>

#include <qwt_plot.h>
#include <qwt_plot_item.h>
#include <qwt_plot_opengl_canvas.h>
#include <qwt_scale_map.h>

static_assert(std::is_constructible<QwtPlotOpenGLCanvas>::value,
              "QwtPlotOpenGLCanvas must be default constructible");
static_assert(std::is_constructible<QwtPlotOpenGLCanvas, QwtPlot*>::value,
              "QwtPlotOpenGLCanvas must be constructible from a parent plot");
static_assert(std::is_constructible<QwtPlotOpenGLCanvas, const QSurfaceFormat&>::value,
              "QwtPlotOpenGLCanvas must be constructible from a surface format");
static_assert(std::is_constructible<QwtPlotOpenGLCanvas, const QSurfaceFormat&, QwtPlot*>::value,
              "QwtPlotOpenGLCanvas must be constructible from a surface format and a parent plot");
static_assert(std::is_constructible<QwtPlotOpenGLCanvas, int>::value,
              "QwtPlotOpenGLCanvas must be constructible from a sample count");
static_assert(std::is_constructible<QwtPlotOpenGLCanvas, int, QwtPlot*>::value,
              "QwtPlotOpenGLCanvas must be constructible from a sample count and a parent plot");

namespace
{
/*
    Restores QSurfaceFormat::defaultFormat() when the scope is left, also when
    a test returns early because of a failed check or QSKIP.
 */
class DefaultFormatGuard
{
public:
    DefaultFormatGuard()
        : m_format(QSurfaceFormat::defaultFormat())
    {
    }

    ~DefaultFormatGuard()
    {
        QSurfaceFormat::setDefaultFormat(m_format);
    }

    DefaultFormatGuard(const DefaultFormatGuard&) = delete;
    DefaultFormatGuard& operator=(const DefaultFormatGuard&) = delete;

private:
    QSurfaceFormat m_format;
};

struct ProbeState
{
    bool painted = false;
    bool glQueryDone = false;
    int glSamples = -1;
    int glMaxSamples = 0;
};

/*
    Records the sample count of the framebuffer the painter renders into. When
    the backing store is active (the default), this is the internal FBO of the
    canvas, whose sample count cannot be read through format() after the widget
    has been initialized.
 */
class FboSampleProbeItem : public QwtPlotItem
{
public:
    explicit FboSampleProbeItem(ProbeState* state)
        : QwtPlotItem(QStringLiteral("FBO sample probe"))
        , m_state(state)
    {
        setZ(10000.0);
        setItemAttribute(QwtPlotItem::Legend, false);
    }

    int rtti() const override
    {
        return QwtPlotItem::Rtti_PlotUserItem;
    }

    void draw(QPainter*, const QwtScaleMap&, const QwtScaleMap&, const QRectF&) const override
    {
        if (!m_state || m_state->painted)
            return;

        m_state->painted = true;

        QOpenGLContext* context = QOpenGLContext::currentContext();
        if (!context || context->isOpenGLES())
            return;

        QOpenGLFunctions* functions = context->functions();

        GLint samples = -1;
        GLint maxSamples = 0;
        functions->glGetIntegerv(GL_SAMPLES, &samples);
        functions->glGetIntegerv(GL_MAX_SAMPLES, &maxSamples);

        m_state->glSamples = samples;
        m_state->glMaxSamples = maxSamples;
        m_state->glQueryDone = true;
    }

private:
    ProbeState* m_state;
};
}

void TestOpenGlCanvasSamples::initTestCase()
{
    m_originalDefaultFormat = QSurfaceFormat::defaultFormat();

    QOpenGLContext probe;
    m_glAvailable = probe.create();
}

void TestOpenGlCanvasSamples::cleanupTestCase()
{
    QVERIFY2(QSurfaceFormat::defaultFormat() == m_originalDefaultFormat,
             "QSurfaceFormat::defaultFormat() was not restored by the tests");
}

void TestOpenGlCanvasSamples::testDefaultConstructorRespectsDefaultFormat_data()
{
    QTest::addColumn<int>("samples");

    QTest::newRow("0x") << 0;
    QTest::newRow("2x") << 2;
    QTest::newRow("4x") << 4;
}

void TestOpenGlCanvasSamples::testDefaultConstructorRespectsDefaultFormat()
{
    QFETCH(int, samples);

    DefaultFormatGuard guard;

    QSurfaceFormat format = QSurfaceFormat::defaultFormat();
    format.setSamples(samples);
    QSurfaceFormat::setDefaultFormat(format);

    QwtPlotOpenGLCanvas canvas;

    // The default constructor must inherit defaultFormat() instead of enforcing 4x MSAA.
    QCOMPARE(canvas.format().samples(), samples);
    QVERIFY(canvas.parentWidget() == nullptr);
    QCOMPARE(QSurfaceFormat::defaultFormat().samples(), samples);
}

void TestOpenGlCanvasSamples::testSurfaceFormatConstructor_data()
{
    QTest::addColumn<int>("samples");
    QTest::addColumn<int>("depthBufferSize");

    QTest::newRow("0x") << 0 << 16;
    QTest::newRow("2x") << 2 << 24;
    QTest::newRow("4x") << 4 << 32;
}

void TestOpenGlCanvasSamples::testSurfaceFormatConstructor()
{
    QFETCH(int, samples);
    QFETCH(int, depthBufferSize);

    QSurfaceFormat format;
    format.setSamples(samples);
    format.setDepthBufferSize(depthBufferSize);

    QwtPlotOpenGLCanvas canvas(format);

    // The explicit format must be taken over unchanged.
    QCOMPARE(canvas.format().samples(), samples);
    QCOMPARE(canvas.format().depthBufferSize(), depthBufferSize);
    QVERIFY(canvas.parentWidget() == nullptr);
}

void TestOpenGlCanvasSamples::testSurfaceFormatConstructorWithParent()
{
    QwtPlot plot;

    QSurfaceFormat format;
    format.setSamples(2);
    format.setDepthBufferSize(24);

    QwtPlotOpenGLCanvas canvas(format, &plot);

    QVERIFY(canvas.parentWidget() == &plot);
    QCOMPARE(canvas.format().samples(), 2);
    QCOMPARE(canvas.format().depthBufferSize(), 24);
}

void TestOpenGlCanvasSamples::testSamplesConstructor_data()
{
    QTest::addColumn<int>("defaultSamples");
    QTest::addColumn<int>("samples");

    QTest::newRow("0x_over_4x") << 4 << 0;
    QTest::newRow("2x_over_4x") << 4 << 2;
    QTest::newRow("4x_over_0x") << 0 << 4;
    QTest::newRow("0x_over_0x") << 0 << 0;
    QTest::newRow("2x_over_2x") << 2 << 2;
    QTest::newRow("4x_over_4x") << 4 << 4;
}

void TestOpenGlCanvasSamples::testSamplesConstructor()
{
    QFETCH(int, defaultSamples);
    QFETCH(int, samples);

    DefaultFormatGuard guard;

    QSurfaceFormat defaultFormat = QSurfaceFormat::defaultFormat();
    defaultFormat.setSamples(defaultSamples);
    defaultFormat.setDepthBufferSize(24);
    QSurfaceFormat::setDefaultFormat(defaultFormat);

    QwtPlotOpenGLCanvas canvas(samples);

    // Only the sample count is changed, all other format settings are kept.
    QCOMPARE(canvas.format().samples(), samples);
    QCOMPARE(canvas.format().depthBufferSize(), 24);
    QCOMPARE(QSurfaceFormat::defaultFormat().samples(), defaultSamples);
    QVERIFY(canvas.parentWidget() == nullptr);
}

void TestOpenGlCanvasSamples::testNegativeSamples()
{
    // Negative values are normalized like in the upstream implementation.
    QwtPlotOpenGLCanvas minusOne(-1);
    QCOMPARE(minusOne.format().samples(), -1);

    QwtPlotOpenGLCanvas minusTwo(-2);
    QCOMPARE(minusTwo.format().samples(), -1);

    QwtPlotOpenGLCanvas minusHundred(-100);
    QCOMPARE(minusHundred.format().samples(), -1);

    // The explicit format constructor keeps the format as it has been passed.
    QSurfaceFormat format;
    format.setSamples(-4);
    QwtPlotOpenGLCanvas fromFormat(format);
    QCOMPARE(fromFormat.format().samples(), -4);
}

void TestOpenGlCanvasSamples::testOverloadResolution()
{
    DefaultFormatGuard guard;

    QSurfaceFormat defaultFormat = QSurfaceFormat::defaultFormat();
    defaultFormat.setSamples(2);
    QSurfaceFormat::setDefaultFormat(defaultFormat);

    // Default constructor: parent-less canvas inheriting the default format.
    QwtPlotOpenGLCanvas defaultCanvas;
    QVERIFY(defaultCanvas.parentWidget() == nullptr);
    QCOMPARE(defaultCanvas.format().samples(), 2);

    /*
        A literal 0 selects the int constructor (exact match) instead of a null
        QwtPlot*. With a default format of 2x samples, samples=0 proves that the
        int constructor has been called.
     */
    QwtPlotOpenGLCanvas zeroCanvas(0);
    QVERIFY(zeroCanvas.parentWidget() == nullptr);
    QCOMPARE(zeroCanvas.format().samples(), 0);

    // nullptr selects the QwtPlot* constructor and keeps the default format.
    QwtPlotOpenGLCanvas nullCanvas(nullptr);
    QVERIFY(nullCanvas.parentWidget() == nullptr);
    QCOMPARE(nullCanvas.format().samples(), 2);

    // QwtPlot* selects the pointer constructor and keeps the default format.
    QwtPlot plot;
    QwtPlotOpenGLCanvas plotCanvas(&plot);
    QVERIFY(plotCanvas.parentWidget() == &plot);
    QCOMPARE(plotCanvas.format().samples(), 2);

    // QSurfaceFormat selects the format constructor.
    QSurfaceFormat format;
    format.setSamples(4);
    format.setDepthBufferSize(24);
    QwtPlotOpenGLCanvas formatCanvas(format);
    QVERIFY(formatCanvas.parentWidget() == nullptr);
    QCOMPARE(formatCanvas.format().samples(), 4);
    QCOMPARE(formatCanvas.format().depthBufferSize(), 24);

    // QSurfaceFormat and parent plot.
    QwtPlot formatPlot;
    QwtPlotOpenGLCanvas formatPlotCanvas(format, &formatPlot);
    QVERIFY(formatPlotCanvas.parentWidget() == &formatPlot);
    QCOMPARE(formatPlotCanvas.format().samples(), 4);

    // int samples and parent plot: can override the default format.
    QwtPlot samplesPlot;
    QwtPlotOpenGLCanvas samplesPlotCanvas(4, &samplesPlot);
    QVERIFY(samplesPlotCanvas.parentWidget() == &samplesPlot);
    QCOMPARE(samplesPlotCanvas.format().samples(), 4);

    // int samples and an explicit null parent.
    QwtPlotOpenGLCanvas samplesNullCanvas(0, nullptr);
    QVERIFY(samplesNullCanvas.parentWidget() == nullptr);
    QCOMPARE(samplesNullCanvas.format().samples(), 0);
}

void TestOpenGlCanvasSamples::testOpenGLPaint_data()
{
    QTest::addColumn<int>("samples");
    QTest::addColumn<bool>("useDefaultFormat");

    QTest::newRow("samples_0x") << 0 << false;
    QTest::newRow("samples_2x") << 2 << false;
    QTest::newRow("samples_4x") << 4 << false;
    QTest::newRow("default_format_0x") << 0 << true;
    QTest::newRow("default_format_2x") << 2 << true;
    QTest::newRow("default_format_4x") << 4 << true;
}

void TestOpenGlCanvasSamples::testOpenGLPaint()
{
    QFETCH(int, samples);
    QFETCH(bool, useDefaultFormat);

    if (!m_glAvailable)
        QSKIP("no OpenGL context available on this platform");

    DefaultFormatGuard guard;

    if (useDefaultFormat) {
        QSurfaceFormat format = QSurfaceFormat::defaultFormat();
        format.setSamples(samples);
        QSurfaceFormat::setDefaultFormat(format);
    }

    ProbeState state;

    QwtPlot plot;
    QwtPlotOpenGLCanvas* canvas = useDefaultFormat
        ? new QwtPlotOpenGLCanvas()
        : new QwtPlotOpenGLCanvas(samples);

    // Before the widget is initialized format() returns the requested format.
    QCOMPARE(canvas->format().samples(), samples);

    plot.setCanvas(canvas);
    plot.resize(200, 150);

    // QwtPlot owns the item and deletes it in its destructor.
    auto* probe = new FboSampleProbeItem(&state);
    probe->attach(&plot);

    plot.show();

    QElapsedTimer timer;
    timer.start();
    while (!state.painted && timer.elapsed() < 5000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
        QTest::qWait(10);
    }

    if (!state.painted) {
        QOpenGLContext* context = canvas->context();
        if (!context || !context->isValid()) {
            // Avoid waiting for the timeout again in the remaining rows.
            m_glAvailable = false;
            QSKIP("no OpenGL context available on this platform");
        }
        QFAIL("QwtPlotOpenGLCanvas did not paint a frame");
    }

    QVERIFY(canvas->context() != nullptr);
    QVERIFY(canvas->context()->isValid());

    // Once initialized, format() returns the format of the actual GL context.
    // QOpenGLWidget moves multisampling into its FBOs, so the requested sample
    // count is no longer visible there.
    QVERIFY(canvas->format() == canvas->context()->format());

    // Resize after the first frame to exercise backing store recreation.
    canvas->resize(240, 180);
    QTest::qWait(50);
    QCoreApplication::processEvents(QEventLoop::AllEvents, 10);

    const QImage image = canvas->grabFramebuffer();
    if (image.isNull())
        QSKIP("QOpenGLWidget::grabFramebuffer() is not supported on this platform");

    const qreal dpr = canvas->devicePixelRatioF();
    const QSize expectedSize(qRound(canvas->width() * dpr), qRound(canvas->height() * dpr));
    QCOMPARE(image.size(), expectedSize);

    /*
        The backing store is enabled by default. When it is active, the probe
        item is drawn into the internal FBO, so GL_SAMPLES reports the actual
        sample count of that FBO - the value tracked by numFBOSamples.
     */
    const bool backingStoreActive = canvas->testPaintAttribute(QwtPlotOpenGLCanvas::BackingStore)
        && QOpenGLFramebufferObject::hasOpenGLFramebufferBlit();

    if (backingStoreActive && !canvas->context()->isOpenGLES()) {
        QVERIFY2(state.glQueryDone, "the backing store FBO sample probe was not executed");

        if (state.glSamples < 0 || (samples > 0 && state.glMaxSamples <= 0))
            QSKIP("the OpenGL implementation does not report MSAA support");

        if (samples == 0) {
            QCOMPARE(state.glSamples, 0);
        } else {
            const int expectedSamples = qMin(samples, state.glMaxSamples);
            QVERIFY2(state.glSamples >= expectedSamples,
                     qPrintable(QStringLiteral("backing store FBO has %1 samples, expected at least %2")
                                    .arg(state.glSamples)
                                    .arg(expectedSamples)));
            QVERIFY2(state.glSamples <= state.glMaxSamples,
                     qPrintable(QStringLiteral("backing store FBO has %1 samples, more than the supported %2")
                                    .arg(state.glSamples)
                                    .arg(state.glMaxSamples)));
        }
    }
}

QTEST_MAIN(TestOpenGlCanvasSamples)
