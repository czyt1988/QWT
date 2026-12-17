#ifndef TEST_POLAR_PLOT_LAYOUT_H
#define TEST_POLAR_PLOT_LAYOUT_H

#include <QObject>

class TestPolarPlotLayout : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testSingleLayoutPassOnResizeWithLegend();
    void testHiddenPolarPlotWithLegendAndEmptyCurveStaysIdle();
    void testSqueezedSplitterPolarPlotKeepsNonNegativeCanvas();
    void testBurstAutoReplotCoalescesAndImmediatePaintWorks();
    void testUnzoomRestoresSquareCanvasAndHiddenGrabSettlesLayout();
};

#endif
