/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#include "qwt_plot_series_data_picker.h"
// stl
#include <algorithm>
#include <limits>
// Qt
#include <QMouseEvent>
// qwt
#include "qwt_utils.h"
#include "qwt_math.h"
#include "qwt_picker_machine.h"
#include "qwt_plot.h"
#include "qwt_plot_item.h"
#include "qwt_plot_curve.h"
#include "qwt_plot_seriesitem.h"
#include "qwt_plot_intervalcurve.h"
#include "qwt_plot_histogram.h"
#include "qwt_plot_tradingcurve.h"
#include "qwt_plot_vectorfield.h"
#include "qwt_plot_spectrocurve.h"
#include "qwt_plot_barchart.h"
#include "qwt_plot_multi_barchart.h"
#include "qwt_plot_boxchart.h"
#include "qwt_samples.h"
#include "qwt_scale_map.h"
#include "qwt_painter.h"
#include "qwt_scale_draw.h"
// qt
#include <QFontMetrics>
#include <QPainter>
#include <QtMath>
#include <QDebug>
#include <QHash>

// Whether to group by X values; grouping differentiates by the X axis that each item belongs to,
// primarily for multi-X-axis scenarios. Currently works correctly on Qt5 but is anomalous on Qt6
// for unknown reasons.
#ifndef QwtPlotSeriesDataPicker_XGroup
#define QwtPlotSeriesDataPicker_XGroup 0
#endif

// Margin the tracker text keeps from the border of the pick area, the same value as the one
// QwtPicker::trackerRect() uses
static constexpr int TRACKER_TEXT_MARGIN = 5;
// Padding between the border of the tracker box and its text
static constexpr int TRACKER_TEXT_PADDING = 2;
// Extra vertical space between two rows of the tracker text
static constexpr int TRACKER_TEXT_ROW_SPACING = 1;
// Gap between the name of a series and its value
static const QString TRACKER_TEXT_VALUE_GAP = QStringLiteral(": ");
// Gap between the swatch of a series and its name
static constexpr int TRACKER_TEXT_SYMBOL_GAP = 3;
/**
 * @brief Computes the search window range for finding the nearest point in curve data.
 *
 * This function uses binary search to quickly locate the approximate position of the target X
 * coordinate within the curve data, then sets the search start and end indices based on the
 * window size. For small datasets (fewer than 1000 points), the entire range is searched
 * directly; for larger datasets, window optimization is used to improve performance.
 *
 * @param[in] curveSize Total number of data points in the curve
 * @param[in] targetX Target X coordinate (in data coordinate space)
 * @param[in] data Curve data series, must be sorted in ascending X order
 * @param[in] windowSize Window size configuration
 *        - 0: No window, search the entire curve
 *        - Positive: Fixed window size (number of data points)
 *        - Negative: Adaptive window, using a percentage of total curve points (absolute value, e.g. -5 means 5%)
 * @return pair<startIndex,endIndex>, startIndex: computed search start index (inclusive); endIndex: computed search end index (inclusive)
 *
 * @note When the curve has fewer than 1000 points, window optimization is automatically disabled
 *       and the entire curve is searched for best accuracy.
 * @note Percentage calculation: windowSize = -5 means 5% of total curve points used as window size.
 * @note The function assumes curve data is sorted in ascending X order.
 * @note Adaptive window size is clamped between 50 (minimum) and 1000 (maximum) points.
 * @note If the computed window covers more than 80% of data points, it automatically degrades to searching the entire curve.
 *
 * @par Performance strategy:
 * - Data points < 1000: Search entire curve (linear search overhead acceptable)
 * - Data points >= 1000: Use window optimization (significantly reduces comparison count)
 *
 * @see qwtUpperSampleIndex
 * @see QwtSeriesData
 * @see QwtPlotSeriesDataPicker::pickNearestPoint
 */
QPair< size_t, size_t >
calculateSearchWindow(size_t curveSize, double targetX, const QwtSeriesData< QPointF >& data, int windowSize = -5)
{
    // Initialize default range: entire curve
    size_t startIndex;
    size_t endIndex;
    startIndex = 0;
    endIndex   = (curveSize > 0) ? curveSize - 1 : 0;

    // Define performance threshold: below this number of data points, window optimization is disabled
    const size_t WINDOW_OPTIMIZATION_THRESHOLD = 1000;

    // If the curve has small data or window usage is explicitly disabled, search entire range
    if (curveSize <= 1 || windowSize == 0 || curveSize < WINDOW_OPTIMIZATION_THRESHOLD) {
        return qMakePair(startIndex, endIndex);
    }

    // Compute actual window size
    size_t realWindowSize;
    if (windowSize < 0) {
        // Adaptive mode: use percentage of curve point count
        // windowSize = -5 means 5%, windowSize = -10 means 10%
        double percentage = std::abs(windowSize) / 100.0;
        realWindowSize    = static_cast< size_t >(curveSize * percentage);

        // Ensure adaptive window is within reasonable range
        const size_t MIN_ADAPTIVE_WINDOW = 50;
        const size_t MAX_ADAPTIVE_WINDOW = 1000;
        realWindowSize                   = std::max(realWindowSize, MIN_ADAPTIVE_WINDOW);
        realWindowSize                   = std::min(realWindowSize, MAX_ADAPTIVE_WINDOW);
    } else {
        // Fixed window size
        realWindowSize = static_cast< size_t >(windowSize);
    }

    // Ensure window size is within valid range
    realWindowSize = std::max< size_t >(1, realWindowSize);
    realWindowSize = std::min< size_t >(realWindowSize, curveSize);

    // Use binary search to locate approximate position of target X coordinate
    size_t centerIndex = qwtUpperSampleIndex< QPointF >(
        data, targetX, [](const double x, const QPointF& point) -> bool { return (x < point.x()); });

    // Compute window boundaries based on center position
    if (centerIndex == curveSize) {
        // Case 1: Target X greater than all data points, on right side of curve
        // Window set at curve end
        if (realWindowSize < curveSize) {
            startIndex = curveSize - realWindowSize;
        }
        // endIndex already set to curveSize - 1
    } else if (centerIndex == 0) {
        // Case 2: Target X less than or equal to first data point, on left side of curve
        // Window set at curve start
        endIndex = std::min(realWindowSize - 1, curveSize - 1);
    } else {
        // Case 3: Target X within curve data range
        // Set window centered around centerIndex

        // Compute half-window width
        size_t halfWindow = realWindowSize / 2;

        // Compute start index, ensuring it does not go below 0
        if (centerIndex > halfWindow) {
            startIndex = centerIndex - halfWindow;
        } else {
            startIndex = 0;
        }

        // Compute end index, ensuring it does not exceed curve end
        endIndex = centerIndex + halfWindow;
        if (endIndex >= curveSize) {
            endIndex = curveSize - 1;
            // If end index was adjusted, adjust start index accordingly to maintain window size
            if (endIndex - startIndex + 1 > realWindowSize) {
                startIndex = endIndex - realWindowSize + 1;
            }
        } else {
            // If window size is odd, adjust end index to maintain exact window size
            if (realWindowSize % 2 == 1 && endIndex - startIndex + 1 < realWindowSize) {
                endIndex = startIndex + realWindowSize - 1;
                if (endIndex >= curveSize) {
                    endIndex = curveSize - 1;
                }
            }
        }
    }

    // Final boundary check, ensure indices are within valid range
    startIndex = std::min(startIndex, curveSize - 1);
    endIndex   = std::min(endIndex, curveSize - 1);

    // Ensure start index is not greater than end index
    if (startIndex > endIndex) {
        std::swap(startIndex, endIndex);
    }

    // Final window size validation
    // size_t actualWindowSize = endIndex - startIndex + 1;
    // If the window actually encompasses most of the data, search the whole curve instead
    // const double FULL_SEARCH_THRESHOLD = 0.8;  // 80%
    // if (actualWindowSize >= curveSize * FULL_SEARCH_THRESHOLD) {
    //     startIndex = 0;
    //     endIndex   = curveSize - 1;
    // }
    return qMakePair(startIndex, endIndex);
}

// ============================================================================
// Helper functions for multi-type series item support
// ============================================================================

// Get data size from any QwtPlotSeriesItem via type-specific cast
static size_t seriesItemDataSize(QwtPlotItem* item)
{
    switch (item->rtti()) {
    case QwtPlotItem::Rtti_PlotCurve:
        return static_cast< QwtPlotCurve* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotIntervalCurve:
        return static_cast< QwtPlotIntervalCurve* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotHistogram:
        return static_cast< QwtPlotHistogram* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotTradingCurve:
        return static_cast< QwtPlotTradingCurve* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotVectorField:
        return static_cast< QwtPlotVectorField* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotSpectroCurve:
        return static_cast< QwtPlotSpectroCurve* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotBarChart:
        return static_cast< QwtPlotBarChart* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotMultiBarChart:
        return static_cast< QwtPlotMultiBarChart* >(item)->dataSize();
    case QwtPlotItem::Rtti_PlotBoxChart:
        return static_cast< QwtPlotBoxChart* >(item)->dataSize();
    default:
        return 0;
    }
}

// Extract the X-axis value from a sample at the given index (for binary/linear search)
static double extractXValue(QwtPlotItem* item, size_t index)
{
    switch (item->rtti()) {
    case QwtPlotItem::Rtti_PlotCurve:
        return static_cast< QwtPlotCurve* >(item)->sample(index).x();
    case QwtPlotItem::Rtti_PlotBarChart:
        return static_cast< QwtPlotBarChart* >(item)->sample(index).x();
    case QwtPlotItem::Rtti_PlotSpectroCurve:
        return static_cast< QwtPlotSpectroCurve* >(item)->sample(index).x();
    case QwtPlotItem::Rtti_PlotIntervalCurve:
        return static_cast< QwtPlotIntervalCurve* >(item)->sample(index).value;
    case QwtPlotItem::Rtti_PlotHistogram:
        return static_cast< QwtPlotHistogram* >(item)->sample(index).value;
    case QwtPlotItem::Rtti_PlotTradingCurve:
        return static_cast< QwtPlotTradingCurve* >(item)->sample(index).time;
    case QwtPlotItem::Rtti_PlotVectorField:
        return static_cast< QwtPlotVectorField* >(item)->sample(index).x;
    case QwtPlotItem::Rtti_PlotMultiBarChart:
        return static_cast< QwtPlotMultiBarChart* >(item)->sample(index).value;
    case QwtPlotItem::Rtti_PlotBoxChart:
        return static_cast< QwtPlotBoxChart* >(item)->sample(index).position;
    default:
        return 0.0;
    }
}

// Extract position (for screen drawing) and full sample data from any series item
struct SampleInfo
{
    QPointF position;
    QVariant sampleData;
};

static SampleInfo extractSampleInfo(QwtPlotItem* item, size_t index)
{
    SampleInfo info;
    switch (item->rtti()) {
    case QwtPlotItem::Rtti_PlotCurve: {
        QPointF p     = static_cast< QwtPlotCurve* >(item)->sample(index);
        info.position = p;
        break;
    }
    case QwtPlotItem::Rtti_PlotBarChart: {
        QPointF p     = static_cast< QwtPlotBarChart* >(item)->sample(index);
        info.position = p;
        break;
    }
    case QwtPlotItem::Rtti_PlotSpectroCurve: {
        QwtPoint3D p    = static_cast< QwtPlotSpectroCurve* >(item)->sample(index);
        info.position   = p.toPoint();
        info.sampleData = QVariant::fromValue(p);
        break;
    }
    case QwtPlotItem::Rtti_PlotIntervalCurve: {
        QwtIntervalSample s = static_cast< QwtPlotIntervalCurve* >(item)->sample(index);
        info.position       = QPointF(s.value, s.interval.minValue());
        info.sampleData     = QVariant::fromValue(s);
        break;
    }
    case QwtPlotItem::Rtti_PlotHistogram: {
        QwtIntervalSample s = static_cast< QwtPlotHistogram* >(item)->sample(index);
        info.position       = QPointF(s.value, s.interval.minValue());
        info.sampleData     = QVariant::fromValue(s);
        break;
    }
    case QwtPlotItem::Rtti_PlotTradingCurve: {
        QwtOHLCSample s = static_cast< QwtPlotTradingCurve* >(item)->sample(index);
        info.position   = QPointF(s.time, s.close);
        info.sampleData = QVariant::fromValue(s);
        break;
    }
    case QwtPlotItem::Rtti_PlotVectorField: {
        QwtVectorFieldSample s = static_cast< QwtPlotVectorField* >(item)->sample(index);
        info.position          = s.pos();
        info.sampleData        = QVariant::fromValue(s);
        break;
    }
    case QwtPlotItem::Rtti_PlotMultiBarChart: {
        QwtSetSample s  = static_cast< QwtPlotMultiBarChart* >(item)->sample(index);
        info.position   = QPointF(s.value, s.added());
        info.sampleData = QVariant::fromValue(s);
        break;
    }
    case QwtPlotItem::Rtti_PlotBoxChart: {
        QwtBoxSample s  = static_cast< QwtPlotBoxChart* >(item)->sample(index);
        info.position   = QPointF(s.position, s.median);
        info.sampleData = QVariant::fromValue(s);
        break;
    }
    default:
        break;
    }
    return info;
}

// Check if an item is a supported series item (visible, with data)
static bool isSupportedSeriesItem(QwtPlotItem* item)
{
    if (!item || !item->isVisible()) {
        return false;
    }
    const int rtti = item->rtti();
    switch (rtti) {
    case QwtPlotItem::Rtti_PlotCurve:
    case QwtPlotItem::Rtti_PlotIntervalCurve:
    case QwtPlotItem::Rtti_PlotHistogram:
    case QwtPlotItem::Rtti_PlotTradingCurve:
    case QwtPlotItem::Rtti_PlotVectorField:
    case QwtPlotItem::Rtti_PlotSpectroCurve:
    case QwtPlotItem::Rtti_PlotBarChart:
    case QwtPlotItem::Rtti_PlotMultiBarChart:
    case QwtPlotItem::Rtti_PlotBoxChart:
        return seriesItemDataSize(item) > 0;
    default:
        return false;
    }
}

// Generic binary search: find first index where extractXValue(item, index) > targetX
static size_t genericUpperSampleIndex(QwtPlotItem* item, size_t size, double targetX)
{
    size_t lo = 0;
    size_t hi = size;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (extractXValue(item, mid) <= targetX) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return lo;
}

// Find the sample index at or just after targetX for any series item type
static size_t findUpperIndex(QwtPlotItem* item, double targetX)
{
    const size_t size = seriesItemDataSize(item);
    if (size == 0) {
        return 0;
    }
    switch (item->rtti()) {
    case QwtPlotItem::Rtti_PlotCurve:
        return qwtUpperSampleIndex< QPointF >(*static_cast< QwtPlotCurve* >(item)->data(),
                                              targetX,
                                              [](double x, const QPointF& p) -> bool { return x < p.x(); });
    case QwtPlotItem::Rtti_PlotBarChart:
        return qwtUpperSampleIndex< QPointF >(*static_cast< QwtPlotBarChart* >(item)->data(),
                                              targetX,
                                              [](double x, const QPointF& p) -> bool { return x < p.x(); });
    default:
        return genericUpperSampleIndex(item, size, targetX);
    }
}

class QwtPlotSeriesDataPicker::PrivateData
{
    QWT_DECLARE_PUBLIC(QwtPlotSeriesDataPicker)
public:
    PrivateData(QwtPlotSeriesDataPicker* p);
#if QwtPlotSeriesDataPicker_XGroup
    struct GroupKey
    {
        QwtPlot* plot { nullptr };
        QwtAxisId axis { QwtAxis::XBottom };
        // Get effective plot (if parasite plot with shared axis, return host plot)
        QwtPlot* effectivePlot() const
        {
            if (plot && plot->isParasitePlot() && plot->isParasiteShareAxis(axis)) {
                QwtPlot* host = plot->hostPlot();
                if (host)
                    return host;
            }
            return plot;
        }

        bool operator==(const GroupKey& o) const
        {
            if (plot == o.plot && axis == o.axis) {
                return true;
            }

            // Handle parasite axis case
            QwtPlot* effPlot1 = effectivePlot();
            QwtPlot* effPlot2 = o.effectivePlot();

            return (effPlot1 == effPlot2) && (axis == o.axis);
        }

        // Provide hash function for QHash
        friend inline size_t qHash(const GroupKey& key, uint seed = 0)
        {
            // Use qHash to hash pointer and integer
            auto h1 = qHash(reinterpret_cast< quintptr >(key.effectivePlot()), seed);
            auto h2 = qHash(key.axis, seed);

            // Combine hash values
            return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
        }
    };
    struct XGroup
    {
        GroupKey key;
        QString xValue;    // Common X value
        QList< int > fps;  // Indices into featurePoints list (not pointers, to avoid Qt6 QList reallocation issues)
    };
    QVector< XGroup > xGroups;
#endif
public:
    QwtPlotSeriesDataPicker::PickSeriesMode pickMode { QwtPlotSeriesDataPicker::PickYValue };
    QwtPlotSeriesDataPicker::TextPlacement textArea { QwtPlotSeriesDataPicker::TextPlaceAuto };
    QwtPlotSeriesDataPicker::InterpolationMode interpolationMode { QwtPlotSeriesDataPicker::LinearInterpolation };
    // Rendering related
    QBrush textBackgroundBrush { QColor(255, 255, 255, 180) };
    Qt::Alignment textAlignment { Qt::AlignLeft | Qt::AlignVCenter };
    // Recorded feature points
    int nearestSearchWindowSize { -5 };
    QList< FeaturePoint > featurePoints;
    int featurePointSize { 4 };      ///< Feature point size
    bool markFeaturePoint { true };  ///< Whether to mark captured feature points
    QPoint mousePos;
    bool enableShowXOnPicker { true };
    // Automatic multi column layout of the tracker text
    bool textColumnLayoutEnabled { true };  ///< Arrange the tracker text in columns when one column does not fit
    int maxTextColumns { 4 };               ///< Upper limit of the columns, 0 means "as many as fit"
    int textColumnSpacing { 12 };           ///< Spacing between two columns, in pixels
    QPoint textTrackerOffset {
        15,
        0
    };  ///< Tracker text offset; effective in TextFollowMouse mode (setting this prevents text from being too close to mouse cursor)
};

// ============================================================================
// Geometry of the tracker text
// ============================================================================

/*!
   @brief Measurement of the tracker text rows and of the resulting column layout

   The struct is only used internally: layoutTrackerText() measures every row
   once, calculateTextColumnLayout() decides how many columns are needed and
   trackerRect()/drawTracker() consume the result, so that measuring and
   painting always agree.
 */
struct QwtPlotSeriesDataPicker::TrackerTextLayout
{
    QList< TextRow > rows;       ///< Rows in reading order (column major blocks)
    QVector< qreal > rowWidths;  ///< Natural width of every row, in pixels
    TextColumnLayout columns;    ///< Column geometry
    qreal rowHeight { 0.0 };     ///< Height of a row, in pixels
    qreal columnSpacing { 0.0 }; ///< Spacing between two columns, in pixels
    qreal padding { 0.0 };       ///< Padding between the box border and the rows, in pixels
    qreal symbolSize { 0.0 };    ///< Edge length of the swatch of a series row, in pixels
    qreal symbolAdvance { 0.0 }; ///< Swatch plus the gap to the name of a series row, in pixels
    qreal indicatorWidth { 0.0 };  ///< Width of the "+N more" row, 0 when everything fits
    bool multiColumn { false };  ///< True when the rows have to be painted column by column

    // Whether there is anything to display at all
    bool isEmpty() const
    {
        return rows.isEmpty();
    }

    // Size of the tracker box, padding included
    QSizeF boxSize() const
    {
        return QSizeF(columns.width + 2.0 * padding, columns.height + 2.0 * padding);
    }

    // Index of the column a row belongs to; the overflow indicator continues after the last row
    int columnOfRow(int row) const
    {
        if (columns.rowsPerColumn <= 0) {
            return 0;
        }
        return qBound(0, row / columns.rowsPerColumn, columns.columns - 1);
    }
};

QwtPlotSeriesDataPicker::PrivateData::PrivateData(QwtPlotSeriesDataPicker* p) : q_ptr(p)
{
}

//===============================================================
// QwtPlotSeriesDataPicker
//===============================================================

QwtPlotSeriesDataPicker::QwtPlotSeriesDataPicker(QWidget* canvas) : QwtCanvasPicker(canvas), QWT_PIMPL_CONSTRUCT
{
    // Set tracking mode, always display tracking info
    setTrackerMode(QwtPicker::ActiveOnly);
    // Set rubber band to vertical line
    setRubberBand(QwtPicker::UserRubberBand);
    // Set state machine for point selection
    setStateMachine(new QwtPickerTrackerMachine);
    //
    QwtPlot* host = plot();
    if (host->isParasitePlot()) {
        host = host->hostPlot();
        if (!host) {
            host = plot();
        }
    }
    QList< QwtPlot* > allPlots = host->plotList();
    for (const QwtPlot* p : allPlots) {
        connect(p, &QwtPlot::itemAttached, this, &QwtPlotSeriesDataPicker::onPlotItemDetached);
    }
    connect(host, &QwtPlot::parasitePlotAttached, this, &QwtPlotSeriesDataPicker::onParasitePlotAttached);
}

QwtPlotSeriesDataPicker::~QwtPlotSeriesDataPicker()
{
}

/**
 * @brief Set pick mode
 * @param[in] mode Pick mode
 * @sa pickMode()
 */
void QwtPlotSeriesDataPicker::setPickMode(PickSeriesMode mode)

{
    QWT_D(d);
    if (mode == d->pickMode) {
        return;
    }
    d->pickMode = mode;
}

/**
 * @brief Get current pick mode
 * @return Current pick mode
 * @sa setPickMode()
 */
QwtPlotSeriesDataPicker::PickSeriesMode QwtPlotSeriesDataPicker::pickMode() const
{
    return m_data->pickMode;
}

/**
 * @brief Set text display area
 * @param[in] t Text placement option
 * @sa textArea()
 */
void QwtPlotSeriesDataPicker::setTextArea(QwtPlotSeriesDataPicker::TextPlacement t)
{
    m_data->textArea = t;
}

/**
 * @brief Get text display position
 * @return Text placement option
 * @sa setTextArea()
 */
QwtPlotSeriesDataPicker::TextPlacement QwtPlotSeriesDataPicker::textArea() const
{
    return m_data->textArea;
}

/**
 * @brief Set interpolation mode
 * @param[in] mode Interpolation mode
 * @sa interpolationMode()
 */
void QwtPlotSeriesDataPicker::setInterpolationMode(QwtPlotSeriesDataPicker::InterpolationMode mode)
{
    m_data->interpolationMode = mode;
}

/**
 * @brief Get interpolation mode
 * @return Current interpolation mode
 * @sa setInterpolationMode()
 */
QwtPlotSeriesDataPicker::InterpolationMode QwtPlotSeriesDataPicker::interpolationMode() const
{
    return m_data->interpolationMode;
}

/**
 * @brief Check if interpolation is enabled
 * @details If interpolation is enabled, when the mouse is not on a data point,
 *          the corresponding point on the connecting line will be interpolated.
 * @return True if interpolation is enabled
 * @sa interpolationMode()
 */
bool QwtPlotSeriesDataPicker::isInterpolation() const
{
    return m_data->interpolationMode != NoInterpolation;
}

/**
 * @brief Set nearest point search window size
 * @details Window size determines the search range for nearest points, avoiding full curve traversal.
 *          Window size can be set to negative values, which will use a percentage of curve point count:
 *          - 0: No window, search entire curve
 *          - Positive: Fixed window size (number of data points)
 *          - Negative: Adaptive window, uses percentage of total curve points (absolute value, e.g. -5 means 5%)
 * @param[in] windowSize Window size (default is -5)
 * @sa nearestSearchWindowSize()
 */
void QwtPlotSeriesDataPicker::setNearestSearchWindowSize(int windowSize)
{
    m_data->nearestSearchWindowSize = windowSize;
}

/**
 * @brief Get nearest point search window size
 * @return Window size (may be negative, see setNearestSearchWindowSize())
 * @sa setNearestSearchWindowSize()
 */
int QwtPlotSeriesDataPicker::nearestSearchWindowSize() const
{
    return m_data->nearestSearchWindowSize;
}

/**
 * @brief Enable/disable feature point drawing
 * @param[in] on Enable/disable
 * @sa isEnableDrawFeaturePoint()
 */
void QwtPlotSeriesDataPicker::setEnableDrawFeaturePoint(bool on)
{
    m_data->markFeaturePoint = on;
}

/**
 * @brief Check if feature point drawing is enabled
 * @return True if enabled
 * @sa setEnableDrawFeaturePoint()
 */
bool QwtPlotSeriesDataPicker::isEnableDrawFeaturePoint() const
{
    return m_data->markFeaturePoint;
}

/**
 * @brief Set drawn feature point size
 * @param[in] px Size in pixels
 * @sa drawFeaturePointSize()
 */
void QwtPlotSeriesDataPicker::setDrawFeaturePointSize(int px)
{
    m_data->featurePointSize = px;
}

/**
 * @brief Get drawn feature point size
 * @return Size in pixels
 * @sa setDrawFeaturePointSize()
 */
int QwtPlotSeriesDataPicker::drawFeaturePointSize() const
{
    return m_data->featurePointSize;
}

/**
 * @brief Set text area background brush
 * @param[in] br Background brush
 * @sa textBackgroundBrush()
 */
void QwtPlotSeriesDataPicker::setTextBackgroundBrush(const QBrush& br)
{
    m_data->textBackgroundBrush = br;
}

/**
 * @brief Get text area background brush
 * @return Background brush
 * @sa setTextBackgroundBrush()
 */
QBrush QwtPlotSeriesDataPicker::textBackgroundBrush() const
{
    return m_data->textBackgroundBrush;
}

/**
 * @brief Set text alignment
 * @param[in] al Alignment flags
 * @sa textAlignment()
 */
void QwtPlotSeriesDataPicker::setTextAlignment(Qt::Alignment al)
{
    m_data->textAlignment = al;
}

/**
 * @brief Get text alignment
 * @return Alignment flags
 * @sa setTextAlignment()
 */
Qt::Alignment QwtPlotSeriesDataPicker::textAlignment() const
{
    return m_data->textAlignment;
}

/**
 * @brief Enable/disable showing X value
 * @param[in] on Enable/disable
 * @sa isEnableShowXValue()
 */
void QwtPlotSeriesDataPicker::setEnableShowXValue(bool on)
{
    m_data->enableShowXOnPicker = on;
}

/**
 * @brief Check if showing X value is enabled
 * @return True if enabled
 * @sa setEnableShowXValue()
 */
bool QwtPlotSeriesDataPicker::isEnableShowXValue() const
{
    return m_data->enableShowXOnPicker;
}

/**
 * @brief Set the offset of tracker rectangle in TextFollowMouse mode
 *
 * This method configures the positional offset for the tracker rectangle when operating
 * in TextFollowMouse mode. The offset prevents the rectangle from being positioned
 * directly adjacent to the mouse cursor, which enhances visual clarity and prevents
 * the tracker from obscuring the text content beneath the cursor.
 *
 * @param offset The offset value in pixels. Positive values move the tracker away
 *               from the cursor position. Recommended values are typically between
 *               10-30 pixels for optimal user experience.
 * @note The offset is applied relative to the current mouse position.
 * @see textTrackerOffset()
 * @see TextPlacement
 */
void QwtPlotSeriesDataPicker::setTextTrackerOffset(const QPoint& offset)
{
    QWT_D(d);
    d->textTrackerOffset = offset;
}

/**
 * @brief Get the current tracker rectangle offset in TextFollowMouse mode
 *
 * This method returns the current offset value used to position the tracker rectangle
 * relative to the mouse cursor in TextFollowMouse mode. The offset ensures that the
 * tracker rectangle is not placed directly under the mouse, preventing visual
 * obstruction of the underlying content.
 *
 * @return The current offset as a QPoint, where x and y represent the horizontal
 *         and vertical offsets in pixels respectively.
 * @note A return value of QPoint(0, 0) indicates no offset is applied.
 * @see setTextTrackerOffset()
 * @see TextPlacement
 */
QPoint QwtPlotSeriesDataPicker::textTrackerOffset() const
{
    QWT_DC(d);
    return d->textTrackerOffset;
}

/*!
   @brief Enable or disable the automatic multi column layout of the tracker text
   @details When enabled (the default) the rows of the tracker text are arranged in
            two or more columns as soon as a single column would be taller than the
            plot area. A plot with a lot of series but little height can then show
            all values instead of clipping the trailing ones. Rows that do not fit
            even in the maximum number of columns are replaced by a "+N more" line
            instead of being squeezed into the box. Disable the layout to get the
            plain one row per series text back.
   @param on On/off
   @sa isTextColumnLayoutEnabled(), setMaxTextColumns()
 */
void QwtPlotSeriesDataPicker::setTextColumnLayoutEnabled(bool on)
{
    QWT_D(d);
    d->textColumnLayoutEnabled = on;
}

/*!
   @brief Check whether the tracker text is laid out in several columns when needed
   @return True when the automatic column layout is enabled
   @sa setTextColumnLayoutEnabled()
 */
bool QwtPlotSeriesDataPicker::isTextColumnLayoutEnabled() const
{
    QWT_DC(d);
    return d->textColumnLayoutEnabled;
}

/*!
   @brief Set the maximum number of columns of the tracker text
   @details The number of columns is always bounded by the width of the plot area, so
            this is only an upper limit that stops a very wide pick area from turning
            the text into a wall of tiny columns. 0 (or a negative value) removes the
            limit, the width of the plot area still applies.
   @param maxColumns Maximum number of columns, 0 for "as many as fit"
   @sa maxTextColumns(), setTextColumnLayoutEnabled()
 */
void QwtPlotSeriesDataPicker::setMaxTextColumns(int maxColumns)
{
    QWT_D(d);
    d->maxTextColumns = maxColumns;
}

/*!
   @brief Get the maximum number of columns of the tracker text
   @return Upper limit of the columns, 0 when unlimited
   @sa setMaxTextColumns()
 */
int QwtPlotSeriesDataPicker::maxTextColumns() const
{
    QWT_DC(d);
    return d->maxTextColumns;
}

/*!
   @brief Set the spacing between two columns of the tracker text
   @param px Spacing in pixels
   @sa textColumnSpacing()
 */
void QwtPlotSeriesDataPicker::setTextColumnSpacing(int px)
{
    QWT_D(d);
    d->textColumnSpacing = qMax(0, px);
}

/*!
   @brief Get the spacing between two columns of the tracker text
   @return Spacing in pixels
   @sa setTextColumnSpacing()
 */
int QwtPlotSeriesDataPicker::textColumnSpacing() const
{
    QWT_DC(d);
    return d->textColumnSpacing;
}

/*!
   @brief Get the number of columns the tracker text currently uses
   @details The value is measured with the current feature points, font and pick area,
            so it follows the size of the plot: a tall plot reports 1, a short one with
            a lot of series reports the number of columns the text is arranged in.
   @return Number of columns, 1 for the plain layout
   @sa setTextColumnLayoutEnabled()
 */
int QwtPlotSeriesDataPicker::textColumnCount() const
{
    return layoutTrackerText(trackerFont()).columns.columns;
}

/*!
   @brief Get the geometry of the tracker text
   @details Measures the rows with the current feature points, the tracker font and the pick area
            and reports how they are arranged; useful for hosts that want to know whether the text
            is arranged in columns and how many rows had to be left out.
   @return Layout of the tracker text; when nothing is displayed the layout reports zero
           rows, so visibleRows and hiddenRows are 0 as well
   @sa textColumnCount(), calculateTextColumnLayout()
 */
QwtPlotSeriesDataPicker::TextColumnLayout QwtPlotSeriesDataPicker::textColumnLayout() const
{
    return layoutTrackerText(trackerFont()).columns;
}

QwtText QwtPlotSeriesDataPicker::trackerText(const QPoint& pos) const
{
    if (!isEnabled()) {
        return QwtText();
    }
    const QwtPlot* currentPlot = plot();
    if (!currentPlot) {
        return QwtText();
    }
    // Also search host plot if any
    QString text;

    QWT_DC(d);
    if (d->featurePoints.isEmpty()) {
        return QwtText();
    }
    text = valueString(d->featurePoints);
    if (text.isEmpty()) {
        // Fall back to default tracker text
        return QwtPicker::trackerText(pos);
    }

    QwtText trackerText(text);
    trackerText.setRenderFlags(int(d->textAlignment) | Qt::TextWordWrap);
    trackerText.setBackgroundBrush(d->textBackgroundBrush);

    return trackerText;
}

QString QwtPlotSeriesDataPicker::valueString(const QList< FeaturePoint >& fps) const
{
    if (fps.isEmpty()) {
        return {};
    }

    auto fmtX = [ & ](const FeaturePoint& fp) -> QString {
        if (!fp.item) {
            return QString::number(fp.feature.x());
        }
        QwtPlot* p = fp.item->plot();
        if (!p) {
            return QString::number(fp.feature.x());
        }
        return formatAxisValue(fp.feature.x(), fp.item->xAxis(), p);
    };
    auto fmtY = [ & ](const FeaturePoint& fp) -> QString {
        if (!fp.item) {
            return QString::number(fp.feature.y());
        }
        QwtPlot* p = fp.item->plot();
        if (!p) {
            return QString::number(fp.feature.y());
        }
        return formatAxisValue(fp.feature.y(), fp.item->yAxis(), p);
    };

    // Format type-specific sample detail (returns empty for simple QPointF types)
    auto sampleDetail = [ &fmtY ](const FeaturePoint& fp) -> QString {
        if (!fp.sampleData.isValid()) {
            return fmtY(fp);
        }
        if (fp.sampleData.canConvert< QwtOHLCSample >()) {
            auto s = fp.sampleData.value< QwtOHLCSample >();
            return QString("O:%1 H:%2 L:%3 C:%4")
                .arg(QString::number(s.open, 'g', 6),
                     QString::number(s.high, 'g', 6),
                     QString::number(s.low, 'g', 6),
                     QString::number(s.close, 'g', 6));
        }
        if (fp.sampleData.canConvert< QwtIntervalSample >()) {
            auto s = fp.sampleData.value< QwtIntervalSample >();
            return QString("[%1, %2]")
                .arg(QString::number(s.interval.minValue(), 'g', 6), QString::number(s.interval.maxValue(), 'g', 6));
        }
        if (fp.sampleData.canConvert< QwtVectorFieldSample >()) {
            auto s     = fp.sampleData.value< QwtVectorFieldSample >();
            double mag = std::sqrt(s.vx * s.vx + s.vy * s.vy);
            return QString("v:(%1,%2) |v|=%3")
                .arg(QString::number(s.vx, 'g', 4), QString::number(s.vy, 'g', 4), QString::number(mag, 'g', 4));
        }
        if (fp.sampleData.canConvert< QwtBoxSample >()) {
            auto s = fp.sampleData.value< QwtBoxSample >();
            return QString("Med:%1 Q1:%2 Q3:%3 [%4-%5]")
                .arg(QString::number(s.median, 'g', 6),
                     QString::number(s.q1, 'g', 6),
                     QString::number(s.q3, 'g', 6),
                     QString::number(s.whiskerLower, 'g', 6),
                     QString::number(s.whiskerUpper, 'g', 6));
        }
        if (fp.sampleData.canConvert< QwtSetSample >()) {
            auto s = fp.sampleData.value< QwtSetSample >();
            QStringList parts;
            for (double v : s.set) {
                parts << QString::number(v, 'g', 4);
            }
            return QString("[%1]").arg(parts.join(","));
        }
        if (fp.sampleData.canConvert< QwtPoint3D >()) {
            auto p = fp.sampleData.value< QwtPoint3D >();
            return QString("(%1, %2, %3)")
                .arg(QString::number(p.x(), 'g', 6), QString::number(p.y(), 'g', 6), QString::number(p.z(), 'g', 6));
        }
        return fmtY(fp);
    };

    QString out;

    if (pickMode() == PickYValue) {
#if QwtPlotSeriesDataPicker_XGroup
        QWT_DC(d);
        if (!isEnableShowXValue()) {
            // Do not show X value
            for (int i = 0; i < fps.size(); ++i) {
                if (i > 0)
                    out += "<br/>";
                const FeaturePoint& fp = fps[ i ];
                QString stry           = sampleDetail(fp);
                out += QString(R"(<font color="%1">■</font>%2:<b>%3</b>)")
                           .arg(QwtPlotStyling::color(fp.item).name(), fp.item->title().text(), stry);
            }
        } else {

            // Show X value, grouped by X axis
            for (int ig = 0; ig < d->xGroups.size(); ++ig) {
                const PrivateData::XGroup& g = d->xGroups[ ig ];
                QwtPlot* plot                = g.key.plot;
                if (!plot || g.fps.isEmpty())
                    continue;

                // Check whether X axis is visible
                bool isAxisVisible = false;

                if (g.key.axis == QwtAxis::XTop) {
                    isAxisVisible = plot->isAxisVisible(QwtAxis::XTop);
                } else if (g.key.axis == QwtAxis::XBottom) {
                    isAxisVisible = plot->isAxisVisible(QwtAxis::XBottom);
                } else {
                    // Axes at other positions, treat as visible by default
                    isAxisVisible = true;
                }

                // If X axis is not visible, do not show X value
                if (!isAxisVisible) {
                    // Directly show curve data without X axis title
                    for (int il = 0; il < g.fps.size(); ++il) {
                        const FeaturePoint& fp = fps[ g.fps[ il ] ];
                        if (!out.isEmpty())
                            out += "<br/>";
                        QString stry = sampleDetail(fp);
                        out += QString(R"(<font color="%1">■</font>%2: <b>%3</b>)")
                                   .arg(QwtPlotStyling::color(fp.item).name(), fp.item->title().text(), stry);
                    }
                } else {
                    // X axis visible, show group header
                    if (!out.isEmpty())
                        out += "<br/>";

                    // Get X axis title
                    QString axisTitle;
                    if (g.key.axis == QwtAxis::XTop) {
                        axisTitle = plot->axisTitle(QwtAxis::XTop).text();
                    } else if (g.key.axis == QwtAxis::XBottom) {
                        axisTitle = plot->axisTitle(QwtAxis::XBottom).text();
                    }

                    if (axisTitle.isEmpty()) {
                        out += QString("<b>%1</b>").arg(g.xValue);
                    } else {
                        // Show X axis title and shared X value
                        out += QString("<b>%1: %2</b>").arg(axisTitle, g.xValue);
                    }

                    // Add all curves and their Y values within this group
                    for (int il = 0; il < g.fps.size(); ++il) {
                        const FeaturePoint& fp = fps[ g.fps[ il ] ];
                        out += "<br/>";
                        QString stry = sampleDetail(fp);
                        out += QString(R"(<font color="%1">■</font>%2: <b>%3</b>)")
                                   .arg(QwtPlotStyling::color(fp.item).name(), fp.item->title().text(), stry);
                    }
                }
            }

            // If no grouping, fall back to non-grouped display (backup)
            if (out.isEmpty()) {
                for (int i = 0; i < fps.size(); ++i) {
                    if (i > 0)
                        out += "<br/>";
                    const FeaturePoint& fp = fps[ i ];
                    QString stry           = fmtY(fp);
                    out += QString(R"(<font color="%1">■</font>%2:<b>%3</b>)")
                               .arg(QwtPlotStyling::color(fp.item).name(), fp.item->title().text(), stry);
                }
            }
        }
#else
        if (isEnableShowXValue()) {
            // Show X value
            const FeaturePoint& fp = fps.first();
            out += fmtX(fp);
            out += "<br/>";
        }
        for (int i = 0; i < fps.size(); ++i) {
            if (i > 0) {
                out += "<br/>";
            }
            const FeaturePoint& fp = fps[ i ];
            QString stry           = sampleDetail(fp);
            out += QString(R"(<font color="%1">■</font>%2:<b>%3</b>)")
                       .arg(QwtPlotStyling::color(fp.item).name(), fp.item->title().text(), stry);
        }
#endif
    } else {
        // PickNearestPoint mode
        if (!isEnableShowXValue()) {
            // Show Y/detail value only
            for (int i = 0; i < fps.size(); ++i) {
                if (i > 0)
                    out += "<br/>";
                out += sampleDetail(fps[ i ]);
            }
        } else {
            // Show full coordinates (X, Y) with type-specific detail
            for (int i = 0; i < fps.size(); ++i) {
                if (i > 0)
                    out += "<br/>";
                const FeaturePoint& fp = fps[ i ];
                if (fp.sampleData.isValid()) {
                    out += QString("%1 %2").arg(fmtX(fp), sampleDetail(fp));
                } else {
                    out += QString("(%1, %2)").arg(fmtX(fp), fmtY(fp));
                }
            }
        }
    }
    return out;
}

/*!
   @brief Build the rows the tracker text is made of

   @details A row is either a header (the shared X value or the title of an X axis
            group) or a series line (swatch, name and value). valueString() turns them
            into the HTML of the plain one column text, the multi column layout
            measures and paints them directly.
   @param fps Feature points picked at the current position
   @return Rows in reading order
   @sa valueString(), setTextColumnLayoutEnabled()
 */
QList< QwtPlotSeriesDataPicker::TextRow > QwtPlotSeriesDataPicker::textRows(const QList< FeaturePoint >& fps) const
{
    QList< TextRow > rows;
    if (fps.isEmpty()) {
        return rows;
    }

    auto fmtX = [ & ](const FeaturePoint& fp) -> QString {
        if (!fp.item) {
            return QString::number(fp.feature.x());
        }
        QwtPlot* p = fp.item->plot();
        if (!p) {
            return QString::number(fp.feature.x());
        }
        return formatAxisValue(fp.feature.x(), fp.item->xAxis(), p);
    };
    auto fmtY = [ & ](const FeaturePoint& fp) -> QString {
        if (!fp.item) {
            return QString::number(fp.feature.y());
        }
        QwtPlot* p = fp.item->plot();
        if (!p) {
            return QString::number(fp.feature.y());
        }
        return formatAxisValue(fp.feature.y(), fp.item->yAxis(), p);
    };
    // Format type-specific sample detail (returns empty for simple QPointF types)
    auto sampleDetail = [ &fmtY ](const FeaturePoint& fp) -> QString {
        if (!fp.sampleData.isValid()) {
            return fmtY(fp);
        }
        if (fp.sampleData.canConvert< QwtOHLCSample >()) {
            auto s = fp.sampleData.value< QwtOHLCSample >();
            return QString("O:%1 H:%2 L:%3 C:%4")
                .arg(QString::number(s.open, 'g', 6),
                     QString::number(s.high, 'g', 6),
                     QString::number(s.low, 'g', 6),
                     QString::number(s.close, 'g', 6));
        }
        if (fp.sampleData.canConvert< QwtIntervalSample >()) {
            auto s = fp.sampleData.value< QwtIntervalSample >();
            return QString("[%1, %2]")
                .arg(QString::number(s.interval.minValue(), 'g', 6), QString::number(s.interval.maxValue(), 'g', 6));
        }
        if (fp.sampleData.canConvert< QwtVectorFieldSample >()) {
            auto s     = fp.sampleData.value< QwtVectorFieldSample >();
            double mag = std::sqrt(s.vx * s.vx + s.vy * s.vy);
            return QString("v:(%1,%2) |v|=%3")
                .arg(QString::number(s.vx, 'g', 4), QString::number(s.vy, 'g', 4), QString::number(mag, 'g', 4));
        }
        if (fp.sampleData.canConvert< QwtBoxSample >()) {
            auto s = fp.sampleData.value< QwtBoxSample >();
            return QString("Med:%1 Q1:%2 Q3:%3 [%4-%5]")
                .arg(QString::number(s.median, 'g', 6),
                     QString::number(s.q1, 'g', 6),
                     QString::number(s.q3, 'g', 6),
                     QString::number(s.whiskerLower, 'g', 6),
                     QString::number(s.whiskerUpper, 'g', 6));
        }
        if (fp.sampleData.canConvert< QwtSetSample >()) {
            auto s = fp.sampleData.value< QwtSetSample >();
            QStringList parts;
            for (double v : s.set) {
                parts << QString::number(v, 'g', 4);
            }
            return QString("[%1]").arg(parts.join(","));
        }
        if (fp.sampleData.canConvert< QwtPoint3D >()) {
            auto p = fp.sampleData.value< QwtPoint3D >();
            return QString("(%1, %2, %3)")
                .arg(QString::number(p.x(), 'g', 6), QString::number(p.y(), 'g', 6), QString::number(p.z(), 'g', 6));
        }
        return fmtY(fp);
    };

    // A series row: swatch, name and value
    auto seriesRow = [](const FeaturePoint& fp, const QString& name, const QString& value) -> TextRow {
        TextRow row;
        row.text  = name;
        row.value = value;
        if (fp.item) {
            row.symbolColor = QwtPlotStyling::color(fp.item);
        }
        return row;
    };

    if (pickMode() == PickYValue) {
        if (isEnableShowXValue()) {
            TextRow header;
            header.isHeader = true;
            header.text     = fmtX(fps.first());
            rows.append(header);
        }
        rows.reserve(rows.size() + fps.size());
        for (int i = 0; i < fps.size(); ++i) {
            const FeaturePoint& fp = fps.at(i);
            rows.append(seriesRow(fp, fp.item ? fp.item->title().text() : QString(), sampleDetail(fp)));
        }
    } else {
        // PickNearestPoint: the rows only carry the values, the name of the series is
        // not part of the plain text either
        rows.reserve(fps.size());
        for (int i = 0; i < fps.size(); ++i) {
            const FeaturePoint& fp = fps.at(i);
            TextRow row;
            row.boldValue = false;
            if (!isEnableShowXValue()) {
                row.value = sampleDetail(fp);
            } else if (fp.sampleData.isValid()) {
                row.text  = fmtX(fp);
                row.value = sampleDetail(fp);
            } else {
                row.text  = QStringLiteral("(%1,").arg(fmtX(fp));
                row.value = QStringLiteral(" %1)").arg(fmtY(fp));
            }
            rows.append(row);
        }
    }
    return rows;
}

/**
 * @brief Compute the column layout of the rows of the tracker text

   @details A single column is kept as long as every row fits into the available height,
            which is the plain tracker text. Otherwise the rows are distributed over as
            few columns as possible: the column count grows until the rows fit both the
            available height and the available width, so a short plot with many series
            shows them side by side instead of clipping the trailing ones. The columns are
            filled column major (the second column continues below the last row of the
            first one) to keep the reading order top to bottom.
            The column count is bounded by maxColumns and by the width of the area. If even
            the widest arrangement cannot show every row, the layout reports the rows that
            can be displayed plus the ones that have to be left out, so that the caller can
            draw a "+N more" row in the last cell instead of overflowing the box.

   @param rowWidths Natural width of every row, in pixels
   @param rowHeight Height of a row, in pixels
   @param columnSpacing Horizontal space between two columns, in pixels
   @param available Area the text has to fit into
   @param maxColumns Upper limit of the columns, 0 or negative means "as many as fit"
   @param overflowRowWidth Width of the row that reports the rows which do not fit
   @return Layout of the rows; the column widths never exceed the available width when
           the available width is at least one column wide
   @sa layoutTrackerText(), TextColumnLayout
 */
QwtPlotSeriesDataPicker::TextColumnLayout QwtPlotSeriesDataPicker::calculateTextColumnLayout(
    const QVector< qreal >& rowWidths,
    qreal rowHeight,
    qreal columnSpacing,
    const QSizeF& available,
    int maxColumns,
    qreal overflowRowWidth)
{
    TextColumnLayout layout;
    const int rowCount = rowWidths.size();
    if (rowCount <= 0) {
        return layout;
    }

    const qreal rowH     = qMax< qreal >(rowHeight, 1.0);
    const qreal availW   = qMax< qreal >(available.width(), 1.0);
    const qreal availH   = qMax< qreal >(available.height(), rowH);
    const qreal spacing  = qMax< qreal >(columnSpacing, 0.0);
    const int maxColumns_ = (maxColumns > 0) ? qMin(maxColumns, rowCount) : rowCount;
    // Number of rows a full column can hold
    const int fullRows = qMax(1, static_cast< int >(std::floor(availH / rowH + 1e-6)));

    // Width of every column when the rows are spread over the columns column major
    auto distribute = [ & ](int columns, int rowsPerColumn, int visibleRows, qreal overflowWidth) {
        QVector< qreal > widths(columns, 0.0);
        const int rowsToDistribute = qMin(visibleRows, rowCount);
        for (int i = 0; i < rowsToDistribute; ++i) {
            const int column = qBound(0, i / rowsPerColumn, columns - 1);
            widths[ column ]  = qMax(widths.at(column), rowWidths.at(i));
        }
        if (overflowWidth > 0.0 && visibleRows < rowCount) {
            const int column = qBound(0, visibleRows / rowsPerColumn, columns - 1);
            widths[ column ]  = qMax(widths.at(column), overflowWidth);
        }
        return widths;
    };
    auto totalWidth = [ & ](const QVector< qreal >& widths) {
        qreal width = 0.0;
        for (qreal columnWidth : widths) {
            width += columnWidth;
        }
        if (!widths.isEmpty()) {
            width += (widths.size() - 1) * spacing;
        }
        return width;
    };
    auto applyLayout = [ & ](int columns, int rowsPerColumn, int visibleRows, const QVector< qreal >& widths) {
        layout.columns        = columns;
        layout.rowsPerColumn  = rowsPerColumn;
        layout.visibleRows    = visibleRows;
        layout.hiddenRows     = qMax(0, rowCount - visibleRows);
        layout.columnWidths   = widths;
        layout.width          = totalWidth(widths);
        layout.height         = rowsPerColumn * rowH;
    };

    // Everything fits into one column: keep the plain tracker text
    if (rowCount <= fullRows) {
        qreal width = 0.0;
        for (qreal rowWidth : rowWidths) {
            width = qMax(width, rowWidth);
        }
        applyLayout(1, rowCount, rowCount, QVector< qreal > { qMin(width, availW) });
        return layout;
    }

    // Not one column tall enough: look for the smallest column count that shows every row
    for (int columns = 2; columns <= maxColumns_; ++columns) {
        const int rowsPerColumn = (rowCount + columns - 1) / columns;
        if (rowsPerColumn > fullRows) {
            // The columns would still be taller than the area
            continue;
        }
        const QVector< qreal > widths = distribute(columns, rowsPerColumn, rowCount, 0.0);
        if (totalWidth(widths) > availW + 0.5) {
            // No horizontal room for that many columns
            continue;
        }
        applyLayout(columns, rowsPerColumn, rowCount, widths);
        return layout;
    }

    // Even the maximum column count does not show every row: use the widest arrangement
    // that fits and leave the rows that overflow to the "+N more" row
    int widestColumns       = 1;
    QVector< qreal > widths = distribute(1, fullRows, qMin(rowCount, fullRows), overflowRowWidth);
    for (int columns = 1; columns <= maxColumns_; ++columns) {
        const QVector< qreal > candidate = distribute(columns, fullRows, qMin(rowCount, columns * fullRows), overflowRowWidth);
        if (totalWidth(candidate) <= availW + 0.5) {
            widestColumns = columns;
            widths        = candidate;
        }
    }

    // One cell has to report the rows that are left out; when there is only a single cell
    // there is no room for it
    int capacity    = qMax(1, widestColumns * fullRows);
    int visibleRows = (capacity >= 2) ? (capacity - 1) : capacity;
    visibleRows     = qBound(0, visibleRows, rowCount);
    const int rowsPerColumn = qMax(1, (visibleRows + widestColumns - 1) / widestColumns);
    QVector< qreal > fittedWidths = distribute(widestColumns, rowsPerColumn, visibleRows, overflowRowWidth);

    // Rows that are wider than the area are elided while painting, the box itself never
    // grows beyond the area
    qreal fittedWidth = totalWidth(fittedWidths);
    if (fittedWidth > availW) {
        for (qreal& columnWidth : fittedWidths) {
            columnWidth = qMin(columnWidth, availW);
        }
        fittedWidth = totalWidth(fittedWidths);
        if (fittedWidth > availW) {
            // Still too wide: fall back to a single column clipped to the area
            widestColumns = 1;
            fittedWidths  = QVector< qreal > { qMin(fittedWidths.constFirst(), availW) };
            fittedWidth   = fittedWidths.constFirst();
        }
    }
    applyLayout(widestColumns, rowsPerColumn, visibleRows, fittedWidths);
    return layout;
}

/*!
   @brief Measure the tracker text rows and compute their column layout
   @param font Font the tracker text is painted with
   @return Measurement result, empty when there is nothing to display
   @sa calculateTextColumnLayout(), drawTrackerText()
 */
QwtPlotSeriesDataPicker::TrackerTextLayout QwtPlotSeriesDataPicker::layoutTrackerText(const QFont& font) const
{
    TrackerTextLayout layout;
    if (!isEnabled() || !plot()) {
        return layout;
    }
    QWT_DC(d);
    layout.rows = textRows(d->featurePoints);
    if (layout.rows.isEmpty()) {
        return layout;
    }

    // The value of a series row is drawn in bold
    QFont boldFont = font;
    boldFont.setBold(true);
    const QFontMetricsF fm(font);
    const QFontMetricsF boldFm(boldFont);

    layout.rowHeight     = qMax(fm.height(), boldFm.height()) + TRACKER_TEXT_ROW_SPACING;
    layout.padding       = TRACKER_TEXT_PADDING;
    layout.columnSpacing = textColumnSpacing();

    layout.symbolSize    = qRound(fm.height() * 0.6);
    layout.symbolAdvance = layout.symbolSize + TRACKER_TEXT_SYMBOL_GAP;
    layout.rowWidths.reserve(layout.rows.size());
    for (int i = 0; i < layout.rows.size(); ++i) {
        const TextRow& row = layout.rows.at(i);
        qreal width = 0.0;
        if (row.isHeader) {
            const QFontMetricsF& rowFm = row.boldText ? boldFm : fm;
            width                      = rowFm.horizontalAdvance(row.text);
        } else {
            if (row.symbolColor.isValid() && !row.text.isEmpty()) {
                width += layout.symbolAdvance;
            }
            if (!row.text.isEmpty()) {
                width += fm.horizontalAdvance(row.text);
                if (!row.value.isEmpty()) {
                    width += fm.horizontalAdvance(TRACKER_TEXT_VALUE_GAP);
                }
            }
            if (!row.value.isEmpty()) {
                width += (row.boldValue ? boldFm : fm).horizontalAdvance(row.value);
            }
        }
        layout.rowWidths.append(width);
    }

    if (!d->textColumnLayoutEnabled) {
        // Plain layout, QwtPicker paints the text of trackerText()
        return layout;
    }

    const QRect pickRect = pickArea().boundingRect().toRect();
    const QSizeF available(qMax< qreal >(pickRect.width() - 2 * TRACKER_TEXT_MARGIN - 2 * layout.padding, 1.0),
                           qMax< qreal >(pickRect.height() - 2 * TRACKER_TEXT_MARGIN - 2 * layout.padding, 1.0));

    // The width of the "+N more" row depends on how many rows are left out, so the layout
    // is computed with a pessimistic text first and recomputed when the real one is wider
    qreal indicatorWidth = boldFm.horizontalAdvance(tr("+%1 more").arg(layout.rows.size()));
    layout.columns       = calculateTextColumnLayout(
        layout.rowWidths, layout.rowHeight, layout.columnSpacing, available, d->maxTextColumns, indicatorWidth);
    if (layout.columns.hiddenRows > 0) {
        const qreal exactWidth = boldFm.horizontalAdvance(tr("+%1 more").arg(layout.columns.hiddenRows));
        if (qAbs(exactWidth - indicatorWidth) > 0.5) {
            layout.columns = calculateTextColumnLayout(
                layout.rowWidths, layout.rowHeight, layout.columnSpacing, available, d->maxTextColumns, exactWidth);
        }
        layout.indicatorWidth = exactWidth;
    }
    layout.multiColumn = (layout.columns.columns > 1) || (layout.columns.hiddenRows > 0);
    return layout;
}

/*!
   @brief Draw the tracker text of a multi column layout
   @details The background of the whole box is painted first, then every row is painted
            into its cell. A row that is wider than its column is elided, the values keep
            their full text whenever there is room for them.
   @param painter Painter
   @param rect Rectangle of the tracker box
   @param layout Layout to paint, as returned by layoutTrackerText()
   @sa layoutTrackerText()
 */
void QwtPlotSeriesDataPicker::drawTrackerText(QPainter* painter, const QRect& rect, const TrackerTextLayout& layout) const
{
    // Background of the box, the counterpart of the background brush of a QwtText
    const QBrush background = textBackgroundBrush();
    if (background.style() != Qt::NoBrush) {
        painter->save();
        painter->setPen(Qt::NoPen);
        painter->setBrush(background);
        painter->drawRect(rect);
        painter->restore();
    }

    painter->save();

    const QFont normalFont = painter->font();
    QFont boldFont         = normalFont;
    boldFont.setBold(true);
    const QFontMetricsF fm(normalFont);
    const QFontMetricsF boldFm(boldFont);
    const QColor textColor  = painter->pen().color();
    const qreal gapWidth    = fm.horizontalAdvance(TRACKER_TEXT_VALUE_GAP);

    // Paint one row of the text
    auto drawRow = [ & ](const TextRow& row, const QRectF& cell) {
        painter->setFont(normalFont);
        painter->setPen(textColor);
        qreal left   = cell.left();
        qreal width  = qMax< qreal >(cell.width(), 0.0);
        const qreal top    = cell.top();
        const qreal height = cell.height();
        const int flags    = Qt::AlignLeft | Qt::AlignVCenter;

        if (row.isHeader) {
            const QFontMetricsF& rowFm = row.boldText ? boldFm : fm;
            painter->setFont(row.boldText ? boldFont : normalFont);
            const QString text = rowFm.elidedText(row.text, Qt::ElideRight, width);
            QwtPainter::drawText(painter, QRectF(left, top, width, height), flags, text);
            return;
        }

        if (row.symbolColor.isValid() && !row.text.isEmpty()) {
            painter->save();
            painter->setPen(Qt::NoPen);
            painter->setBrush(row.symbolColor);
            const qreal symbolTop = top + (height - layout.symbolSize) / 2.0;
            painter->drawRect(QRectF(left, symbolTop, layout.symbolSize, layout.symbolSize));
            painter->restore();
            painter->setPen(textColor);
            left += layout.symbolAdvance;
            width = qMax< qreal >(width - layout.symbolAdvance, 0.0);
        }

        const QFontMetricsF& valueFm = row.boldValue ? boldFm : fm;
        if (row.text.isEmpty()) {
            // Value only
            if (!row.value.isEmpty()) {
                painter->setFont(row.boldValue ? boldFont : normalFont);
                QwtPainter::drawText(
                    painter, QRectF(left, top, width, height), flags, valueFm.elidedText(row.value, Qt::ElideRight, width));
            }
            return;
        }

        // Name and value: the value keeps its full text, the name is elided when needed
        const qreal valueWidth = row.value.isEmpty() ? 0.0 : valueFm.horizontalAdvance(row.value);
        const qreal gap        = row.value.isEmpty() ? 0.0 : gapWidth;
        const qreal nameWidth  = qMax< qreal >(width - valueWidth - gap, 0.0);
        QString name           = fm.elidedText(row.text, Qt::ElideRight, nameWidth);
        if (!row.value.isEmpty()) {
            name += TRACKER_TEXT_VALUE_GAP;
        }
        painter->setFont(normalFont);
        QwtPainter::drawText(painter, QRectF(left, top, nameWidth + gap, height), flags, name);
        if (!row.value.isEmpty()) {
            painter->setFont(row.boldValue ? boldFont : normalFont);
            QwtPainter::drawText(
                painter, QRectF(left + nameWidth + gap, top, valueWidth, height), flags, row.value);
        }
    };

    const QPointF origin = QPointF(rect.left(), rect.top()) + QPointF(layout.padding, layout.padding);
    const int rowsPerColumn = qMax(1, layout.columns.rowsPerColumn);
    qreal x                 = origin.x();
    for (int column = 0; column < layout.columns.columns; ++column) {
        const qreal columnWidth =
            (column < layout.columns.columnWidths.size()) ? layout.columns.columnWidths.at(column) : 0.0;
        qreal y = origin.y();
        for (int row = column * rowsPerColumn; row < layout.columns.visibleRows; ++row) {
            const int rowInColumn = row - column * rowsPerColumn;
            if (rowInColumn >= rowsPerColumn) {
                break;
            }
            drawRow(layout.rows.at(row), QRectF(x, y, columnWidth, layout.rowHeight));
            y += layout.rowHeight;
        }
        // The row that reports the ones which do not fit continues after the last visible row
        if (layout.columns.hiddenRows > 0 && layout.columnOfRow(layout.columns.visibleRows) == column) {
            const int rowInColumn = layout.columns.visibleRows - column * rowsPerColumn;
            if (rowInColumn < rowsPerColumn) {
                TextRow moreRow;
                moreRow.isHeader  = true;
                moreRow.boldText  = true;
                moreRow.text      = tr("+%1 more").arg(layout.columns.hiddenRows);
                drawRow(moreRow, QRectF(x, origin.y() + rowInColumn * layout.rowHeight, columnWidth, layout.rowHeight));
            }
        }
        x += columnWidth + layout.columnSpacing;
    }

    painter->restore();
}

/**
 * @brief Draw captured feature points
 *
 * Renders all captured feature points using the provided painter.
 *
 * @note Control visibility via setEnableDrawFeaturePoint()
 * @param painter Drawing context
 */
void QwtPlotSeriesDataPicker::drawAllFeaturePoints(QPainter* painter) const
{
    QWT_DC(d);
    const QList< QwtPlotSeriesDataPicker::FeaturePoint >& pickedFeatureDatas = d->featurePoints;
    for (int i = 0; i < pickedFeatureDatas.size(); ++i) {
        const QwtPlotSeriesDataPicker::FeaturePoint& fp = pickedFeatureDatas[ i ];
        QwtPlot* itemPlot                               = fp.item->plot();
        drawFeaturePoint(painter, itemPlot, fp.item, fp.feature);
    }
}

/**
 * @brief Draw a single feature point on the plot
 *
 * This virtual method is responsible for rendering individual feature points
 * on the QwtPlot canvas. Users can override this function to implement
 * custom drawing styles for feature points (e.g., different shapes, colors,
 * or visual effects).
 *
 * The default implementation draws a circular point at the specified position:
 * - Size: determined by drawFeaturePointSize()
 * - Border: 1-pixel outline using the curve color
 * - Fill: solid fill with the curve color darkened by 150%
 *
 * @param painter The QPainter object for drawing operations
 * @param plot Reference to the QwtPlot widget where drawing occurs
 * @param item The curve item associated with this feature point
 * @param itemPoint The coordinates of the feature point in plot coordinates
 *
 * @see drawFeaturePointSize()
 * @see setDrawFeaturePointSize()
 * @see drawAllFeaturePoints()
 */
void QwtPlotSeriesDataPicker::drawFeaturePoint(QPainter* painter,
                                               const QwtPlot* plot,
                                               const QwtPlotItem* item,
                                               const QPointF& itemPoint) const
{
    if (!plot || !item) {
        return;
    }
    QWT_DC(d);
    const QwtScaleMap xMap = plot->canvasMap(item->xAxis());
    const QwtScaleMap yMap = plot->canvasMap(item->yAxis());
    // Transform point to screen coordinates
    QPointF screenPos = QwtScaleMap::transform(xMap, yMap, itemPoint);
    QColor itemColor  = QwtPlotStyling::color(item, Qt::black);
    // Draw the point
    painter->save();
    QColor fillColor = itemColor.darker(150);  // 150% darker, adjustable as needed
    // Set pen (border)
    painter->setPen(QPen(fillColor, 1));
    // Set brush (fill)
    painter->setBrush(QBrush(fillColor));
    painter->drawEllipse(screenPos.toPoint(), d->featurePointSize, d->featurePointSize);
    painter->restore();
}

void QwtPlotSeriesDataPicker::move(const QPoint& pos)
{
    updateFeaturePoint(pos);
    QwtPicker::move(pos);
}

/**
 * @brief Handle mouse press events on the widget
 * @details Emits clicked() for left-button presses, after updating feature points
 *          at the press position to ensure featurePoints() returns accurate data.
 *          Then delegates to base class for normal picker transition handling.
 * @param event The mouse press event
 */
void QwtPlotSeriesDataPicker::widgetMousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QPoint pos = event->pos();
        updateFeaturePoint(pos);
        emit clicked(this, pos);
    }
    QwtPicker::widgetMousePressEvent(event);
}

/**
 * @brief Handle mouse double-click events on the widget
 * @details Emits doubleClicked() for left-button double-clicks.
 *          A double-click also triggers clicked() (via widgetMousePressEvent)
 *          before this signal. Then delegates to base class.
 * @param event The mouse double-click event
 */
void QwtPlotSeriesDataPicker::widgetMouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        QPoint pos = event->pos();
        emit doubleClicked(this, pos);
    }
    QwtPicker::widgetMouseDoubleClickEvent(event);
}

/**
 * @brief Returns the list of feature points currently picked by the tracker
 * @return Copy of the internal FeaturePoint list
 * @note Call from a clicked/doubleClicked signal handler to get data at the click position
 */
QList< QwtPlotSeriesDataPicker::FeaturePoint > QwtPlotSeriesDataPicker::featurePoints() const
{
    QWT_DC(d);
    return d->featurePoints;
}

QString QwtPlotSeriesDataPicker::formatAxisValue(double value, int axisId, QwtPlot* plot) const
{
    if (!plot) {
        return QString::number(value);
    }

    // Get the axis scale drawer
    const QwtScaleDraw* scaleDraw = plot->axisScaleDraw(axisId);
    if (scaleDraw) {
        // Use the axis formatter
        QwtText text = scaleDraw->label(value);
        return text.text();
    }

    // Fall back to default numeric display
    return QString::number(value);
}

void QwtPlotSeriesDataPicker::updateFeaturePoint(const QPoint& pos)
{
    const QwtPlot* currentPlot = plot();
    if (!currentPlot) {
        return;
    }
    m_data->mousePos = pos;
    switch (pickMode()) {
    case PickYValue:
        pickYValue(currentPlot, pos, isInterpolation());
        break;
    case PickNearestPoint:
        pickNearestPoint(currentPlot, pos, nearestSearchWindowSize());
        break;
    default:
        break;
    }
}

QRect QwtPlotSeriesDataPicker::trackerRect(const QFont& f) const
{
    // Nothing to show: the base class decides about the visibility of the tracker, so only
    // the cases it would reject with an empty rectangle are filtered here
    if (!isEnabled()) {
        return QRect();
    }
    if (trackerMode() == AlwaysOff || (trackerMode() == ActiveOnly && !isActive())) {
        return QRect();
    }
    if (trackerPosition().x() < 0 || trackerPosition().y() < 0) {
        return QRect();
    }

    // The multi column layout measures the rows itself, the plain layout stays with the base
    // class, which also paints the text of trackerText()
    const TrackerTextLayout layout = layoutTrackerText(f);
    QRect r;
    if (layout.multiColumn) {
        const QSizeF boxSize = layout.boxSize();
        r                    = QRect(0, 0, qwtCeil(boxSize.width()), qwtCeil(boxSize.height()));
        const QPoint pos     = trackerPosition();
        r.moveTopLeft(QPoint(pos.x() + TRACKER_TEXT_MARGIN, pos.y() - r.height() - TRACKER_TEXT_MARGIN));
    } else {
        r = QwtPicker::trackerRect(f);
    }
    if (r.isEmpty()) {
        return r;
    }

    // Early exit for cases that don't need rect position adjustment
    QwtPlotSeriesDataPicker::TextPlacement ta = textArea();
    if (QwtPlotSeriesDataPicker::TextPlaceAuto == ta && pickMode() == PickNearestPoint) {
        return layout.multiColumn ? ensureRectInBounds(r, pickArea().boundingRect().toRect()) : r;
    }
    QWT_DC(d);
    const QRect plotRect = pickArea().boundingRect().toRect();
    // Adjust rect position based on textArea and pickMode
    if (QwtPlotSeriesDataPicker::TextPlaceAuto == ta) {
        // For TextPlaceAuto, only PickYValue mode needs special handling
        if (pickMode() == PickYValue) {
            // Predict offset position
            QPoint offset    = textTrackerOffset();
            QRect offsetRect = r.translated(offset);
            return ensureRectInBounds(offsetRect, plotRect);
        }
        // Other pickModes keep rect unchanged
        return r;
    }
    // Adjust based on specified textArea position
    switch (ta) {
    case TextFollowOnTop:
        r.moveTop(plotRect.top());
        break;
    case TextFollowOnBottom:
        r.moveBottom(plotRect.bottom());
        break;
    case TextOnCanvasTopRight:
        r.moveTopRight(plotRect.topRight());
        break;
    case TextOnCanvasTopLeft:
        r.moveTopLeft(plotRect.topLeft());
        break;
    case TextOnCanvasBottomRight:
        r.moveBottomRight(plotRect.bottomRight());
        break;
    case TextOnCanvasBottomLeft:
        r.moveBottomLeft(plotRect.bottomLeft());
        break;
    case TextOnCanvasTopAuto:
        // For auto mode, determine based on current mouse position
        if (d->mousePos.x() >= plotRect.width() - r.width()) {
            r.moveTopLeft(plotRect.topLeft());
        } else {
            r.moveTopRight(plotRect.topRight());
        }
        break;
    case TextOnCanvasBottomAuto:
        // For auto mode, determine based on current mouse position
        if (d->mousePos.x() >= plotRect.width() - r.width()) {
            r.moveBottomLeft(plotRect.bottomLeft());
        } else {
            r.moveBottomRight(plotRect.bottomRight());
        }
        break;
    default:
        // For unspecified textArea, keep rect unchanged
        break;
    }

    if (layout.multiColumn) {
        // The box was measured for the pick area, keep it inside of it
        return ensureRectInBounds(r, plotRect);
    }
    return r;
}

/*!
   @brief Draw the tracker text
   @details Paints the text of trackerText() as long as the rows fit into a single column,
            otherwise the rows are painted column by column, eliding rows that are wider
            than their column and reporting the ones that do not fit at all.
   @param painter Painter
   @sa trackerRect(), trackerText(), setTextColumnLayoutEnabled()
 */
void QwtPlotSeriesDataPicker::drawTracker(QPainter* painter) const
{
    if (!painter) {
        return;
    }
    const TrackerTextLayout layout = layoutTrackerText(painter->font());
    if (!layout.multiColumn) {
        QwtPicker::drawTracker(painter);
        return;
    }
    const QRect rect = trackerRect(painter->font());
    if (rect.isEmpty()) {
        return;
    }
    drawTrackerText(painter, rect, layout);
}

QRect QwtPlotSeriesDataPicker::ensureRectInBounds(const QRect& rect, const QRect& bounds) const
{
    QRect constrainedRect = rect;

    // Horizontal constraint
    if (constrainedRect.width() > bounds.width()) {
        // If the rectangle is wider than the plot area, align left
        constrainedRect.moveLeft(bounds.left());
    } else {
        if (constrainedRect.left() < bounds.left()) {
            constrainedRect.moveLeft(bounds.left());
        }
        if (constrainedRect.right() > bounds.right()) {
            constrainedRect.moveRight(bounds.right());
        }
    }

    // Vertical constraint
    if (constrainedRect.height() > bounds.height()) {
        // If the rectangle is taller than the plot area, align top
        constrainedRect.moveTop(bounds.top());
    } else {
        if (constrainedRect.top() < bounds.top()) {
            constrainedRect.moveTop(bounds.top());
        }
        if (constrainedRect.bottom() > bounds.bottom()) {
            constrainedRect.moveBottom(bounds.bottom());
        }
    }

    return constrainedRect;
}

void QwtPlotSeriesDataPicker::drawRubberBand(QPainter* painter) const
{
    // Mainly for PickNearestPoint
    if (!isActive()) {
        return;
    }
    if (!painter || !painter->isActive()) {
        return;
    }

    QPen rbPen              = rubberBandPen();
    const QPoint mousePoint = trackerPosition();
    if (mousePoint.isNull() || mousePoint.x() < 0 || mousePoint.y() < 0) {
        return;
    }
    switch (pickMode()) {
    case PickYValue: {
        painter->save();
        painter->setPen(rbPen);
        const QRect pRect = pickArea().boundingRect().toRect();
        QwtPainter::drawLine(painter, mousePoint.x(), pRect.top(), mousePoint.x(), pRect.bottom());
        painter->restore();
    } break;
    case PickNearestPoint: {
        if (m_data->featurePoints.isEmpty()) {
            return;
        }
        const QwtPlotSeriesDataPicker::FeaturePoint& fp = m_data->featurePoints.first();
        QwtPlot* itemPlot                               = fp.item->plot();
        if (!itemPlot) {
            return;
        }
        const QwtScaleMap xMap = itemPlot->canvasMap(fp.item->xAxis());
        const QwtScaleMap yMap = itemPlot->canvasMap(fp.item->yAxis());
        // Transform point to screen coordinates
        QPointF screenPos = QwtScaleMap::transform(xMap, yMap, fp.feature);
        QColor itemColor  = QwtPlotStyling::color(fp.item, Qt::black);
        rbPen.setColor(itemColor);
        painter->save();
        painter->setPen(rbPen);
        QwtPainter::drawLine(painter, mousePoint, screenPos);
        painter->restore();
    } break;
    default:
        break;
    }

    if (isEnableDrawFeaturePoint()) {
        drawAllFeaturePoints(painter);
    }
}

void QwtPlotSeriesDataPicker::setTrackerPosition(const QPoint& pos)
{
    updateFeaturePoint(pos);
    QwtPicker::setTrackerPosition(pos);
}

/**
 * @brief Get all pickable Y values at a specified screen position
 *
 * This method scans all pickable curves at a given screen coordinate position
 * and collects their corresponding data points. It supports both host and
 * parasitic plots, traversing through all related plot items regardless of
 * their hosting relationship.
 *
 * The function returns the total count of feature points successfully picked.
 * For each picked point, the internal data structures are updated with the
 * curve information and calculated Y values.
 *
 * @param plot The plot widget (can be either host or parasitic plot)
 * @param pos Screen position in widget coordinates
 * @param interpolate Whether to perform interpolation between data points.
 *                   When true, linear interpolation is applied if the position
 *                   falls between two data points; otherwise, the nearest
 *                   data point is selected.
 * @return The number of feature points successfully picked and stored.
 *         Returns 0 if no pickable items are found at the position.
 *
 * @note This function considers both host and parasitic plots. When called
 *       with a host plot, it includes all its parasitic plots; when called
 *       with a parasitic plot, it includes its host and all siblings.
 * @see featurePointList()
 * @see drawFeaturePoints()
 * @see clearFeaturePoints()
 */
int QwtPlotSeriesDataPicker::pickYValue(const QwtPlot* p, const QPoint& pos, bool interpolate)
{
    if (!p) {
        return 0;
    }
    QWT_D(d);
    QList< QwtPlotSeriesDataPicker::FeaturePoint >& featurePoints = d->featurePoints;
    featurePoints.clear();
#if QwtPlotSeriesDataPicker_XGroup
    d->xGroups.clear();
#endif
    const QList< QwtPlot* > plotList = p->plotList();

    // Collect all curves
    QList< QwtPlotCurve* > allCurves;
    for (QwtPlot* oneplot : plotList) {
        const QwtPlotItemList& items = oneplot->itemList();
        for (QwtPlotItem* item : items) {
            if (item->rtti() == QwtPlotItem::Rtti_PlotCurve) {
                QwtPlotCurve* curve = static_cast< QwtPlotCurve* >(item);
                if (curve->isVisible() && curve->dataSize() > 0) {
                    allCurves.append(curve);
                }
            }
        }
    }
#if QwtPlotSeriesDataPicker_XGroup
    if (pickMode() == PickYValue && isEnableShowXValue()) {
        // Group by X axis (curves in the same plot with the same X axis form a group)
        QHash< PrivateData::GroupKey, QList< QwtPlotCurve* > > curvesByAxis;

        for (QwtPlotCurve* curve : allCurves) {
            QwtPlot* p = curve->plot();
            PrivateData::GroupKey key { p, curve->xAxis() };
            curvesByAxis[ key ].append(curve);
        }

        // Process each X axis group
        for (auto it = curvesByAxis.begin(); it != curvesByAxis.end(); ++it) {
            const PrivateData::GroupKey& key     = it.key();
            const QList< QwtPlotCurve* >& curves = it.value();

            if (curves.isEmpty()) {
                continue;
            }

            // Create group
            PrivateData::XGroup group;
            group.key = key;

            // Get the plot for this X axis
            QwtPlot* plotForAxis = key.plot;
            if (!plotForAxis) {
                continue;
            }

            // Get the X axis map
            const QwtScaleMap xMap = plotForAxis->canvasMap(key.axis);

            // Compute the X value corresponding to the mouse position (shared X for all curves in this group)
            double mouseXValue = xMap.invTransform(pos.x());

            // Format X value as common X for this group
            group.xValue = formatAxisValue(mouseXValue, key.axis, plotForAxis);

            // Process all curves in this group
            for (QwtPlotCurve* curve : curves) {
                const size_t curveSize = curve->dataSize();
                if (curveSize == 0) {
                    continue;
                }

                // Get the curve bounding rectangle
                const QRectF br = curve->boundingRect();
                // Bounds check: is mouse X value within curve X range
                if (mouseXValue < br.left() || mouseXValue > br.right()) {
                    continue;
                }

                // Find the corresponding point in curve data
                size_t index = qwtUpperSampleIndex< QPointF >(
                    *curve->data(), mouseXValue, [](const double x, const QPointF& pos) -> bool { return (x < pos.x()); });

                if (index == curveSize) {
                    continue;
                }

                // Create feature point
                FeaturePoint fp;
                fp.item  = curve;
                fp.index = index;

                if (interpolate && curveSize > 2 && index > 0) {
                    // Interpolation computation
                    const QPointF& p2 = curve->sample(index);
                    const QPointF& p1 = curve->sample(index - 1);
                    if (qFuzzyCompare(p1.x(), p2.x())) {
                        fp.feature = p2;
                    } else {
                        double t = (mouseXValue - p1.x()) / (p2.x() - p1.x());
                        QPointF interPoint;
                        interPoint.setX(mouseXValue);  // Use unified X value
                        interPoint.setY(p1.y() + t * (p2.y() - p1.y()));
                        fp.feature = interPoint;
                    }
                } else {
                    QPointF point = curve->sample(index);
                    // Use unified X value instead of the actual X from curve
                    fp.feature = QPointF(mouseXValue, point.y());
                }

                featurePoints.append(fp);
                group.fps.append(featurePoints.size() - 1);
            }

            // If the group has feature points, add to group list
            if (!group.fps.isEmpty()) {
                d->xGroups.append(group);
            }
        }
    } else {
        // Not grouping X values, or not in PickYValue mode
        for (QwtPlotCurve* curve : allCurves) {
            const size_t curveSize = curve->dataSize();
            if (curveSize == 0)
                continue;

            QwtPlot* oneplot = curve->plot();

            // Get curve axis maps
            const QwtScaleMap xMap = oneplot->canvasMap(curve->xAxis());

            // Convert screen coordinates to curve coordinate space
            double x = xMap.invTransform(pos.x());

            // Pre-compute and cache bounding rectangle
            const QRectF br = curve->boundingRect();

            // Fast bounds check
            if (x < br.left() || x > br.right()) {
                continue;
            }

            size_t index = qwtUpperSampleIndex< QPointF >(
                *curve->data(), x, [](const double x, const QPointF& pos) -> bool { return (x < pos.x()); });

            if (index == curveSize) {
                continue;
            }

            FeaturePoint fp;
            fp.item  = curve;
            fp.index = index;

            if (interpolate && curveSize > 2 && index > 0) {
                // Interpolation computation
                const QPointF& p2 = curve->sample(index);
                const QPointF& p1 = curve->sample(index - 1);
                if (qFuzzyCompare(p1.x(), p2.x())) {
                    fp.feature = p2;
                } else {
                    double t = (x - p1.x()) / (p2.x() - p1.x());
                    QPointF interPoint;
                    interPoint.setX(x);
                    interPoint.setY(p1.y() + t * (p2.y() - p1.y()));
                    fp.feature = interPoint;
                }
            } else {
                fp.feature = curve->sample(index);
            }

            featurePoints.append(fp);
        }
    }
#else
    // Iterate over all supported series item types (not just QwtPlotCurve)
    for (QwtPlot* oneplot : plotList) {
        const QwtPlotItemList& items = oneplot->itemList();
        for (QwtPlotItem* item : items) {
            if (!isSupportedSeriesItem(item)) {
                continue;
            }
            const size_t dataSize = seriesItemDataSize(item);

            // Get axis maps
            const QwtScaleMap xMap = oneplot->canvasMap(item->xAxis());

            // Convert screen coordinates to data coordinate space
            double x = xMap.invTransform(pos.x());

            // Bounds check via boundingRect
            const QRectF br = item->boundingRect();
            if (x < br.left() || x > br.right()) {
                continue;
            }

            size_t index = findUpperIndex(item, x);
            if (index == dataSize) {
                continue;
            }

            FeaturePoint fp;
            fp.item  = item;
            fp.index = index;

            // Interpolation only for QPointF-based types (Curve, BarChart)
            const bool canInterpolate =
                interpolate && dataSize > 2 && index > 0
                && (item->rtti() == QwtPlotItem::Rtti_PlotCurve || item->rtti() == QwtPlotItem::Rtti_PlotBarChart);

            if (canInterpolate) {
                const double x2 = extractXValue(item, index);
                const double x1 = extractXValue(item, index - 1);
                SampleInfo s2   = extractSampleInfo(item, index);
                SampleInfo s1   = extractSampleInfo(item, index - 1);
                if (qFuzzyCompare(x1, x2)) {
                    fp.feature = s2.position;
                } else {
                    double t   = (x - x1) / (x2 - x1);
                    fp.feature = QPointF(x, s1.position.y() + t * (s2.position.y() - s1.position.y()));
                }
            } else {
                SampleInfo info = extractSampleInfo(item, index);
                fp.feature      = info.position;
                fp.sampleData   = info.sampleData;
            }

            featurePoints.append(fp);
        }
    }
#endif
    return featurePoints.size();
}

/**
 * @brief Get the nearest pickable point at the specified screen position
 * @param plot Plot widget
 * @param pos Screen position
 * @param windowSize Window size
 *        - 0: No window, search entire curve
 *        - Positive: Fixed window size (number of data points)
 *        - Negative: Adaptive window, uses percentage of total curve points (absolute value, e.g. -5 means 5%, -10 means 10%)
 * @return Pair containing the nearest plot item and corresponding data point
 *
 * @note This function accounts for parasitic plots; whether passing a host or parasitic plot,
 *       it retrieves data from all related plots.
 */
int QwtPlotSeriesDataPicker::pickNearestPoint(const QwtPlot* plot, const QPoint& pos, int windowSize)
{
    if (!plot) {
        return 0;
    }
    QWT_D(d);
    QList< QwtPlotSeriesDataPicker::FeaturePoint >& featurePoints = d->featurePoints;
    featurePoints.clear();
#if QwtPlotSeriesDataPicker_XGroup
    d->xGroups.clear();
#endif
    QwtPlotSeriesDataPicker::FeaturePoint fp;

    double minScreenDistance         = std::numeric_limits< double >::max();
    const QList< QwtPlot* > plotList = plot->plotList();
    for (QwtPlot* oneplot : plotList) {
        const QwtPlotItemList& items = oneplot->itemList();
        for (QwtPlotItem* item : items) {
            if (!isSupportedSeriesItem(item)) {
                continue;
            }
            const size_t dataSize = seriesItemDataSize(item);

            const QwtScaleMap xMap = oneplot->canvasMap(item->xAxis());
            const QwtScaleMap yMap = oneplot->canvasMap(item->yAxis());

            // Convert mouse position to data space
            double targetX = xMap.invTransform(pos.x());

            // Compute search window via binary search
            size_t centerIndex = findUpperIndex(item, targetX);

            // Calculate actual window size
            size_t realWindowSize;
            if (dataSize < 1000 || windowSize == 0) {
                realWindowSize = dataSize;
            } else if (windowSize < 0) {
                double pct     = std::abs(windowSize) / 100.0;
                realWindowSize = static_cast< size_t >(dataSize * pct);
                realWindowSize = std::max< size_t >(realWindowSize, 50);
                realWindowSize = std::min< size_t >(realWindowSize, 1000);
            } else {
                realWindowSize = static_cast< size_t >(windowSize);
            }
            realWindowSize = std::min< size_t >(realWindowSize, dataSize);

            size_t halfWindow = realWindowSize / 2;
            size_t startIndex = (centerIndex > halfWindow) ? centerIndex - halfWindow : 0;
            size_t endIndex   = std::min(centerIndex + halfWindow, dataSize - 1);

            // Pre-compute scale factors to avoid per-point QwtScaleMap::transform calls
            // QwtScaleMap::transform(v) = p1 + (v - s1) * (p2 - p1) / (s2 - s1)
            const double xScale = (xMap.s2() != xMap.s1()) ? (xMap.p2() - xMap.p1()) / (xMap.s2() - xMap.s1()) : 1.0;
            const double xOff   = xMap.p1() - xMap.s1() * xScale;
            const double yScale = (yMap.s2() != yMap.s1()) ? (yMap.p2() - yMap.p1()) / (yMap.s2() - yMap.s1()) : 1.0;
            const double yOff   = yMap.p1() - yMap.s1() * yScale;

            // Search for the nearest point within the window
            double minDistance    = std::numeric_limits< double >::max();
            size_t candidateIndex = startIndex;
            QPointF candidatePosition;
            QVariant candidateSampleData;

            for (size_t i = startIndex; i <= endIndex; ++i) {
                SampleInfo info = extractSampleInfo(item, i);
                // Inline screen transform using pre-computed scale factors
                double screenX        = info.position.x() * xScale + xOff;
                double screenY        = info.position.y() * yScale + yOff;
                double dx             = screenX - pos.x();
                double dy             = screenY - pos.y();
                double screenDistance = dx * dx + dy * dy;

                if (screenDistance < minDistance) {
                    minDistance         = screenDistance;
                    candidateIndex      = i;
                    candidatePosition   = info.position;
                    candidateSampleData = info.sampleData;
                }
            }

            if (minDistance < minScreenDistance) {
                minScreenDistance = minDistance;
                fp.item           = item;
                fp.feature        = candidatePosition;
                fp.index          = candidateIndex;
                fp.sampleData     = candidateSampleData;
            }
        }
    }
    if (minScreenDistance < std::numeric_limits< double >::max()) {
        featurePoints.append(fp);
        return 1;
    }
    return featurePoints.size();
}

void QwtPlotSeriesDataPicker::onPlotItemDetached(QwtPlotItem* item, bool on)
{
    // Traverse to check if this item is present
    QWT_D(d);
    if (!on) {
        QList< QwtPlotSeriesDataPicker::FeaturePoint >& pickedFeatureDatas = d->featurePoints;
        for (int i = pickedFeatureDatas.size() - 1; i >= 0; --i) {
            const QwtPlotSeriesDataPicker::FeaturePoint& fp = pickedFeatureDatas[ i ];
            if (fp.item == item) {
#if QwtPlotSeriesDataPicker_XGroup
                // Synchronize removal from xGroups
                for (int j = d->xGroups.size() - 1; j >= 0; --j) {
                    PrivateData::XGroup& g = d->xGroups[ j ];
                    for (int k = g.fps.size() - 1; k >= 0; --k) {
                        if (g.fps[ k ] == i) {
                            g.fps.removeAt(k);
                        }
                    }
                    // Adjust remaining indices after removal
                    for (int k = 0; k < g.fps.size(); ++k) {
                        if (g.fps[ k ] > i) {
                            g.fps[ k ]--;
                        }
                    }
                }
#endif
                pickedFeatureDatas.removeAt(i);  // Reverse removal to avoid index confusion
            }
        }
    }
}

void QwtPlotSeriesDataPicker::onParasitePlotAttached(QwtPlot* parasiteplot, bool on)
{
    QWT_D(d);
    if (on) {
        // New parasite axis added, need to bind parasite axis onPlotItemDetached
        connect(parasiteplot, &QwtPlot::itemAttached, this, &QwtPlotSeriesDataPicker::onPlotItemDetached);
    } else {
        disconnect(parasiteplot, nullptr, this, nullptr);
        // clear featurePoints make it invalid
        d->featurePoints.clear();
#if QwtPlotSeriesDataPicker_XGroup
        // Synchronously remove existing info
        for (int i = d->xGroups.size() - 1; i >= 0; --i) {
            PrivateData::XGroup& g = d->xGroups[ i ];
            if (g.key.plot == parasiteplot) {
                d->xGroups.removeAt(i);
            }
        }
#endif
    }
}
