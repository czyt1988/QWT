#ifndef TEST_GL_CANVAS_DPR_H
#define TEST_GL_CANVAS_DPR_H

#include <QObject>

/**
 * @brief Regression tests for the device pixel ratio reported by the OpenGL canvas
 */
class TestGlCanvasDpr : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testPainterSeesCanvasDevicePixelRatio();
};

#endif
