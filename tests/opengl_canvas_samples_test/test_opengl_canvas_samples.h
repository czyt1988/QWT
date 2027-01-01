#ifndef TEST_OPENGL_CANVAS_SAMPLES_H
#define TEST_OPENGL_CANVAS_SAMPLES_H

#include <QObject>
#include <QSurfaceFormat>

/**
 * @brief Tests for the surface format and sample count handling of QwtPlotOpenGLCanvas
 */
class TestOpenGlCanvasSamples : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();
    void cleanupTestCase();

    void testDefaultConstructorRespectsDefaultFormat_data();
    void testDefaultConstructorRespectsDefaultFormat();
    void testSurfaceFormatConstructor_data();
    void testSurfaceFormatConstructor();
    void testSurfaceFormatConstructorWithParent();
    void testSamplesConstructor_data();
    void testSamplesConstructor();
    void testNegativeSamples();
    void testOverloadResolution();
    void testOpenGLPaint_data();
    void testOpenGLPaint();

private:
    QSurfaceFormat m_originalDefaultFormat;
    bool m_glAvailable = false;
};

#endif
