/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#ifndef TEST_PICKER_TEXT_COLUMNS_H
#define TEST_PICKER_TEXT_COLUMNS_H

#include <QObject>

/**
 * @brief Test class for the multi column layout of the QwtPlotSeriesDataPicker tracker text
 * @details The tests cover the plain layout computation (calculateTextColumnLayout()) and
 *          the real picker inside a short plot with a lot of series, where the rows have to
 *          be arranged in several columns instead of being clipped.
 */
class TestPickerTextColumns : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    // Everything fits into a single column
    void testSingleColumnWhenEverythingFits();
    // A short area with a lot of rows needs several columns
    void testColumnsWhenAreaIsTooShort();
    // The column count is limited by the width of the area
    void testWidthLimitReducesColumns();
    // Rows that cannot be shown at all are reported instead of squeezed in
    void testOverflowReportsLeftOutRows();
    // The maximum number of columns is respected
    void testMaxColumns();
    // A short plot with a lot of series arranges the tracker text in columns
    void testPickerInShortPlot();
    // The tracker box always stays inside of the pick area
    void testTrackerRectStaysInsidePickArea();
    // Render a preview of the plain and of the column layout (writes PNG files)
    void testRenderPreview();
};

#endif  // TEST_PICKER_TEXT_COLUMNS_H