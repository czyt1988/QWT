#ifndef TEST_PLOT_TITLE_VISIBILITY_H
#define TEST_PLOT_TITLE_VISIBILITY_H

#include <QObject>

/**
 * @brief Tests for hiding a QwtPlot title without discarding its text
 */
class TestPlotTitleVisibility : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    void testDefaultVisible();
    void testHiddenTitleKeepsTextAndFreesLayoutSpace();
    void testTitleChangeWhileHidden();
    void testRendererOmitsHiddenTitle();
    void testPyPlotWrapper();
    void testFigureAlignmentFollowsTitleVisibility();
};

#endif  // TEST_PLOT_TITLE_VISIBILITY_H
