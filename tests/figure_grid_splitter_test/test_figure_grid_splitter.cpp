/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2026   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#include "test_figure_grid_splitter.h"

// Qt
#include <QApplication>
#include <QEvent>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPen>
#include <QSignalSpy>
#include <QWidget>
#include <QtGlobal>

// qwt
#include "qwt_figure.h"
#include "qwt_figure_grid.h"
#include "qwt_figure_grid_splitter.h"
#include "qwt_plot.h"

namespace
{
// Supported tolerance for the computed track ratios
const double RATIO_EPSILON = 1e-6;
}  // namespace

void TestFigureGridSplitter::init()
{
    m_figure = new QwtFigure();
    m_figure->resize(400, 300);

    QVERIFY(m_figure->enableGrid(2, 2));
    m_grid = m_figure->grid();
    QVERIFY(m_grid != nullptr);

    // Equal tracks: both dividers sit exactly in the middle of the figure
    m_grid->setRowSizes(QVector< qreal >() << 0.5 << 0.5);
    m_grid->setColumnSizes(QVector< qreal >() << 0.5 << 0.5);
    m_grid->setSpacing(0.0, 0.0);

    m_topPlot         = new QwtPlot();
    m_bottomLeftPlot  = new QwtPlot();
    m_bottomRightPlot = new QwtPlot();

    m_figure->addAxes(m_topPlot, 0, 0, 1, 2);  // spans both columns
    m_figure->addAxes(m_bottomLeftPlot, 1, 0);
    m_figure->addAxes(m_bottomRightPlot, 1, 1);

    m_figure->setGridEditable(true);
    QVERIFY(m_figure->isGridEditable());

    m_splitter = m_figure->findChild< QwtFigureGridSplitter* >();
    QVERIFY(m_splitter != nullptr);
    QCOMPARE(m_splitter->hitWidth(), 4);
    // The cheap virtual boundary line is the default preview
    QCOMPARE(m_splitter->dragPreviewMode(), QwtFigureGridSplitter::BoundaryLine);
    QCOMPARE(boundaryLineWidget(), nullptr);

    // The geometry of the cells is needed for the hit test and the cursor target.
    // A top-level QwtFigure grows to the minimum size of its layout and the
    // platform decides when that layout request is flushed (the offscreen plugin
    // of a headless CI answers synchronously, a window system may defer it). Settle
    // the geometry here, so a deferred request cannot resize the figure in the
    // middle of a gesture - that would make the hit test and the boundary line
    // disagree about where the divider is.
    m_figure->show();
    QApplication::processEvents();
    m_figure->resize(m_figure->size().expandedTo(m_figure->minimumSizeHint()));
    QApplication::processEvents();
}

void TestFigureGridSplitter::cleanup()
{
    delete m_figure;
    m_figure          = nullptr;
    m_grid            = nullptr;
    m_splitter        = nullptr;
    m_topPlot         = nullptr;
    m_bottomLeftPlot  = nullptr;
    m_bottomRightPlot = nullptr;
    QApplication::processEvents();
}

bool TestFigureGridSplitter::sendMouseEvent(QWidget* receiver,
                                            QEvent::Type type,
                                            const QPoint& pos,
                                            Qt::MouseButton button,
                                            Qt::MouseButtons buttons)
{
    QMouseEvent event(type, QPointF(pos), QPointF(receiver->mapToGlobal(pos)), button, buttons, Qt::NoModifier);
    QApplication::sendEvent(receiver, &event);
    return event.isAccepted();
}

bool TestFigureGridSplitter::pressAt(const QPoint& pos)
{
    return sendMouseEvent(m_figure, QEvent::MouseButtonPress, pos, Qt::LeftButton, Qt::LeftButton);
}

bool TestFigureGridSplitter::dragTo(const QPoint& pos)
{
    return sendMouseEvent(m_figure, QEvent::MouseMove, pos, Qt::NoButton, Qt::LeftButton);
}

bool TestFigureGridSplitter::releaseAt(const QPoint& pos)
{
    return sendMouseEvent(m_figure, QEvent::MouseButtonRelease, pos, Qt::LeftButton, Qt::NoButton);
}

bool TestFigureGridSplitter::escape()
{
    QKeyEvent event(QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier);
    QApplication::sendEvent(m_figure, &event);
    return event.isAccepted();
}

bool TestFigureGridSplitter::sendSimpleEvent(QWidget* receiver, QEvent::Type type)
{
    QEvent event(type);
    QApplication::sendEvent(receiver, &event);
    return event.isAccepted();
}

double TestFigureGridSplitter::columnAt(int index) const
{
    const QVector< qreal > sizes = m_grid->columnSizes();
    return (index >= 0 && index < sizes.size()) ? sizes.at(index) : -1.0;
}

double TestFigureGridSplitter::rowAt(int index) const
{
    const QVector< qreal > sizes = m_grid->rowSizes();
    return (index >= 0 && index < sizes.size()) ? sizes.at(index) : -1.0;
}

QWidget* TestFigureGridSplitter::boundaryLineWidget() const
{
    if (!m_figure) {
        return nullptr;
    }
    return m_figure->findChild< QWidget* >(QStringLiteral("QwtFigureGridBoundaryLine"));
}

/**
 * @brief A divider is hit exactly up to hitWidth pixels on both sides
 */
void TestFigureGridSplitter::testBandHitRange()
{
    const int dividerX = qRound(0.5 * m_figure->width());
    const int dividerY = qRound(0.5 * m_figure->height());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const int midX     = dividerX / 2;

    // Column divider: 4 pixels are inside the band, 5 pixels are outside
    QVERIFY2(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX + 4, midY), Qt::NoButton, Qt::NoButton),
             "divider + hitWidth must be inside the band");
    QVERIFY2(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX - 4, midY), Qt::NoButton, Qt::NoButton),
             "divider - hitWidth must be inside the band");
    QVERIFY2(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX + 5, midY), Qt::NoButton, Qt::NoButton),
             "divider + hitWidth + 1 must be outside the band");
    QVERIFY2(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX - 5, midY), Qt::NoButton, Qt::NoButton),
             "divider - hitWidth - 1 must be outside the band");

    // Row divider: same range on the Y axis
    QVERIFY2(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(midX, dividerY + 4), Qt::NoButton, Qt::NoButton),
             "row divider + hitWidth must be inside the band");
    QVERIFY2(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(midX, dividerY + 5), Qt::NoButton, Qt::NoButton),
             "row divider + hitWidth + 1 must be outside the band");

    // A custom hit width applies to the next hover event
    m_splitter->setHitWidth(2);
    QVERIFY(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX + 3, midY), Qt::NoButton, Qt::NoButton));
    QVERIFY(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX + 2, midY), Qt::NoButton, Qt::NoButton));
    m_splitter->setHitWidth(4);
}

/**
 * @brief A track boundary covered by a spanning member is not a draggable divider
 *
 * The top plot spans both columns, so the column boundary runs through its
 * interior and no member is split there: dragging it cannot change any visible
 * geometry. The divider is only exposed in the lower half between the two
 * single-cell plots; hovering the spanning plot itself must leave the cursor
 * alone and must not consume the event.
 */
void TestFigureGridSplitter::testSpanningMemberHidesCoveredDivider()
{
    const int dividerX = qRound(0.5 * m_figure->width());
    const int dividerY = qRound(0.5 * m_figure->height());
    const int upperY   = dividerY / 2;
    const int lowerY   = dividerY + (m_figure->height() - dividerY) / 2;

    QList< Qt::CursorShape > shapes;
    connect(m_splitter, &QwtFigureGridSplitter::hoverChanged, this, [ &shapes ](Qt::CursorShape shape) {
        shapes.append(shape);
    });

    // Covered by the spanning top plot: not a divider
    QVERIFY2(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX, upperY), Qt::NoButton, Qt::NoButton),
             "a column divider covered by a spanning member must not consume hover");
    QVERIFY2(shapes.isEmpty(), "a covered divider must not report a split cursor");
    QVERIFY2(!pressAt(QPoint(dividerX, upperY)), "a covered divider must not start a drag");
    QVERIFY(!m_splitter->isDragging());

    // Exposed between the two single-cell plots: a real divider
    QVERIFY2(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX, lowerY), Qt::NoButton, Qt::NoButton),
             "the exposed part of the same divider must consume hover");
    QCOMPARE(shapes.size(), 1);
    QCOMPARE(shapes.last(), Qt::SplitHCursor);

    // The row boundary between the spanning top plot and the lower plots is exposed
    QVERIFY2(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX / 2, dividerY), Qt::NoButton, Qt::NoButton),
             "a row divider between two members must consume hover");
    QCOMPARE(shapes.size(), 2);
    QCOMPARE(shapes.last(), Qt::SplitVCursor);

    // Leave the bands so the cursor is restored before the captured list dies
    QVERIFY(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX / 2, upperY), Qt::NoButton, Qt::NoButton));
    QCOMPARE(shapes.size(), 3);
    QCOMPARE(shapes.last(), Qt::ArrowCursor);
    disconnect(m_splitter, &QwtFigureGridSplitter::hoverChanged, this, nullptr);
}

/**
 * @brief A row boundary hidden by a vertically spanning member is not draggable
 *
 * This is the shape of the analysis templates: one column with tall subplots
 * spanning several row tracks. The lower plot covers rows 2-3, so the track
 * boundary at 75% runs through its bottom axis area without being a seam
 * between two subplots. Only the boundary at 50% between the two plots is real.
 */
void TestFigureGridSplitter::testSpanningMemberHidesCoveredRowDivider()
{
    QwtFigure figure;
    figure.resize(300, 400);
    QVERIFY(figure.enableGrid(4, 1));
    QwtPlot* topPlot    = new QwtPlot();
    QwtPlot* bottomPlot = new QwtPlot();
    figure.addAxes(topPlot, 0, 0, 2, 1);     // rows 0-1
    figure.addAxes(bottomPlot, 2, 0, 2, 1);  // rows 2-3, covers the 75% boundary
    figure.setGridEditable(true);
    QwtFigureGridSplitter* splitter = figure.findChild< QwtFigureGridSplitter* >();
    QVERIFY(splitter != nullptr);

    figure.show();
    QApplication::processEvents();
    figure.resize(figure.size().expandedTo(figure.minimumSizeHint()));
    QApplication::processEvents();

    const int x        = figure.width() / 4;
    const int exposedY = qRound(0.5 * figure.height());
    const int coveredY = qRound(0.75 * figure.height());

    QList< Qt::CursorShape > shapes;
    connect(splitter, &QwtFigureGridSplitter::hoverChanged, this, [ &shapes ](Qt::CursorShape shape) {
        shapes.append(shape);
    });

    // Inside the bottom plot, below its top edge: the 75% track boundary is hidden
    QVERIFY2(!sendMouseEvent(&figure, QEvent::MouseMove, QPoint(x, coveredY), Qt::NoButton, Qt::NoButton),
             "a row boundary covered by a spanning member must not consume hover");
    QVERIFY(shapes.isEmpty());
    QVERIFY2(!sendMouseEvent(&figure, QEvent::MouseButtonPress, QPoint(x, coveredY), Qt::LeftButton, Qt::LeftButton),
             "a covered row divider must not start a drag");
    QVERIFY(!splitter->isDragging());

    // The seam between the two plots is an exposed row divider
    QVERIFY2(sendMouseEvent(&figure, QEvent::MouseMove, QPoint(x, exposedY), Qt::NoButton, Qt::NoButton),
             "the boundary between two row-spanning plots must consume hover");
    QCOMPARE(shapes.size(), 1);
    QCOMPARE(shapes.last(), Qt::SplitVCursor);

    // Leave the band and restore the cursor before the captured list dies
    QVERIFY(!sendMouseEvent(&figure, QEvent::MouseMove, QPoint(x, coveredY - 20), Qt::NoButton, Qt::NoButton));
    disconnect(splitter, &QwtFigureGridSplitter::hoverChanged, this, nullptr);
}

/**
 * @brief The hover signal reports the split cursor shape and returns to the arrow
 */
void TestFigureGridSplitter::testHoverSignalShapes()
{
    QList< Qt::CursorShape > shapes;
    connect(m_splitter, &QwtFigureGridSplitter::hoverChanged, this, [ &shapes ](Qt::CursorShape shape) {
        shapes.append(shape);
    });

    const int dividerX = qRound(0.5 * m_figure->width());
    const int dividerY = qRound(0.5 * m_figure->height());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const int midX     = dividerX / 2;

    QVERIFY(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX, midY), Qt::NoButton, Qt::NoButton));
    QCOMPARE(shapes.size(), 1);
    QCOMPARE(shapes.last(), Qt::SplitHCursor);

    // Moving inside the same band keeps the shape, no extra emission
    QVERIFY(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX + 1, midY - 5), Qt::NoButton, Qt::NoButton));
    QCOMPARE(shapes.size(), 1);

    QVERIFY(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(midX, midY), Qt::NoButton, Qt::NoButton));
    QCOMPARE(shapes.size(), 2);
    QCOMPARE(shapes.last(), Qt::ArrowCursor);

    QVERIFY(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(midX, dividerY), Qt::NoButton, Qt::NoButton));
    QCOMPARE(shapes.size(), 3);
    QCOMPARE(shapes.last(), Qt::SplitVCursor);

    QVERIFY(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(midX, midY), Qt::NoButton, Qt::NoButton));
    QCOMPARE(shapes.size(), 4);
    QCOMPARE(shapes.last(), Qt::ArrowCursor);
}

/**
 * @brief The split cursor is applied to the widget under the mouse, not to the cell widget
 *
 * The exposed stretch of the column divider lies between the two single-cell
 * plots of the lower row. The deepest visible child under that point may set
 * its own cursor (DAChartCanvas sets Qt::ArrowCursor); the split cursor must
 * be applied to that child and restored when the band is left.
 */
void TestFigureGridSplitter::testCursorAppliedToWidgetUnderMouseNotCell()
{
    const int dividerX = qRound(0.5 * m_figure->width());
    const int lowerY   = qRound(0.75 * m_figure->height());
    const QPoint figurePos(dividerX, lowerY);
    QWidget* target = m_figure->childAt(figurePos);
    QVERIFY(target != nullptr);
    QVERIFY(target != m_figure);
    QVERIFY(target != m_bottomRightPlot);  // the split cursor goes to the child under the mouse

    const QPoint targetPos = target->mapFrom(m_figure, figurePos);
    QVERIFY2(target->rect().contains(targetPos), "the test point must be inside the target widget");
    QPoint outsidePos = targetPos + QPoint(10, 0);
    if (!target->rect().contains(outsidePos)) {
        outsidePos = targetPos - QPoint(10, 0);
    }
    QVERIFY2(target->rect().contains(outsidePos), "the outside test point must be inside the target widget");

    // Simulate a host child that sets its own cursor explicitly
    target->setCursor(Qt::ArrowCursor);
    QVERIFY(target->testAttribute(Qt::WA_SetCursor));

    // Hover in the band: the child itself shows the split cursor
    QVERIFY(sendMouseEvent(target, QEvent::MouseMove, targetPos, Qt::NoButton, Qt::NoButton));
    QCOMPARE(target->cursor().shape(), Qt::SplitHCursor);
    QVERIFY(target->testAttribute(Qt::WA_SetCursor));
    QCOMPARE(m_bottomRightPlot->cursor().shape(), Qt::ArrowCursor);  // the cell keeps its own cursor

    // Hover out of the band: the original target cursor is restored
    QVERIFY(!sendMouseEvent(target, QEvent::MouseMove, outsidePos, Qt::NoButton, Qt::NoButton));
    QCOMPARE(target->cursor().shape(), Qt::ArrowCursor);
    QVERIFY(target->testAttribute(Qt::WA_SetCursor));

    // A target without an explicit cursor gets unsetCursor() back
    target->unsetCursor();
    QVERIFY(!target->testAttribute(Qt::WA_SetCursor));
    QVERIFY(sendMouseEvent(target, QEvent::MouseMove, targetPos, Qt::NoButton, Qt::NoButton));
    QCOMPARE(target->cursor().shape(), Qt::SplitHCursor);
    QVERIFY(!sendMouseEvent(target, QEvent::MouseMove, outsidePos, Qt::NoButton, Qt::NoButton));
    QVERIFY(!target->testAttribute(Qt::WA_SetCursor));
}

/**
 * @brief A press outside the divider bands must not start a drag
 */
void TestFigureGridSplitter::testPressOutsideBandDoesNotStartDrag()
{
    const int midX = qRound(0.5 * m_figure->width()) / 2;
    const int midY = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    QVERIFY2(!pressAt(QPoint(midX, midY)), "a press outside the band must not be consumed");
    QVERIFY(!m_splitter->isDragging());

    QVERIFY(!releaseAt(QPoint(midX, midY)));
    QVERIFY(!m_splitter->isDragging());
}

/**
 * @brief BoundaryLine is the default preview and does not create an overlay yet
 */
void TestFigureGridSplitter::testBoundaryLineIsDefault()
{
    QCOMPARE(m_splitter->dragPreviewMode(), QwtFigureGridSplitter::BoundaryLine);
    QVERIFY(!m_splitter->isDragging());
    QCOMPARE(boundaryLineWidget(), nullptr);
}

/**
 * @brief A boundary drag leaves the tracks untouched until the mouse is released
 */
void TestFigureGridSplitter::testBoundaryDragKeepsRatiosUntilRelease()
{
    QSignalSpy changedSpy(m_grid, &QwtFigureGrid::sizesChanged);
    QSignalSpy finishedSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);

    const int dividerX         = qRound(0.5 * m_figure->width());
    const int midY             = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const int deltaPixels      = 40;
    const double expectedFirst = 0.5 + static_cast< double >(deltaPixels) / m_figure->width();

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(m_splitter->isDragging());
    QWidget* line = boundaryLineWidget();
    QVERIFY2(line != nullptr, "a boundary drag must show the virtual boundary line");
    QVERIFY(line->isVisible());

    QVERIFY(dragTo(QPoint(dividerX + deltaPixels, midY)));
    // The model is untouched while the mouse is down
    QVERIFY(qAbs(columnAt(0) - 0.5) < RATIO_EPSILON);
    QVERIFY(qAbs(columnAt(1) - 0.5) < RATIO_EPSILON);
    QCOMPARE(changedSpy.count(), 0);
    QCOMPARE(finishedSpy.count(), 0);

    QVERIFY(releaseAt(QPoint(dividerX + deltaPixels, midY)));
    QVERIFY(!m_splitter->isDragging());
    // The previewed ratios are applied exactly once, on release
    QVERIFY(qAbs(columnAt(0) - expectedFirst) < RATIO_EPSILON);
    QVERIFY(qAbs(columnAt(1) - (1.0 - expectedFirst)) < RATIO_EPSILON);
    QCOMPARE(changedSpy.count(), 1);
    QCOMPARE(finishedSpy.count(), 1);
    QCOMPARE(boundaryLineWidget(), nullptr);
}

/**
 * @brief The boundary line follows the pointer, spans the figure and is clamped
 */
void TestFigureGridSplitter::testBoundaryLineFollowsPointerAndClamps()
{
    const int dividerX = qRound(0.5 * m_figure->width());
    const int dividerY = qRound(0.5 * m_figure->height());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const int midX     = dividerX / 2;
    const int minTrack = m_grid->minimumTrackPixels();

    // Column divider: a vertical strip spanning the whole figure
    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QWidget* line = boundaryLineWidget();
    QVERIFY(line != nullptr);
    QCOMPARE(line->height(), m_figure->height());

    // Dragging far to the left clamps the line at the minimum track extent
    QVERIFY(dragTo(QPoint(0, midY)));
    QVERIFY(qAbs(line->geometry().center().x() - minTrack) <= 1);

    // Dragging far to the right clamps the second track instead
    QVERIFY(dragTo(QPoint(m_figure->width() - 1, midY)));
    QVERIFY(qAbs(line->geometry().center().x() - (m_figure->width() - minTrack)) <= 1);
    QVERIFY(releaseAt(QPoint(m_figure->width() - 1, midY)));

    // Row divider: a horizontal strip spanning the figure width
    QVERIFY(pressAt(QPoint(midX, dividerY)));
    line = boundaryLineWidget();
    QVERIFY(line != nullptr);
    QCOMPARE(line->width(), m_figure->width());

    QVERIFY(dragTo(QPoint(midX, m_figure->height() - 1)));
    QVERIFY(qAbs(line->geometry().center().y() - (m_figure->height() - minTrack)) <= 1);
    QVERIFY(escape());
    QVERIFY(!m_splitter->isDragging());
}

/**
 * @brief The boundary line keeps its ratio when the figure is resized mid-drag
 */
void TestFigureGridSplitter::testBoundaryLineStaysAlignedOnFigureResize()
{
    const int dividerX = qRound(0.5 * m_figure->width());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const int delta    = 40;
    const int oldWidth = m_figure->width();

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(dragTo(QPoint(dividerX + delta, midY)));
    const qreal pendingRatio = 0.5 + static_cast< qreal >(delta) / oldWidth;

    m_figure->resize(oldWidth + 100, m_figure->height());
    QWidget* line = boundaryLineWidget();
    QVERIFY(line != nullptr);
    QVERIFY(qAbs(line->geometry().center().x() - qRound(pendingRatio * m_figure->width())) <= 2);

    // The model is still untouched: only the preview followed the figure
    QVERIFY(qAbs(columnAt(0) - 0.5) < RATIO_EPSILON);
    QVERIFY(escape());
}

/**
 * @brief Esc removes the boundary line without touching the tracks
 */
void TestFigureGridSplitter::testBoundaryEscapeCancelsWithoutChange()
{
    QSignalSpy changedSpy(m_grid, &QwtFigureGrid::sizesChanged);
    QSignalSpy finishedSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);

    const int dividerX = qRound(0.5 * m_figure->width());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(dragTo(QPoint(dividerX + 30, midY)));
    QVERIFY(boundaryLineWidget() != nullptr);

    QVERIFY(escape());
    QVERIFY(!m_splitter->isDragging());
    QCOMPARE(boundaryLineWidget(), nullptr);
    QVERIFY(qAbs(columnAt(0) - 0.5) < RATIO_EPSILON);
    QVERIFY(qAbs(columnAt(1) - 0.5) < RATIO_EPSILON);
    QCOMPARE(changedSpy.count(), 0);
    QCOMPARE(finishedSpy.count(), 0);
    QVERIFY(QWidget::mouseGrabber() == nullptr);
}

/**
 * @brief The boundary pen is configurable and its width drives the strip width
 */
void TestFigureGridSplitter::testBoundaryLinePen()
{
    QPen pen(Qt::red);
    pen.setWidthF(3.0);
    pen.setStyle(Qt::SolidLine);
    m_splitter->setBoundaryLinePen(pen);
    QCOMPARE(m_splitter->boundaryLinePen(), pen);

    const int dividerX = qRound(0.5 * m_figure->width());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QWidget* line = boundaryLineWidget();
    QVERIFY(line != nullptr);
    QCOMPARE(line->width(), 3);

    // Changing the pen while the drag runs re-places the strip
    QPen thicker(Qt::black);
    thicker.setWidthF(5.0);
    m_splitter->setBoundaryLinePen(thicker);
    QCOMPARE(line->width(), 5);
    QVERIFY(escape());
}

/**
 * @brief Dragging the column divider in Live mode only changes the column ratios
 */
void TestFigureGridSplitter::testLiveDragChangesOnlyColumnTracks()
{
    QSignalSpy finishedSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);
    m_splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);

    const int dividerX         = qRound(0.5 * m_figure->width());
    const int dividerY         = qRound(0.5 * m_figure->height());
    const int midY             = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const int deltaPixels      = 40;
    const double expectedFirst = 0.5 + static_cast< double >(deltaPixels) / m_figure->width();

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(m_splitter->isDragging());
    QCOMPARE(boundaryLineWidget(), nullptr);  // no virtual line in Live mode

    QVERIFY(dragTo(QPoint(dividerX + deltaPixels, midY)));
    QVERIFY(qAbs(columnAt(0) - expectedFirst) < RATIO_EPSILON);
    QVERIFY(qAbs(columnAt(1) - (1.0 - expectedFirst)) < RATIO_EPSILON);

    // The row tracks must not be touched by a column drag
    QVERIFY(qAbs(rowAt(0) - 0.5) < RATIO_EPSILON);
    QVERIFY(qAbs(rowAt(1) - 0.5) < RATIO_EPSILON);

    QCOMPARE(finishedSpy.count(), 0);
    QVERIFY(releaseAt(QPoint(dividerX + deltaPixels, midY)));
    QVERIFY(!m_splitter->isDragging());
    QCOMPARE(finishedSpy.count(), 1);
}

/**
 * @brief In Live mode the members follow the new ratios immediately
 *
 * The splitter relies on the synchronous layout pass of QwtFigure that is driven
 * by QwtFigureGrid::sizesChanged(); it must not need a second explicit layout or
 * another event loop iteration to preview the drag.
 */
void TestFigureGridSplitter::testLiveDragRelayoutsImmediately()
{
    m_splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);

    const int dividerX    = qRound(0.5 * m_figure->width());
    const int midY        = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const int deltaPixels = 40;
    const int width       = m_figure->width();

    // Equal columns before the drag
    QCOMPARE(m_bottomLeftPlot->geometry().width(), qRound(0.5 * width));
    QCOMPARE(m_bottomRightPlot->geometry().left(), qRound(0.5 * width));

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(dragTo(QPoint(dividerX + deltaPixels, midY)));

    // Done inside the move: no release, no processEvents() in between
    QCOMPARE(m_bottomLeftPlot->geometry().width(), qRound(columnAt(0) * width));
    QCOMPARE(m_bottomLeftPlot->geometry().right() + 1, m_bottomRightPlot->geometry().left());
    QCOMPARE(m_bottomRightPlot->geometry().right() + 1, width);

    QVERIFY(releaseAt(QPoint(dividerX + deltaPixels, midY)));
    QVERIFY(!m_splitter->isDragging());
}

/**
 * @brief A drag cannot collapse a track below grid()->minimumTrackPixels()
 */
void TestFigureGridSplitter::testMinimumTrackClamp()
{
    m_splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);

    const int dividerX    = qRound(0.5 * m_figure->width());
    const int dividerY    = qRound(0.5 * m_figure->height());
    const int midY        = qRound(0.75 * m_figure->height());  // exposed part of the column divider
    const double minRatio = static_cast< double >(m_grid->minimumTrackPixels()) / m_figure->width();

    QVERIFY(pressAt(QPoint(dividerX, midY)));

    // Dragging far to the left clamps the first column, it must not become zero
    QVERIFY(dragTo(QPoint(0, midY)));
    QVERIFY(qAbs(columnAt(0) - minRatio) < RATIO_EPSILON);
    QVERIFY(qAbs(columnAt(1) - (1.0 - minRatio)) < RATIO_EPSILON);

    // Dragging far to the right clamps the second column
    QVERIFY(dragTo(QPoint(m_figure->width() - 1, midY)));
    QVERIFY(qAbs(columnAt(0) - (1.0 - minRatio)) < RATIO_EPSILON);
    QVERIFY(qAbs(columnAt(1) - minRatio) < RATIO_EPSILON);

    QVERIFY(releaseAt(QPoint(m_figure->width() - 1, midY)));
    QVERIFY(!m_splitter->isDragging());
}

/**
 * @brief sizesChangeFinished is emitted exactly once, and only when the ratios changed
 */
void TestFigureGridSplitter::testFinishedEmittedExactlyOnceAndOnlyWhenChanged()
{
    QSignalSpy gridSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);
    QSignalSpy figureSpy(m_figure, &QwtFigure::gridSizesChangeFinished);

    const int dividerX = qRound(0.5 * m_figure->width());
    const int dividerY = qRound(0.5 * m_figure->height());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    // A press and release without movement does not change anything
    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(releaseAt(QPoint(dividerX, midY)));
    QCOMPARE(gridSpy.count(), 0);
    QCOMPARE(figureSpy.count(), 0);

    // A real drag emits the finished signal exactly once on release
    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(dragTo(QPoint(dividerX + 10, midY)));
    QVERIFY(dragTo(QPoint(dividerX + 20, midY)));
    QCOMPARE(gridSpy.count(), 0);

    QVERIFY(releaseAt(QPoint(dividerX + 20, midY)));
    QCOMPARE(gridSpy.count(), 1);
    QCOMPARE(figureSpy.count(), 1);
}

/**
 * @brief Esc restores the original ratios of a Live drag and emits no finished signal
 */
void TestFigureGridSplitter::testLiveEscapeRestoresOriginalSizes()
{
    QSignalSpy finishedSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);
    QSignalSpy changedSpy(m_grid, &QwtFigureGrid::sizesChanged);
    m_splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);

    const int dividerX = qRound(0.5 * m_figure->width());
    const int dividerY = qRound(0.5 * m_figure->height());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(dragTo(QPoint(dividerX + 30, midY)));
    QVERIFY(qAbs(columnAt(0) - 0.5) > RATIO_EPSILON);
    QVERIFY(changedSpy.count() > 0);

    QVERIFY(escape());
    QVERIFY(!m_splitter->isDragging());
    QVERIFY(qAbs(columnAt(0) - 0.5) < RATIO_EPSILON);
    QVERIFY(qAbs(columnAt(1) - 0.5) < RATIO_EPSILON);
    QVERIFY(qAbs(rowAt(0) - 0.5) < RATIO_EPSILON);
    QCOMPARE(finishedSpy.count(), 0);

    // The members keep repainting after the cancel
    QVERIFY(m_topPlot->updatesEnabled());
    QVERIFY(m_bottomLeftPlot->updatesEnabled());

    // A release after the cancel must not start or finish a drag
    QVERIFY(!m_splitter->isDragging());
    QCOMPARE(finishedSpy.count(), 0);
}

/**
 * @brief A drag never suspends the repaints of the members
 *
 * Suspending setUpdatesEnabled() during a drag was the old optimization for the
 * live resize; Qt kept showing stale pixels of the moved members, which is what
 * produced the ghosting the boundary-line preview now avoids. Both preview modes
 * must leave the members visible to the compositor.
 */
void TestFigureGridSplitter::testMemberRepaintsStayEnabledWhileDragging()
{
    const int midY = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    const QwtFigureGridSplitter::DragPreviewMode modes[] = { QwtFigureGridSplitter::BoundaryLine,
                                                             QwtFigureGridSplitter::Live };
    for (QwtFigureGridSplitter::DragPreviewMode mode : modes) {
        m_splitter->setDragPreviewMode(mode);

        // The previous iteration moved the divider: hit it where it is now
        const int dividerX = qRound(m_grid->dividers().constFirst().position * m_figure->width());

        QVERIFY(m_topPlot->updatesEnabled());
        QVERIFY(m_bottomLeftPlot->updatesEnabled());
        QVERIFY(m_bottomRightPlot->updatesEnabled());

        QVERIFY(pressAt(QPoint(dividerX, midY)));
        QVERIFY(m_topPlot->updatesEnabled());
        QVERIFY(m_bottomLeftPlot->updatesEnabled());
        QVERIFY(m_bottomRightPlot->updatesEnabled());

        QVERIFY(dragTo(QPoint(dividerX + 25, midY)));
        QVERIFY(m_topPlot->updatesEnabled());

        QVERIFY(releaseAt(QPoint(dividerX + 25, midY)));
        QVERIFY(m_topPlot->updatesEnabled());
        QVERIFY(m_bottomLeftPlot->updatesEnabled());
        QVERIFY(m_bottomRightPlot->updatesEnabled());
    }
}

/**
 * @brief A WindowDeactivate during the drag cancels it and restores the member repaints
 *
 * The release will never arrive when the window loses activation (a modal dialog
 * opened, the user switched tasks): the drag must end as cancelled, the original
 * ratios must be restored and later moves must not change the ratios anymore.
 */
void TestFigureGridSplitter::testWindowDeactivateCancelsDrag()
{
    QSignalSpy finishedSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);
    m_splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);

    const int dividerX = qRound(0.5 * m_figure->width());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(m_splitter->isDragging());
    QVERIFY(QWidget::mouseGrabber() == m_figure);  // the drag owns the mouse
    QVERIFY(dragTo(QPoint(dividerX + 30, midY)));
    QVERIFY(qAbs(columnAt(0) - 0.5) > RATIO_EPSILON);

    // The window loses activation while the divider is dragged
    sendSimpleEvent(m_figure, QEvent::WindowDeactivate);

    QVERIFY(!m_splitter->isDragging());
    QVERIFY(m_topPlot->updatesEnabled());
    QVERIFY(m_bottomLeftPlot->updatesEnabled());
    QVERIFY(m_bottomRightPlot->updatesEnabled());
    QVERIFY(qAbs(columnAt(0) - 0.5) < RATIO_EPSILON);  // cancelled: original ratios
    QVERIFY(qAbs(columnAt(1) - 0.5) < RATIO_EPSILON);
    QCOMPARE(finishedSpy.count(), 0);
    QVERIFY(QWidget::mouseGrabber() == nullptr);
    QVERIFY(QWidget::keyboardGrabber() == nullptr);

    // A later move does not change the ratios anymore
    QVERIFY(!dragTo(QPoint(dividerX + 40, midY)));
    QVERIFY(qAbs(columnAt(0) - 0.5) < RATIO_EPSILON);
}

/**
 * @brief An UngrabMouse during the drag cancels it as well
 *
 * The mouse grab is lost when a popup opens or another widget grabs the mouse;
 * the drag must end as cancelled instead of staying stuck.
 */
void TestFigureGridSplitter::testUngrabMouseCancelsDrag()
{
    QSignalSpy finishedSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);
    m_splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);

    const int dividerX = qRound(0.5 * m_figure->width());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(m_splitter->isDragging());
    QVERIFY(dragTo(QPoint(dividerX + 30, midY)));

    // The mouse grab is lost while the divider is dragged
    sendSimpleEvent(m_figure, QEvent::UngrabMouse);

    QVERIFY(!m_splitter->isDragging());
    QVERIFY(m_topPlot->updatesEnabled());
    QVERIFY(m_bottomLeftPlot->updatesEnabled());
    QVERIFY(qAbs(columnAt(0) - 0.5) < RATIO_EPSILON);
    QCOMPARE(finishedSpy.count(), 0);
    QVERIFY(QWidget::mouseGrabber() == nullptr);
    QVERIFY(QWidget::keyboardGrabber() == nullptr);
}

/**
 * @brief A child filter installed after the splitter cannot stall the drag
 *
 * The host installs a filter that consumes the move and release events of a
 * child widget under an exposed divider (like the STFT rectangle drag of the
 * signal analysis page). The splitter grabs the mouse on the figure when the
 * drag starts, so the events are routed to the figure - where the hostile
 * filter is not installed - and the drag still finishes.
 */
void TestFigureGridSplitter::testDragSurvivesConsumingChildFilter()
{
    const int dividerX = qRound(0.5 * m_figure->width());
    const int lowerY   = qRound(0.75 * m_figure->height());
    QWidget* target    = m_figure->childAt(QPoint(dividerX, lowerY));
    QVERIFY(target != nullptr);
    QVERIFY(target != m_figure);
    m_splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);

    struct ConsumingFilter : QObject
    {
        int presses { 0 };
        int moves { 0 };
        int releases { 0 };
        bool eventFilter(QObject*, QEvent* event) override
        {
            if (event->type() == QEvent::MouseButtonPress) {
                ++presses;  // the press passes through, like the STFT handler
                return false;
            }
            if (event->type() == QEvent::MouseMove) {
                ++moves;
                return true;
            }
            if (event->type() == QEvent::MouseButtonRelease) {
                ++releases;
                return true;
            }
            return false;
        }
    };
    // Installed after the splitter filters, so it runs ahead of them
    ConsumingFilter consumer;
    target->installEventFilter(&consumer);

    QSignalSpy finishedSpy(m_grid, &QwtFigureGrid::sizesChangeFinished);

    const QPoint targetPos = target->mapFrom(m_figure, QPoint(dividerX, lowerY));
    QVERIFY2(target->rect().contains(targetPos), "the test point must be inside the target widget");

    // The press passes the hostile filter and starts the drag
    QMouseEvent press(QEvent::MouseButtonPress,
                      QPointF(targetPos),
                      QPointF(target->mapToGlobal(targetPos)),
                      Qt::LeftButton,
                      Qt::LeftButton,
                      Qt::NoModifier);
    QApplication::sendEvent(target, &press);
    QVERIFY(press.isAccepted());
    QCOMPARE(consumer.presses, 1);
    QVERIFY(m_splitter->isDragging());
    // The drag owns the mouse: the release is routed to the figure
    QVERIFY(QWidget::mouseGrabber() == m_figure);
    QVERIFY(m_topPlot->updatesEnabled());

    // A move delivered to the target is consumed by the hostile filter and
    // never reaches the splitter - the situation that used to stall the drag
    QMouseEvent consumedMove(QEvent::MouseMove,
                             QPointF(targetPos),
                             QPointF(target->mapToGlobal(targetPos)),
                             Qt::NoButton,
                             Qt::LeftButton,
                             Qt::NoModifier);
    QApplication::sendEvent(target, &consumedMove);
    QVERIFY(consumedMove.isAccepted());
    QCOMPARE(consumer.moves, 1);
    QVERIFY(m_splitter->isDragging());

    // The events routed to the figure (where the mouse grab delivers them)
    // still drive and finish the drag
    const QPoint figurePos = QPoint(dividerX + 20, lowerY);
    QMouseEvent move(QEvent::MouseMove,
                     QPointF(figurePos),
                     QPointF(m_figure->mapToGlobal(figurePos)),
                     Qt::NoButton,
                     Qt::LeftButton,
                     Qt::NoModifier);
    QApplication::sendEvent(m_figure, &move);
    QVERIFY(move.isAccepted());
    QVERIFY(qAbs(columnAt(0) - 0.5) > RATIO_EPSILON);

    QMouseEvent release(QEvent::MouseButtonRelease,
                        QPointF(figurePos),
                        QPointF(m_figure->mapToGlobal(figurePos)),
                        Qt::LeftButton,
                        Qt::NoButton,
                        Qt::NoModifier);
    QApplication::sendEvent(m_figure, &release);
    QVERIFY(release.isAccepted());
    QVERIFY(!m_splitter->isDragging());
    QVERIFY(m_topPlot->updatesEnabled());
    QCOMPARE(finishedSpy.count(), 1);
    QVERIFY(QWidget::mouseGrabber() == nullptr);
    QCOMPARE(consumer.releases, 0);  // the release never reached the target child
}

/**
 * @brief Events away from the dividers are passed through untouched
 */
void TestFigureGridSplitter::testEventsOutsideBandAreNotConsumed()
{
    const int midX = qRound(0.5 * m_figure->width()) / 2;
    const int midY = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    QVERIFY2(!sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(midX, midY), Qt::NoButton, Qt::NoButton),
             "a hover outside the band must not be consumed");
    QVERIFY2(!pressAt(QPoint(midX, midY)), "a press outside the band must not be consumed");
    QVERIFY(!m_splitter->isDragging());
    QVERIFY2(!releaseAt(QPoint(midX, midY)), "a release outside the band must not be consumed");
}

/**
 * @brief Events delivered to a plot child in the band are consumed before the plot
 *
 * The in-band press must not reach the picker/zoom handlers that are installed as event
 * filters on the canvas, and the position mapping from the child back to the figure
 * must resolve the divider.
 */
void TestFigureGridSplitter::testChildEventsInBandAreConsumed()
{
    const int dividerX = qRound(0.5 * m_figure->width());
    const int lowerY   = qRound(0.75 * m_figure->height());
    QWidget* target    = m_figure->childAt(QPoint(dividerX, lowerY));
    QVERIFY(target != nullptr);
    QVERIFY(target != m_figure);

    // Install the counter filter first: re-enabling the splitter installs its own
    // filters afterwards, and the most recently installed filter runs first
    m_figure->setGridEditable(false);

    struct PressCounter : QObject
    {
        int presses { 0 };
        bool eventFilter(QObject*, QEvent* event) override
        {
            if (event->type() == QEvent::MouseButtonPress) {
                ++presses;
            }
            return false;
        }
    };
    PressCounter counter;
    target->installEventFilter(&counter);

    m_figure->setGridEditable(true);
    QVERIFY(m_figure->isGridEditable());

    // A figure-local point on the exposed stretch of the column divider
    const QPoint targetPos = target->mapFrom(m_figure, QPoint(dividerX, lowerY));
    QVERIFY2(target->rect().contains(targetPos), "the test point must be inside the target widget");

    // Hover in the band is consumed and reported
    QList< Qt::CursorShape > shapes;
    connect(m_splitter, &QwtFigureGridSplitter::hoverChanged, this, [ &shapes ](Qt::CursorShape shape) {
        shapes.append(shape);
    });
    QMouseEvent hover(
        QEvent::MouseMove, QPointF(targetPos), QPointF(target->mapToGlobal(targetPos)), Qt::NoButton, Qt::NoButton, Qt::NoModifier);
    QApplication::sendEvent(target, &hover);
    QVERIFY(hover.isAccepted());
    QCOMPARE(shapes.size(), 1);
    QCOMPARE(shapes.last(), Qt::SplitHCursor);

    // The press in the band is consumed before the child's filter sees it
    QMouseEvent press(QEvent::MouseButtonPress,
                      QPointF(targetPos),
                      QPointF(target->mapToGlobal(targetPos)),
                      Qt::LeftButton,
                      Qt::LeftButton,
                      Qt::NoModifier);
    QApplication::sendEvent(target, &press);
    QVERIFY(press.isAccepted());
    QCOMPARE(counter.presses, 0);
    QVERIFY(m_splitter->isDragging());

    QMouseEvent release(QEvent::MouseButtonRelease,
                        QPointF(targetPos),
                        QPointF(target->mapToGlobal(targetPos)),
                        Qt::LeftButton,
                        Qt::NoButton,
                        Qt::NoModifier);
    QApplication::sendEvent(target, &release);
    QVERIFY(release.isAccepted());
    QVERIFY(!m_splitter->isDragging());

    // A press outside the band reaches the target and is not consumed by the splitter
    QPoint outsidePos = targetPos + QPoint(10, 0);
    if (!target->rect().contains(outsidePos)) {
        outsidePos = targetPos - QPoint(10, 0);
    }
    QVERIFY2(target->rect().contains(outsidePos), "the outside test point must be inside the target widget");
    QMouseEvent outsidePress(QEvent::MouseButtonPress,
                             QPointF(outsidePos),
                             QPointF(target->mapToGlobal(outsidePos)),
                             Qt::LeftButton,
                             Qt::LeftButton,
                             Qt::NoModifier);
    QApplication::sendEvent(target, &outsidePress);
    QCOMPARE(counter.presses, 1);
    QVERIFY(!m_splitter->isDragging());

    QMouseEvent outsideRelease(QEvent::MouseButtonRelease,
                               QPointF(outsidePos),
                               QPointF(target->mapToGlobal(outsidePos)),
                               Qt::LeftButton,
                               Qt::NoButton,
                               Qt::NoModifier);
    QApplication::sendEvent(target, &outsideRelease);
    disconnect(m_splitter, &QwtFigureGridSplitter::hoverChanged, this, nullptr);
}

/**
 * @brief A disabled splitter lets all events through, including the band
 */
void TestFigureGridSplitter::testDisabledSplitterPassesEverything()
{
    m_figure->setGridEditable(false);
    QVERIFY(!m_figure->isGridEditable());
    QVERIFY(!m_splitter->isEnabled());

    QList< Qt::CursorShape > shapes;
    connect(m_splitter, &QwtFigureGridSplitter::hoverChanged, this, [ &shapes ](Qt::CursorShape shape) {
        shapes.append(shape);
    });

    const int dividerX = qRound(0.5 * m_figure->width());
    const int dividerY = qRound(0.5 * m_figure->height());
    const int midY     = qRound(0.75 * m_figure->height());  // exposed part of the column divider

    // A press is delivered even without mouse tracking, so it proves that the
    // disabled splitter does not consume the divider band
    QVERIFY2(!pressAt(QPoint(dividerX, midY)), "a disabled splitter must not consume the press");
    QVERIFY(!m_splitter->isDragging());
    QVERIFY2(!releaseAt(QPoint(dividerX, midY)), "a disabled splitter must not consume the release");

    // The hover must neither report a shape nor change a cursor
    sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX, midY), Qt::NoButton, Qt::NoButton);
    QCOMPARE(shapes.size(), 0);
    QCOMPARE(m_figure->cursor().shape(), Qt::ArrowCursor);

    // Re-enabling picks the widgets up again
    m_figure->setGridEditable(true);
    QVERIFY(m_figure->isGridEditable());

    QVERIFY2(sendMouseEvent(m_figure, QEvent::MouseMove, QPoint(dividerX, midY), Qt::NoButton, Qt::NoButton),
             "the re-enabled splitter must consume the divider band again");
    QCOMPARE(shapes.size(), 1);
    QCOMPARE(shapes.last(), Qt::SplitHCursor);

    QVERIFY(pressAt(QPoint(dividerX, midY)));
    QVERIFY(m_splitter->isDragging());
    QVERIFY(releaseAt(QPoint(dividerX, midY)));
    QVERIFY(!m_splitter->isDragging());
}

/**
 * @brief Enabling grid editing without a retained grid is ignored
 */
void TestFigureGridSplitter::testEditableRequiresEnabledGrid()
{
    QwtFigure plainFigure;

    plainFigure.setGridEditable(true);
    QVERIFY(!plainFigure.isGridEditable());
    // No splitter must be created before a grid exists
    QCOMPARE(plainFigure.findChild< QwtFigureGridSplitter* >(), nullptr);
}

QTEST_MAIN(TestFigureGridSplitter)
#include "test_figure_grid_splitter.moc"
