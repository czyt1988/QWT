#ifndef TEST_PLOT_PANNER_H
#define TEST_PLOT_PANNER_H

#include <QObject>

class TestPlotPanner : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testVisibleXAxisPan();
    void testHiddenXAxisPan();
    void testHiddenYAxisPan();
    void testPannerDragWithHiddenXAxis();
};

#endif
