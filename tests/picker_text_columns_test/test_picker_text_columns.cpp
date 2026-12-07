/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#include "test_picker_text_columns.h"
#include <QApplication>
#include <QDir>
#include <QImage>
#include <QPainter>
#include <QPolygonF>
#include <QTest>
#include <QtMath>
#include <QwtPlot>
#include <QwtPlotCurve>
#include <QwtPlotSeriesDataPicker>

namespace
{
// Picker that exposes the protected drawing entry point, so a preview can be rendered
// without a real overlay widget
class PreviewPicker : public QwtPlotSeriesDataPicker
{
public:
    explicit PreviewPicker(QWidget* canvas) : QwtPlotSeriesDataPicker(canvas)
    {
    }
    using QwtPlotSeriesDataPicker::drawTracker;
};

// Fill the plot with sine like curves, named like the series of a real chart
void populatePlot(QwtPlot& plot, int curveCount)
{
    for (int i = 0; i < curveCount; ++i) {
        QwtPlotCurve* curve = new QwtPlotCurve(QStringLiteral("压缩机%1目标频率").arg(i + 1));
        QPolygonF samples;
        for (int x = 0; x <= 100; ++x) {
            samples << QPointF(x, 10.0 + (i % 7) * 4.0 + qSin(x / 7.0 + i) * 3.0);
        }
        curve->setSamples(samples);
        curve->attach(&plot);
    }
    plot.setAxisScale(QwtPlot::yLeft, 0.0, 50.0);
    plot.replot();
}

// Create a picker in the middle of the canvas of the plot
void placePicker(QwtPlot& plot, PreviewPicker& picker)
{
    picker.setEnabled(true);
    picker.setTrackerMode(QwtPicker::AlwaysOn);
    // A point size is converted with the DPI of the platform, a pixel size is not, so the
    // row height of the tracker text stays the same on every screen.
    QFont font = QApplication::font();
    font.setPixelSize(10);
    picker.setTrackerFont(font);
    picker.setTrackerPosition(QPoint(plot.canvas()->width() / 2, plot.canvas()->height() / 2));
}

// Render the canvas of the plot with the tracker overlay painted on top; the overlay is
// clipped to the canvas, exactly like the overlay widget of a real picker
QImage renderCanvasWithTracker(QwtPlot& plot, PreviewPicker& picker)
{
    QWidget* canvas = plot.canvas();
    QImage image(canvas->size(), QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);

    QPainter painter(&image);
    canvas->render(&painter, QPoint(), QRegion(), QWidget::DrawChildren);
    painter.setClipRect(QRect(QPoint(0, 0), canvas->size()));
    // The overlay widget paints with the tracker font of the picker
    painter.setFont(picker.trackerFont());
    picker.drawTracker(&painter);
    painter.end();
    return image;
}
}  // namespace

void TestPickerTextColumns::testSingleColumnWhenEverythingFits()
{
    const QVector< qreal > rowWidths { 100.0, 90.0, 110.0, 95.0, 100.0 };
    const QwtPlotSeriesDataPicker::TextColumnLayout layout =
        QwtPlotSeriesDataPicker::calculateTextColumnLayout(rowWidths, 14.0, 12.0, QSizeF(400.0, 200.0), 4);

    QCOMPARE(layout.columns, 1);
    QCOMPARE(layout.rowsPerColumn, 5);
    QCOMPARE(layout.visibleRows, 5);
    QCOMPARE(layout.hiddenRows, 0);
    QCOMPARE(layout.width, 110.0);
    QCOMPARE(layout.height, 70.0);
}

void TestPickerTextColumns::testColumnsWhenAreaIsTooShort()
{
    QVector< qreal > rowWidths;
    for (int i = 0; i < 30; ++i) {
        rowWidths.append(100.0);
    }
    // 7 rows fit into one column of 100 pixels, so 30 rows need more than one column
    const QwtPlotSeriesDataPicker::TextColumnLayout layout =
        QwtPlotSeriesDataPicker::calculateTextColumnLayout(rowWidths, 14.0, 12.0, QSizeF(400.0, 100.0), 4);

    QCOMPARE(layout.columns, 3);
    QCOMPARE(layout.rowsPerColumn, 7);
    QCOMPARE(layout.visibleRows, 20);
    QCOMPARE(layout.hiddenRows, 10);
    QVERIFY(layout.height <= 100.0);
    QVERIFY(layout.width <= 400.0);
}

void TestPickerTextColumns::testWidthLimitReducesColumns()
{
    QVector< qreal > rowWidths;
    for (int i = 0; i < 30; ++i) {
        rowWidths.append(100.0);
    }
    // Three columns would be 324 pixels wide, the area only offers 250
    const QwtPlotSeriesDataPicker::TextColumnLayout layout =
        QwtPlotSeriesDataPicker::calculateTextColumnLayout(rowWidths, 14.0, 12.0, QSizeF(250.0, 100.0), 4);

    QCOMPARE(layout.columns, 2);
    QCOMPARE(layout.visibleRows, 13);
    QCOMPARE(layout.hiddenRows, 17);
    QVERIFY(layout.width <= 250.0);
}

void TestPickerTextColumns::testOverflowReportsLeftOutRows()
{
    QVector< qreal > rowWidths;
    for (int i = 0; i < 30; ++i) {
        // A single row is wider than the area, so no column arrangement can show everything
        rowWidths.append(300.0);
    }
    const QwtPlotSeriesDataPicker::TextColumnLayout layout =
        QwtPlotSeriesDataPicker::calculateTextColumnLayout(rowWidths, 14.0, 12.0, QSizeF(250.0, 100.0), 4);

    QCOMPARE(layout.columns, 1);
    QCOMPARE(layout.visibleRows, 6);
    QCOMPARE(layout.hiddenRows, 24);
    QVERIFY(layout.visibleRows + layout.hiddenRows == rowWidths.size());
    QVERIFY(layout.width <= 250.0);
}

void TestPickerTextColumns::testMaxColumns()
{
    QVector< qreal > rowWidths;
    for (int i = 0; i < 30; ++i) {
        rowWidths.append(100.0);
    }
    const QwtPlotSeriesDataPicker::TextColumnLayout layout =
        QwtPlotSeriesDataPicker::calculateTextColumnLayout(rowWidths, 14.0, 12.0, QSizeF(400.0, 100.0), 2);

    QCOMPARE(layout.columns, 2);
    QCOMPARE(layout.visibleRows, 13);
    QCOMPARE(layout.hiddenRows, 17);
}

void TestPickerTextColumns::testPickerInShortPlot()
{
    QwtPlot plot;
    // The columns are limited by the height of the canvas, so the plot has to be short,
    // but wide enough for several columns with the font of the platform. The offscreen
    // plugin used by the CI has no font directory at all and draws every glyph as a box,
    // which makes a row about twice as wide as a row of a real font, so a wide canvas
    // keeps the test independent of the font metrics.
    plot.resize(1000, 190);
    plot.show();
    QApplication::processEvents();
    populatePlot(plot, 24);

    PreviewPicker picker(plot.canvas());
    placePicker(plot, picker);

    QVERIFY2(picker.featurePoints().size() >= 20, "the picker did not pick the series of the plot");

    // The plot is too short for one column of 24 rows
    QVERIFY2(picker.textColumnCount() >= 2,
             qPrintable(QStringLiteral("expected several columns, got %1").arg(picker.textColumnCount())));

    const QFont font = picker.trackerFont();
    const QRect rect = picker.trackerRect(font);
    QVERIFY(!rect.isEmpty());
    QVERIFY(plot.canvas()->rect().contains(rect));
    QVERIFY(rect.height() <= plot.canvas()->height());

    // A tall plot, or a disabled layout, keeps the plain single column text
    picker.setTextColumnLayoutEnabled(false);
    QCOMPARE(picker.textColumnCount(), 1);
    picker.setTextColumnLayoutEnabled(true);
    QVERIFY(picker.textColumnCount() >= 2);
}

void TestPickerTextColumns::testTrackerRectStaysInsidePickArea()
{
    QwtPlot plot;
    plot.resize(260, 120);
    plot.show();
    QApplication::processEvents();
    // Far more series than a 120 pixel high canvas can show
    populatePlot(plot, 60);

    PreviewPicker picker(plot.canvas());
    placePicker(plot, picker);
    // Move the cursor to the border, the box must not leave the canvas
    picker.setTrackerPosition(QPoint(plot.canvas()->width() / 2, plot.canvas()->height() - 2));

    const QRect rect = picker.trackerRect(picker.trackerFont());
    QVERIFY(!rect.isEmpty());
    QVERIFY2(plot.canvas()->rect().contains(rect), qPrintable(QStringLiteral("tracker rect %1,%2 %3x%4")
                                                             .arg(rect.x())
                                                             .arg(rect.y())
                                                             .arg(rect.width())
                                                             .arg(rect.height())));
}

void TestPickerTextColumns::testRenderPreview()
{
    QwtPlot plot;
    // Wide enough for several columns with the box font of the offscreen plugin, the
    // rows are arranged by the height of this canvas (see testPickerInShortPlot())
    plot.resize(1000, 220);
    plot.show();
    QApplication::processEvents();
    populatePlot(plot, 28);

    PreviewPicker picker(plot.canvas());
    placePicker(plot, picker);

    const QString outputDir = QDir(QCoreApplication::applicationDirPath()).filePath(QStringLiteral("picker-preview"));
    QDir().mkpath(outputDir);

    // Plain layout: the rows do not fit and the trailing ones are clipped
    picker.setTextColumnLayoutEnabled(false);
    const QImage plain = renderCanvasWithTracker(plot, picker);
    const QString plainFile = QDir(outputDir).filePath(QStringLiteral("picker-text-plain.png"));
    QVERIFY2(plain.save(plainFile), qPrintable(plainFile));

    // Column layout: the same rows, arranged in columns
    picker.setTextColumnLayoutEnabled(true);
    QVERIFY(picker.textColumnCount() >= 2);
    const QwtPlotSeriesDataPicker::TextColumnLayout layout = picker.textColumnLayout();
    qInfo() << "canvas" << plot.canvas()->size() << "rows" << (picker.featurePoints().size() + 1)
            << "columns" << layout.columns << "rowsPerColumn" << layout.rowsPerColumn << "visible"
            << layout.visibleRows << "hidden" << layout.hiddenRows << "size" << layout.width << layout.height;
    const QImage columns = renderCanvasWithTracker(plot, picker);
    const QString columnsFile = QDir(outputDir).filePath(QStringLiteral("picker-text-columns.png"));
    QVERIFY2(columns.save(columnsFile), qPrintable(columnsFile));

    // The two renderings must differ, and the column layout must keep every row inside
    QVERIFY(plain != columns);

    // A canvas that is too small even for the columns: the rows that do not fit are
    // reported instead of being squeezed into the box
    plot.resize(452, 96);
    QApplication::processEvents();
    picker.setTrackerPosition(QPoint(plot.canvas()->width() / 2, plot.canvas()->height() / 2));
    const QwtPlotSeriesDataPicker::TextColumnLayout overflowLayout = picker.textColumnLayout();
    QVERIFY2(overflowLayout.hiddenRows > 0, "expected rows that do not fit");
    QVERIFY(plot.canvas()->rect().contains(picker.trackerRect(picker.trackerFont())));
    const QImage overflow = renderCanvasWithTracker(plot, picker);
    const QString overflowFile = QDir(outputDir).filePath(QStringLiteral("picker-text-overflow.png"));
    QVERIFY2(overflow.save(overflowFile), qPrintable(overflowFile));

    qInfo() << "preview written to" << outputDir;
}

QTEST_MAIN(TestPickerTextColumns)
#include "test_picker_text_columns.moc"