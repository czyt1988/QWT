#ifndef TEST_HIDDEN_PLOT_LAYOUT_H
#define TEST_HIDDEN_PLOT_LAYOUT_H

#include <QObject>

class TestHiddenPlotLayout : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void testZeroSpanScaleLengthStaysNonNegative();
    void testHiddenTabPlotWithTitledAxesAndLegendStaysIdle();
    void testCollapsedSplitterPlotStaysIdle();
    void testHiddenPlotSettlesPendingLayoutBeforeGrabAndShow();
};

#endif
