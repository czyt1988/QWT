#ifndef QWTPLOT2D_AMALGAM_H
#define QWTPLOT2D_AMALGAM_H


/*** Start of inlined file: QWTAmalgamCoreRemap.h ***/
/*** End of inlined file: QWTAmalgamCoreRemap.h ***/

#include "QwtCore.h"


/*** Start of inlined file: QWTAmalgamPlot2DHeaders.h ***/

/*** Start of inlined file: qwt_axis.h ***/
#ifndef QWT_AXIS_H
#define QWT_AXIS_H


/**
 * @brief Enums and methods for axes
 *
 */
namespace QwtAxis
{
/**
 * @brief Axis position
 *
 */
enum Position
{
	//! Y axis left of the canvas
	YLeft = 0,

	//! Y axis right of the canvas
	YRight = 1,

	//! X axis below the canvas
	XBottom = 2,

	//! X axis above the canvas
	XTop = 3
};

/**
 * @brief Number of axis positions
 *
 */
enum
{
	AxisPositions = XTop + 1
};

Q_DECL_CONSTEXPR bool isValid(int axisPos) noexcept;
Q_DECL_CONSTEXPR bool isYAxis(int axisPos) noexcept;
Q_DECL_CONSTEXPR bool isXAxis(int axisPos) noexcept;
}

// Return true, when axisPos is in the valid range [ YLeft, XTop ]
inline Q_DECL_CONSTEXPR bool QwtAxis::isValid(int axisPos) noexcept
{
	return (axisPos >= 0 && axisPos < AxisPositions);
}

// Return true, when axisPos is XBottom or XTop
inline Q_DECL_CONSTEXPR bool QwtAxis::isXAxis(int axisPos) noexcept
{
	return (axisPos == XBottom) || (axisPos == XTop);
}

// Return true, when axisPos is YLeft or YRight
inline Q_DECL_CONSTEXPR bool QwtAxis::isYAxis(int axisPos) noexcept
{
	return (axisPos == YLeft) || (axisPos == YRight);
}

#endif

/*** End of inlined file: qwt_axis.h ***/


/*** Start of inlined file: qwt_axis_id.h ***/
#ifndef QWT_AXIS_ID_H
#define QWT_AXIS_ID_H


/**
 * @brief Axis identifier
 *
 * An axis id is one of values of QwtAxis::Position.
 *
 * QwtAxisId is a placeholder for future releases ( -> multiaxes branch ),
 * where it is possible to have more than one axis at each side of a plot.
 *
 * @sa QwtAxis
 *
 */
using QwtAxisId = int;

#endif

/*** End of inlined file: qwt_axis_id.h ***/


/*** Start of inlined file: qwt_polar.h ***/
#ifndef QWT_POLAR_H
#define QWT_POLAR_H

namespace QwtPolar
{
//! Unit of an angle
enum AngleUnit
{
	//! 0.0 -> 2_M_PI
	Radians,

	//! 0.0 -> 360.0
	Degrees,

	//! 0.0 - 400.0
	Gradians,

	//! 0.0 - 1.0
	Turns
};

//! An enum, that identifies the type of a coordinate
enum Coordinate
{
	//! Azimuth
	Azimuth,

	//! Radius
	Radius
};

/*!
   Indices used to identify an axis.
   @sa Scale
 */
enum Axis
{
	//! Azimuth axis
	AxisAzimuth,

	//! Left axis
	AxisLeft,

	//! Right axis
	AxisRight,

	//! Top axis
	AxisTop,

	//! Bottom axis
	AxisBottom,

	//! Number of available axis
	AxesCount
};

/*!
   Indices used to identify a scale.
   @sa Axis
 */
enum Scale
{
	//! Azimuth scale
	ScaleAzimuth = Azimuth,

	//! Radial scale
	ScaleRadius = Radius,

	//! Number of scales
	ScaleCount
};
}

#endif

/*** End of inlined file: qwt_polar.h ***/


/*** Start of inlined file: qwt_colormap_compat.h ***/
#ifndef QWT_COLORMAP_COMPAT_H
#define QWT_COLORMAP_COMPAT_H


/**
 * @brief QwtInterval-based convenience wrappers for QwtColorMap.
 * @details These inline functions provide backward-compatible QwtInterval overloads
 *          for the color map methods. The core QwtColorMap uses (vMin, vMax, value)
 *          signatures to avoid depending on QwtInterval.
 */
namespace QwtColorMapCompat
{

/// Map a value of a given interval into a RGB value.
inline QRgb rgb(const QwtColorMap& map, const QwtInterval& interval, double value)
{
	return map.rgb(interval.minValue(), interval.maxValue(), value);
}

/// Map a value of a given interval into a color index.
inline uint colorIndex(const QwtColorMap& map, int numColors, const QwtInterval& interval, double value)
{
	return map.colorIndex(numColors, interval.minValue(), interval.maxValue(), value);
}

/// Map a value of a given interval into a QColor.
inline QColor color(const QwtColorMap& map, const QwtInterval& interval, double value)
{
	return map.color(interval.minValue(), interval.maxValue(), value);
}

}  // namespace QwtColorMapCompat

#endif

/*** End of inlined file: qwt_colormap_compat.h ***/


/*** Start of inlined file: qwt_pixel_matrix.h ***/
#ifndef QWT_PIXEL_MATRIX_H
#define QWT_PIXEL_MATRIX_H


#include <qbitarray.h>
#include <qrect.h>

/**
 * @brief A bit field corresponding to the pixels of a rectangle
 *
 * QwtPixelMatrix is intended to filter out duplicates in an
 * unsorted array of points.
 */
class QWT_EXPORT QwtPixelMatrix : public QBitArray
{
public:
	// Constructor with bounding rectangle
	explicit QwtPixelMatrix(const QRect& rect);
	// Destructor
	~QwtPixelMatrix();

	// Set the bounding rectangle of the matrix
	void setRect(const QRect& rect);
	// Get the bounding rectangle
	QRect rect() const;

	// Test if a pixel has been set
	bool testPixel(int x, int y) const;
	// Set a pixel and test if it was set before
	bool testAndSetPixel(int x, int y, bool on);

	// Calculate the index in the bit field for a position
	int index(int x, int y) const;

private:
	QRect m_rect;
};

/**
 * @brief Test if a pixel has been set
 * @param[in] x X-coordinate
 * @param[in] y Y-coordinate
 * @return true when position is outside of rect(), or when the pixel has already been set
 */
inline bool QwtPixelMatrix::testPixel(int x, int y) const
{
	const int idx = index(x, y);
	return (idx >= 0) ? testBit(idx) : true;
}

/**
 * @brief Set a pixel and test if a pixel has been set before
 * @param[in] x X-coordinate
 * @param[in] y Y-coordinate
 * @param[in] on Set/Clear the pixel
 * @return true when position is outside of rect(), or when the pixel was set before
 */
inline bool QwtPixelMatrix::testAndSetPixel(int x, int y, bool on)
{
	const int idx = index(x, y);
	if (idx < 0)
		return true;

	const bool onBefore = testBit(idx);
	setBit(idx, on);

	return onBefore;
}

/**
 * @brief Calculate the index in the bit field corresponding to a position
 * @param[in] x X-coordinate
 * @param[in] y Y-coordinate
 * @return Index when rect() contains position, otherwise -1
 */
inline int QwtPixelMatrix::index(int x, int y) const
{
	const int dx = x - m_rect.x();
	if (dx < 0 || dx >= m_rect.width())
		return -1;

	const int dy = y - m_rect.y();
	if (dy < 0 || dy >= m_rect.height())
		return -1;

	return dy * m_rect.width() + dx;
}

#endif

/*** End of inlined file: qwt_pixel_matrix.h ***/


/*** Start of inlined file: qwt_utils.h ***/
/**
 * @file qwt_utils.h
 * @brief Qwt plot utility classes collection and compatibility functions
 *
 * This file provides two main features:
 *
 * 1. **Forward includes for plot utility classes**: Including this file gives
 *    access to all Qwt plot utility classes at once. These utility classes
 *    replace the deprecated Qwt::plotItemColor() function with more powerful
 *    and type-safe functionality.
 *
 * 2. **Qt version compatibility function**: qwtExpandedToGlobalStrut() handles
 *    the globalStrut API difference between Qt 5 and Qt 6, primarily used
 *    internally by Qwt widget classes.
 *
 * @section New Plot Utility Classes
 *
 * Since Qwt 7.x, the following 5 dedicated utility classes are recommended
 * for working with plot items:
 *
 * - **QwtPlotFactory**: Factory methods for creating plot items (curves, bars, markers, etc.)
 * - **QwtPlotItemInfo**: Type queries for determining item types and basic information
 * - **QwtPlotDataAccess**: Data access for reading and writing plot item data
 * - **QwtPlotTransform**: Coordinate transformations between pixel and data coordinates
 * - **QwtPlotStyling**: Style operations for getting/setting colors, pens, brushes, etc.
 *
 * All classes are in the Qwt namespace and provide type-safe, rtti-dispatched APIs
 * that are safer and more efficient than the old dynamic_cast approach.
 *
 * @section Usage Example
 *
 * @code
 * #include <qwt_utils.h>
 *
 * // Create a plot
 * QwtPlot* plot = new QwtPlot();
 *
 * // Create a curve using factory method
 * QVector<QPointF> points = {{0,0}, {1,1}, {2,4}};
 * QwtPlotCurve* curve = QwtPlotFactory::createCurve(plot, "Temperature", points);
 *
 * // Query type
 * if (QwtPlotItemInfo::isSeriesItem(item)) {
 *     // Handle series item
 * }
 *
 * // Read data
 * QVector<QPointF> data = QwtPlotDataAccess::xySamples(curve);
 *
 * // Set style
 * QwtPlotStyling::setColor(curve, Qt::blue);
 * QwtPlotStyling::setPenWidth(curve, 2.0);
 *
 * // Coordinate transformation
 * QPointF plotPos = QwtPlotTransform::toPlotCoordinates(plot, screenPos);
 * @endcode
 *
 * @section Migration Guide
 *
 * If you were using Qwt::plotItemColor(), you should now use QwtPlotStyling::color():
 *
 * @code
 * // Old way (deprecated)
 * QColor color = Qwt::plotItemColor(item);
 *
 * // New way (recommended)
 * QColor color = QwtPlotStyling::color(item);
 * @endcode
 *
 * The new approach supports more plot item types and uses rtti dispatch instead of
 * dynamic_cast for better performance.
 *
 * @note The qwtExpandedToGlobalStrut() function is retained for internal Qwt use only.
 *       Application code should not call this function directly.
 */

#ifndef QWT_UTILS_H
#define QWT_UTILS_H


#include <qsize.h>

/**
 * @name Plot Utility Class Forward Includes
 *
 * Including the following headers provides access to all Qwt plot utility classes:
 *
 * - qwt_plot_factory.h: Factory methods
 * - qwt_plot_item_info.h: Type queries
 * - qwt_plot_data_access.h: Data access
 * - qwt_plot_transform.h: Coordinate transformations
 * - qwt_plot_styling.h: Style operations
 *
 * @note If only specific utility classes are needed, include the corresponding
 *       header individually to reduce compilation dependencies.
 */
//!@{

/*** Start of inlined file: qwt_plot_factory.h ***/
#ifndef QWT_PLOT_FACTORY_H
#define QWT_PLOT_FACTORY_H


#include <qbrush.h>
#include <qpen.h>
#include <qvector.h>

class QString;
class QPointF;
class QRectF;
class QwtPlot;
class QwtPlotCurve;
class QwtPlotBarChart;
class QwtPlotMultiBarChart;
class QwtPlotHistogram;
class QwtPlotIntervalCurve;
class QwtPlotTradingCurve;
class QwtPlotSpectroCurve;
class QwtPlotVectorField;
class QwtPlotBoxChart;
class QwtPlotGrid;
class QwtPlotMarker;
class QwtPlotZoneItem;
class QwtPlotArrowMarker;
class QwtPlotGraphicItem;
class QwtPlotTextLabel;
class QwtPlotLegendItem;
class QwtPlotScaleItem;
class QwtGraphic;
class QwtInterval;
class QwtIntervalSample;
class QwtPoint3D;
class QwtOHLCSample;
class QwtSetSample;
class QwtVectorFieldSample;
class QwtBoxSample;

/**
 * @brief Factory class for creating and attaching QwtPlotItem instances to a QwtPlot
 * @details QwtPlotFactory provides static methods to create various plot items with
 *          common default settings, set their data, and attach them to a plot in
 *          a single call. This simplifies the common pattern of:
 *          create item -> configure -> set data -> attach.
 *
 *          All factory methods return the newly created item, which is already
 *          attached to the plot. The caller owns the item and may further
 *          customize it.
 *
 * @code
 * QwtPlot* plot = new QwtPlot();
 *
 * // Create a curve with data in one line
 * QVector<QPointF> data = {{0, 1}, {1, 3}, {2, 2}, {3, 5}};
 * QwtPlotCurve* curve = Qwt::QwtPlotFactory::createCurve(plot, "My Curve", data);
 *
 * // Add a grid
 * Qwt::QwtPlotFactory::createGrid(plot);
 *
 * // Add a horizontal marker line
 * Qwt::QwtPlotFactory::createHLine(plot, 2.5);
 * @endcode
 *
 * @sa QwtPlotDataAccess, QwtPlotStyling
 */
class QWT_EXPORT QwtPlotFactory
{
public:
	// ---- Curve ----

	// Create a curve from QPointF data
	static QwtPlotCurve* createCurve(QwtPlot* plot,
									 const QString& title,
									 const QVector< QPointF >& data,
									 QwtAxisId xAxis = QwtAxis::XBottom,
									 QwtAxisId yAxis = QwtAxis::YLeft);

	// Create a curve from separate x and y vectors
	static QwtPlotCurve* createCurve(QwtPlot* plot,
									 const QString& title,
									 const QVector< double >& x,
									 const QVector< double >& y,
									 QwtAxisId xAxis = QwtAxis::XBottom,
									 QwtAxisId yAxis = QwtAxis::YLeft);

	// Create a curve from y-only data (x = index)
	static QwtPlotCurve* createCurve(QwtPlot* plot,
									 const QString& title,
									 const QVector< double >& y,
									 QwtAxisId xAxis = QwtAxis::XBottom,
									 QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Bar chart ----

	// Create a bar chart from y-only values
	static QwtPlotBarChart* createBarChart(QwtPlot* plot,
										   const QString& title,
										   const QVector< double >& values,
										   QwtAxisId xAxis = QwtAxis::XBottom,
										   QwtAxisId yAxis = QwtAxis::YLeft);

	// Create a bar chart from QPointF data
	static QwtPlotBarChart* createBarChart(QwtPlot* plot,
										   const QString& title,
										   const QVector< QPointF >& data,
										   QwtAxisId xAxis = QwtAxis::XBottom,
										   QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Multi bar chart ----

	// Create a multi bar chart from QwtSetSample data
	static QwtPlotMultiBarChart* createMultiBarChart(QwtPlot* plot,
													 const QString& title,
													 const QVector< QwtSetSample >& data,
													 QwtAxisId xAxis = QwtAxis::XBottom,
													 QwtAxisId yAxis = QwtAxis::YLeft);

	// Create a multi bar chart from nested vectors
	static QwtPlotMultiBarChart* createMultiBarChart(QwtPlot* plot,
													 const QString& title,
													 const QVector< QVector< double > >& data,
													 QwtAxisId xAxis = QwtAxis::XBottom,
													 QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Histogram ----

	// Create a histogram from interval samples
	static QwtPlotHistogram* createHistogram(QwtPlot* plot,
											 const QString& title,
											 const QVector< QwtIntervalSample >& data,
											 QwtAxisId xAxis = QwtAxis::XBottom,
											 QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Interval curve ----

	// Create an interval curve
	static QwtPlotIntervalCurve* createIntervalCurve(QwtPlot* plot,
													 const QString& title,
													 const QVector< QwtIntervalSample >& data,
													 QwtAxisId xAxis = QwtAxis::XBottom,
													 QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Trading curve (K-line / OHLC) ----

	// Create a trading curve from OHLC samples
	static QwtPlotTradingCurve* createTradingCurve(QwtPlot* plot,
												   const QString& title,
												   const QVector< QwtOHLCSample >& data,
												   QwtAxisId xAxis = QwtAxis::XBottom,
												   QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Spectro curve (3D) ----

	// Create a spectro curve from 3D point data
	static QwtPlotSpectroCurve* createSpectroCurve(QwtPlot* plot,
												   const QString& title,
												   const QVector< QwtPoint3D >& data,
												   QwtAxisId xAxis = QwtAxis::XBottom,
												   QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Vector field ----

	// Create a vector field from samples
	static QwtPlotVectorField* createVectorField(QwtPlot* plot,
												 const QString& title,
												 const QVector< QwtVectorFieldSample >& data,
												 QwtAxisId xAxis = QwtAxis::XBottom,
												 QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Box chart ----

	// Create a box chart from box samples
	static QwtPlotBoxChart* createBoxChart(QwtPlot* plot,
										   const QString& title,
										   const QVector< QwtBoxSample >& data,
										   QwtAxisId xAxis = QwtAxis::XBottom,
										   QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Grid ----

	// Create and attach a grid
	static QwtPlotGrid* createGrid(QwtPlot* plot,
								   bool enableMinor     = false,
								   const QPen& majorPen = QPen(Qt::gray, 0, Qt::DotLine),
								   const QPen& minorPen = QPen(Qt::lightGray, 0, Qt::DotLine));

	// ---- Marker ----

	// Create a point marker with optional label
	static QwtPlotMarker* createMarker(QwtPlot* plot,
									   const QPointF& pos,
									   const QString& label = QString(),
									   QwtAxisId xAxis      = QwtAxis::XBottom,
									   QwtAxisId yAxis      = QwtAxis::YLeft);

	// Create a horizontal line marker
	static QwtPlotMarker* createHLine(QwtPlot* plot, double y, const QPen& pen = QPen(Qt::gray, 0, Qt::DashLine));

	// Create a vertical line marker
	static QwtPlotMarker* createVLine(QwtPlot* plot, double x, const QPen& pen = QPen(Qt::gray, 0, Qt::DashLine));

	// ---- Zone ----

	// Create a highlighted zone
	static QwtPlotZoneItem* createZone(QwtPlot* plot,
									   const QwtInterval& interval,
									   Qt::Orientation orientation = Qt::Vertical,
									   const QBrush& brush         = QBrush(QColor(0, 0, 255, 30)));

	// ---- Arrow marker ----

	// Create an arrow marker
	static QwtPlotArrowMarker* createArrowMarker(QwtPlot* plot,
												 const QPointF& start,
												 const QPointF& end,
												 QwtAxisId xAxis = QwtAxis::XBottom,
												 QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Graphic ----

	// Create a graphic item
	static QwtPlotGraphicItem* createGraphic(QwtPlot* plot, const QRectF& rect, const QwtGraphic& graphic);

	// ---- Text label ----

	// Create a text label on the canvas
	static QwtPlotTextLabel*
	createTextLabel(QwtPlot* plot, const QString& text, Qt::Alignment alignment = Qt::AlignTop | Qt::AlignHCenter);

	// ---- Legend ----

	// Create an in-canvas legend item
	static QwtPlotLegendItem* createLegend(QwtPlot* plot);

	// ---- Scale item ----

	// Create a scale item at a specific axis
	static QwtPlotScaleItem* createScaleItem(QwtPlot* plot, QwtAxisId axis);
};

#endif  // QWT_PLOT_FACTORY_H

/*** End of inlined file: qwt_plot_factory.h ***/



/*** Start of inlined file: qwt_plot_item_info.h ***/
#ifndef QWT_PLOT_ITEM_INFO_H
#define QWT_PLOT_ITEM_INFO_H


/*** Start of inlined file: qwt_plot_dict.h ***/
#ifndef QWT_PLOT_DICT
#define QWT_PLOT_DICT


/*** Start of inlined file: qwt_plot_item.h ***/
#ifndef QWT_PLOT_ITEM_H
#define QWT_PLOT_ITEM_H


#include <qmetatype.h>

class QwtScaleMap;
class QwtScaleDiv;
class QwtPlot;
class QwtText;
class QwtGraphic;
class QwtLegendData;
class QRectF;
class QPainter;
class QString;
template< typename T >
class QList;

/**
 * @brief Base class for items on the plot canvas
 *
 * A plot item is "something", that can be painted on the plot canvas,
 * or only affects the scales of the plot widget. They can be categorized as:
 *
 * - Representator
 *  A "Representator" is an item that represents some sort of data
 *  on the plot canvas. The different representator classes are organized
 *  according to the characteristics of the data:
 *  - QwtPlotMarker
 *    Represents a point or a horizontal/vertical coordinate
 *  - QwtPlotCurve
 *    Represents a series of points
 *  - QwtPlotSpectrogram ( QwtPlotRasterItem )
 *    Represents raster data
 *  - ...
 *
 * - Decorators
 *  A "Decorator" is an item, that displays additional information, that
 *  is not related to any data:
 *  - QwtPlotGrid
 *  - QwtPlotScaleItem
 *  - QwtPlotSvgItem
 *  - ...
 *
 * Depending on the QwtPlotItem::ItemAttribute flags, an item is included
 * into autoscaling or has an entry on the legend.
 *
 * Before misusing the existing item classes it might be better to
 * implement a new type of plot item
 * ( don't implement a watermark as spectrogram ).
 * Deriving a new type of QwtPlotItem primarily means to implement
 * the YourPlotItem::draw() method.
 *
 * @sa The cpuplot example shows the implementation of additional plot items.
 */

class QWT_EXPORT QwtPlotItem
{
public:
	/**
	 * @brief Runtime type information
	 *
	 * RttiValues is used to cast plot items, without
	 * having to enable runtime type information of the compiler.
	 */
	enum RttiValues
	{
		//! Unspecific value, that can be used, when it doesn't matter
		Rtti_PlotItem = 0,

		//! For QwtPlotGrid
		Rtti_PlotGrid,

		//! For QwtPlotScaleItem
		Rtti_PlotScale,

		//! For QwtPlotLegendItem
		Rtti_PlotLegend,

		//! For QwtPlotMarker
		Rtti_PlotMarker,

		//! For QwtPlotCurve
		Rtti_PlotCurve,

		//! For QwtPlotSpectroCurve
		Rtti_PlotSpectroCurve,

		//! For QwtPlotIntervalCurve
		Rtti_PlotIntervalCurve,

		//! For QwtPlotHistogram
		Rtti_PlotHistogram,

		//! For QwtPlotSpectrogram
		Rtti_PlotSpectrogram,

		//! For QwtPlotGraphicItem, QwtPlotSvgItem
		Rtti_PlotGraphic,

		//! For QwtPlotTradingCurve
		Rtti_PlotTradingCurve,

		//! For QwtPlotBarChart
		Rtti_PlotBarChart,

		//! For QwtPlotMultiBarChart
		Rtti_PlotMultiBarChart,

		//! For QwtPlotShapeItem
		Rtti_PlotShape,

		//! For QwtPlotTextLabel
		Rtti_PlotTextLabel,

		//! For QwtPlotZoneItem
		Rtti_PlotZone,

		//! For QwtPlotVectorField
		Rtti_PlotVectorField,

		//! For QwtPlotArrowMarker
		Rtti_PlotArrowMarker,

		//! Boxplot chart item
		Rtti_PlotBoxChart,

		/*!
		   Values >= Rtti_PlotUserItem are reserved for plot items
		   not implemented in the Qwt library.
		 */
		Rtti_PlotUserItem = 1000
	};

	/**
	 * @brief Plot Item Attributes
	 *
	 * Various aspects of a plot widget depend on the attributes of
	 * the attached plot items. If and how a single plot item
	 * participates in these updates depends on its attributes.
	 *
	 * @sa setItemAttribute(), testItemAttribute(), ItemInterest
	 */
	enum ItemAttribute
	{
		//! The item is represented on the legend.
		Legend = 0x01,

		/*!
		   The boundingRect() of the item is included in the
		   autoscaling calculation as long as its width or height
		   is >= 0.0.
		 */
		AutoScale = 0x02,

		/*!
		   The item needs extra space to display something outside
		   its bounding rectangle.
		   @sa getCanvasMarginHint()
		 */
		Margins = 0x04
	};

	Q_DECLARE_FLAGS(ItemAttributes, ItemAttribute)

	/**
	 * @brief Plot Item Interests
	 *
	 * Plot items might depend on the situation of the corresponding plot widget. By enabling an interest the plot item
	 * will be notified, when the corresponding attribute of the plot widgets has changed.
	 *
	 * @sa setItemAttribute(), testItemAttribute(), ItemInterest
	 */
	enum ItemInterest
	{
		/**
		 * The item is interested in updates of the scales
		 * @sa updateScaleDiv()
		 */
		ScaleInterest = 0x01,

		/**
		 * The item is interested in updates of the legend ( of other items )
		 * This flag is intended for items, that want to implement a legend for displaying entries of other plot item.
		 *
		 * @note If the plot item wants to be represented on a legend enable QwtPlotItem::Legend instead.
		 * @sa updateLegend()
		 */
		LegendInterest = 0x02
	};

	Q_DECLARE_FLAGS(ItemInterests, ItemInterest)

	/**
	 * @brief Render hints
	 */
	enum RenderHint
	{
		//! Enable antialiasing
		RenderAntialiased = 0x1
	};

	Q_DECLARE_FLAGS(RenderHints, RenderHint)

	/// Default constructor
	explicit QwtPlotItem();
	/// Constructor with title as QString
	explicit QwtPlotItem(const QString& title);
	/// Constructor with title as QwtText
	explicit QwtPlotItem(const QwtText& title);

	/// Destructor
	virtual ~QwtPlotItem();

	/// Attach the item to a plot
	virtual void attach(QwtPlot* plot);
	/// Detach the item from the plot
	void detach();

	/// Get the plot the item is attached to
	QwtPlot* plot() const;

	/// Set the title using a QString
	void setTitle(const QString& title);
	/// Set the title using a QwtText
	void setTitle(const QwtText& title);
	/// Get the title
	const QwtText& title() const;

	/// Runtime type information
	virtual int rtti() const;

	/// Set an item attribute
	void setItemAttribute(ItemAttribute, bool on = true);
	/// Test an item attribute
	bool testItemAttribute(ItemAttribute) const;

	/// Set an item interest
	void setItemInterest(ItemInterest, bool on = true);
	/// Test an item interest
	bool testItemInterest(ItemInterest) const;

	/// Set a render hint
	void setRenderHint(RenderHint, bool on = true);
	/// Test a render hint
	bool testRenderHint(RenderHint) const;

	/// Set the number of render threads
	void setRenderThreadCount(uint numThreads);
	/// Get the number of render threads
	uint renderThreadCount() const;

	/// Set the legend icon size
	void setLegendIconSize(const QSize&);
	/// Get the legend icon size
	QSize legendIconSize() const;

	/// Get the z-value
	double z() const;
	/// Set the z-value
	void setZ(double z);

	/// Show the item
	void show();
	/// Hide the item
	void hide();
	/// Set the visibility
	virtual void setVisible(bool);
	/// Check if the item is visible
	bool isVisible() const;

	/// Set both axes
	void setAxes(QwtAxisId xAxis, QwtAxisId yAxis);

	/// Set the x-axis
	void setXAxis(QwtAxisId);
	/// Get the x-axis
	QwtAxisId xAxis() const;

	/// Set the y-axis
	void setYAxis(QwtAxisId);
	/// Get the y-axis
	QwtAxisId yAxis() const;

	/// Notify the plot that the item has changed
	virtual void itemChanged();
	/// Notify the item that the legend has changed
	virtual void legendChanged();

	/**
	 * @brief Draw the item
	 *
	 * @param painter Painter
	 * @param xMap Maps x-values into pixel coordinates.
	 * @param yMap Maps y-values into pixel coordinates.
	 * @param canvasRect Contents rect of the canvas in painter coordinates
	 */
	virtual void draw(QPainter* painter, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const = 0;

	/// Get the bounding rectangle
	virtual QRectF boundingRect() const;

	/// Get margin hints for the canvas
	virtual void getCanvasMarginHint(const QwtScaleMap& xMap,
									 const QwtScaleMap& yMap,
									 const QRectF& canvasRect,
									 double& left,
									 double& top,
									 double& right,
									 double& bottom) const;

	/// Update the item with new scale divisions
	virtual void updateScaleDiv(const QwtScaleDiv&, const QwtScaleDiv&);

	/// Update the item with changes of the legend
	virtual void updateLegend(const QwtPlotItem*, const QList< QwtLegendData >&);

	/// Calculate the scale rectangle
	QRectF scaleRect(const QwtScaleMap&, const QwtScaleMap&) const;
	/// Calculate the paint rectangle
	QRectF paintRect(const QwtScaleMap&, const QwtScaleMap&) const;

	/// Return legend data
	virtual QList< QwtLegendData > legendData() const;

	/// Return a legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const;

protected:
	/// Create a default icon
	QwtGraphic defaultIcon(const QBrush&, const QSizeF&) const;

private:
	QwtPlotItem(const QwtPlotItem&)            = delete;
	QwtPlotItem& operator=(const QwtPlotItem&) = delete;
	QWT_DECLARE_PRIVATE(QwtPlotItem)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotItem::ItemAttributes)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotItem::ItemInterests)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotItem::RenderHints)

Q_DECLARE_METATYPE(QwtPlotItem*)

#endif

/*** End of inlined file: qwt_plot_item.h ***/


#include <qlist.h>

using QwtPlotItemList     = QList< QwtPlotItem* >;
using QwtPlotItemIterator = QList< QwtPlotItem* >::ConstIterator;

/**
 * @brief A dictionary for plot items
 *
 * QwtPlotDict organizes plot items in increasing z-order.
 * If autoDelete() is enabled, all attached items will be deleted
 * in the destructor of the dictionary.
 * QwtPlotDict can be used to get access to all QwtPlotItem items - or all
 * items of a specific type -  that are currently on the plot.
 *
 * @sa QwtPlotItem::attach(), QwtPlotItem::detach(), QwtPlotItem::z()
 */
class QWT_EXPORT QwtPlotDict
{
public:
	// Constructor
	explicit QwtPlotDict();
	// Destructor
	virtual ~QwtPlotDict();

	// Set the auto-delete mode
	void setAutoDelete(bool);
	// Get the auto-delete mode
	bool autoDelete() const;

	// Get the list of all items
	const QwtPlotItemList& itemList() const;
	// Get the list of items with a specific RTTI value
	QwtPlotItemList itemList(int rtti) const;

	// Detach items from the dictionary
	void detachItems(int rtti = QwtPlotItem::Rtti_PlotItem, bool autoDelete = true);

protected:
	/// Insert an item into the dictionary
	void insertItem(QwtPlotItem*);
	/// Remove an item from the dictionary
	void removeItem(QwtPlotItem*);

private:
	QWT_DECLARE_PRIVATE(QwtPlotDict)
};

#endif

/*** End of inlined file: qwt_plot_dict.h ***/


#include <qrect.h>
#include <qset.h>
#include <qstring.h>

class QwtPlot;
class QwtPlotItem;

/**
 * @brief Utility class for querying QwtPlotItem types and filtering plot items
 * @details QwtPlotItemInfo provides static methods to determine the runtime type
 *          of plot items, filter items by category, and retrieve basic information
 *          such as data size and bounding rectangle. This class does not modify
 *          any plot or item state.
 *
 * @code
 * QwtPlot* plot = ...;
 * QwtPlotItemList curves = Qwt::QwtPlotItemInfo::xySeriesItems(plot);
 * for (auto* item : curves) {
 *     qDebug() << item->title().text()
 *              << "has" << Qwt::QwtPlotItemInfo::dataSize(item) << "points";
 * }
 * @endcode
 *
 * @sa QwtPlotDataAccess, QwtPlotStyling
 */
class QWT_EXPORT QwtPlotItemInfo
{
public:
	// Check if item is a QwtPlotSeriesItem subclass
	static bool isSeriesItem(const QwtPlotItem* item);

	// Check if item stores QPointF data (curve, bar chart)
	static bool isXYSeriesItem(const QwtPlotItem* item);

	// Check if item stores QwtIntervalSample data (interval curve, histogram)
	static bool isIntervalSeriesItem(const QwtPlotItem* item);

	// Check if item is a decorator (grid, marker, scale, text label, etc.)
	static bool isDecoratorItem(const QwtPlotItem* item);

	// Check if item holds any data series
	static bool isDataItem(const QwtPlotItem* item);

	// Get all QwtPlotSeriesItem instances from a plot
	static QwtPlotItemList seriesItems(const QwtPlot* plot);

	// Get all QPointF-based series items from a plot
	static QwtPlotItemList xySeriesItems(const QwtPlot* plot);

	// Filter items by a single rtti value
	static QwtPlotItemList filterByRtti(const QwtPlot* plot, int rtti);

	// Filter items by a set of rtti values
	static QwtPlotItemList filterByRtti(const QwtPlot* plot, const QSet< int >& rttiSet);

	// Get all currently visible items
	static QwtPlotItemList visibleItems(const QwtPlot* plot);

	// Get the number of data samples, or -1 if not a data item
	static int dataSize(const QwtPlotItem* item);

	// Get the bounding rectangle of the data, or an invalid rect if not a data item
	static QRectF dataRect(const QwtPlotItem* item);

	// Get a human-readable name for an rtti value
	static QString rttiName(int rtti);
};

#endif  // QWT_PLOT_ITEM_INFO_H

/*** End of inlined file: qwt_plot_item_info.h ***/


/*** Start of inlined file: qwt_plot_data_access.h ***/
#ifndef QWT_PLOT_DATA_ACCESS_H
#define QWT_PLOT_DATA_ACCESS_H


#include <qpoint.h>
#include <qrect.h>
#include <qvector.h>

class QPainterPath;
class QwtPlotItem;
class QwtIntervalSample;
class QwtPoint3D;
class QwtOHLCSample;
class QwtSetSample;
class QwtVectorFieldSample;
class QwtBoxSample;

/**
 * @brief Utility class for reading and writing sample data from QwtPlotItem instances
 * @details QwtPlotDataAccess provides type-safe static methods to extract or set
 *          sample data from any QwtPlotItem. The methods use the item's rtti to
 *          dispatch to the correct underlying QwtSeriesStore type.
 *
 *          Supported data types:
 *          - QPointF: QwtPlotCurve, QwtPlotBarChart
 *          - QwtIntervalSample: QwtPlotIntervalCurve, QwtPlotHistogram
 *          - QwtPoint3D: QwtPlotSpectroCurve
 *          - QwtOHLCSample: QwtPlotTradingCurve
 *          - QwtSetSample: QwtPlotMultiBarChart
 *          - QwtVectorFieldSample: QwtPlotVectorField
 *          - QwtBoxSample: QwtPlotBoxChart
 *
 * @code
 * QwtPlotItem* item = ...;
 * QVector<QPointF> data = Qwt::QwtPlotDataAccess::xySamples(item);
 * if (!data.isEmpty()) {
 *     qDebug() << "First point:" << data.first();
 * }
 * @endcode
 *
 * @sa QwtPlotItemInfo, QwtSeriesStore
 */
class QWT_EXPORT QwtPlotDataAccess
{
public:
	// ---- QPointF data (QwtPlotCurve, QwtPlotBarChart) ----

	// Extract XY samples as QVector<QPointF>
	static QVector< QPointF > xySamples(const QwtPlotItem* item);

	// Extract XY samples into separate x and y vectors
	static void xySamples(const QwtPlotItem* item, QVector< double >& x, QVector< double >& y);

	// Set XY samples from QVector<QPointF>
	static bool setXYSamples(QwtPlotItem* item, const QVector< QPointF >& data);

	// Set XY samples from separate x and y vectors
	static bool setXYSamples(QwtPlotItem* item, const QVector< double >& x, const QVector< double >& y);

	// ---- QwtIntervalSample data (QwtPlotIntervalCurve, QwtPlotHistogram) ----

	// Extract interval samples
	static QVector< QwtIntervalSample > intervalSamples(const QwtPlotItem* item);

	// Set interval samples
	static bool setIntervalSamples(QwtPlotItem* item, const QVector< QwtIntervalSample >& data);

	// ---- QwtPoint3D data (QwtPlotSpectroCurve) ----

	// Extract 3D point samples
	static QVector< QwtPoint3D > xyzSamples(const QwtPlotItem* item);

	// Set 3D point samples
	static bool setXyzSamples(QwtPlotItem* item, const QVector< QwtPoint3D >& data);

	// ---- QwtOHLCSample data (QwtPlotTradingCurve) ----

	// Extract OHLC samples
	static QVector< QwtOHLCSample > ohlcSamples(const QwtPlotItem* item);

	// Set OHLC samples
	static bool setOhlcSamples(QwtPlotItem* item, const QVector< QwtOHLCSample >& data);

	// ---- QwtSetSample data (QwtPlotMultiBarChart) ----

	// Extract set samples
	static QVector< QwtSetSample > setSamples(const QwtPlotItem* item);

	// Set set samples
	static bool setSetSamples(QwtPlotItem* item, const QVector< QwtSetSample >& data);

	// ---- QwtVectorFieldSample data (QwtPlotVectorField) ----

	// Extract vector field samples
	static QVector< QwtVectorFieldSample > vectorFieldSamples(const QwtPlotItem* item);

	// Set vector field samples
	static bool setVectorFieldSamples(QwtPlotItem* item, const QVector< QwtVectorFieldSample >& data);

	// ---- QwtBoxSample data (QwtPlotBoxChart) ----

	// Extract box samples
	static QVector< QwtBoxSample > boxSamples(const QwtPlotItem* item);

	// Set box samples
	static bool setBoxSamples(QwtPlotItem* item, const QVector< QwtBoxSample >& data);

	// ---- Generic template: extract from QwtSeriesStore<T> ----

	// Extract all samples from a QwtSeriesStore
	template< typename T >
	static QVector< T > samples(const QwtSeriesStore< T >* store);

	// Extract a range of samples from a QwtSeriesStore
	template< typename T >
	static QVector< T > samples(const QwtSeriesStore< T >* store, int from, int to);

	// ---- Range-based extraction ----

	// Extract XY samples within a rectangular range
	static QVector< QPointF > xySamplesInRange(const QwtPlotItem* item, const QRectF& range);

	// Extract XY samples within a path range
	static QVector< QPointF > xySamplesInRange(const QwtPlotItem* item, const QPainterPath& range);

	// ---- Range-based removal ----

	// Remove XY samples within a rectangular range, return count removed
	static int removeSamplesInRange(QwtPlotItem* item, const QRectF& range);

	// Remove XY samples within a path range, return count removed
	static int removeSamplesInRange(QwtPlotItem* item, const QPainterPath& range);
};

// Template implementations

template< typename T >
QVector< T > QwtPlotDataAccess::samples(const QwtSeriesStore< T >* store)
{
	QVector< T > result;
	if (!store)
		return result;

	const size_t size = store->dataSize();
	result.reserve(static_cast< int >(size));
	for (size_t i = 0; i < size; ++i)
		result.append(store->sample(i));

	return result;
}

template< typename T >
QVector< T > QwtPlotDataAccess::samples(const QwtSeriesStore< T >* store, int from, int to)
{
	QVector< T > result;
	if (!store || from < 0)
		return result;

	const int size = static_cast< int >(store->dataSize());
	if (to < 0 || to >= size)
		to = size - 1;

	for (int i = from; i <= to; ++i)
		result.append(store->sample(static_cast< size_t >(i)));

	return result;
}

#endif  // QWT_PLOT_DATA_ACCESS_H

/*** End of inlined file: qwt_plot_data_access.h ***/


/*** Start of inlined file: qwt_plot_transform.h ***/
#ifndef QWT_PLOT_TRANSFORM_H
#define QWT_PLOT_TRANSFORM_H


#include <qpoint.h>
#include <qrect.h>

class QPainterPath;
class QwtPlot;

/**
 * @brief Utility class for coordinate transformations on a QwtPlot
 * @details QwtPlotTransform provides static methods to convert between different
 *          coordinate systems, compute pixel offsets, and determine the visible
 *          data range. All methods are read-only and do not modify the plot.
 *
 *          Coordinate systems in Qwt:
 *          - Data coordinates: the actual x/y values of the plotted data
 *          - Screen coordinates: pixel positions on the canvas widget
 *          - Cross-axis transformation: converting data from one axis pair to
 *            another while preserving the same screen position
 *
 * @code
 * QwtPlot* plot = ...;
 * QRectF visible = Qwt::QwtPlotTransform::visibleRange(plot);
 * qDebug() << "Visible range:" << visible;
 *
 * // Convert a mouse click to data coordinates
 * QPointF dataPoint = Qwt::QwtPlotTransform::toPlotPoint(plot, mousePos);
 * @endcode
 *
 * @sa QwtPlot::invTransform(), QwtPlot::transform(), QwtScaleMap
 */
class QWT_EXPORT QwtPlotTransform
{
public:
	// ---- Cross-axis transformation ----

	// Transform a point from one axis pair to another (same screen position)
	static QPointF
	transformPoint(const QwtPlot* plot, const QPointF& point, QwtAxisId fromX, QwtAxisId fromY, QwtAxisId toX, QwtAxisId toY);

	// Transform a path from one axis pair to another
	static QPainterPath
	transformPath(const QwtPlot* plot, const QPainterPath& path, QwtAxisId fromX, QwtAxisId fromY, QwtAxisId toX, QwtAxisId toY);

	// ---- Screen / data coordinate conversion ----

	// Convert screen position to data coordinates
	static QPointF toPlotPoint(const QwtPlot* plot,
							   const QPointF& screenPos,
							   QwtAxisId xAxis = QwtAxis::XBottom,
							   QwtAxisId yAxis = QwtAxis::YLeft);

	// Convert data coordinates to screen position
	static QPointF toScreenPoint(const QwtPlot* plot,
								 const QPointF& plotPoint,
								 QwtAxisId xAxis = QwtAxis::XBottom,
								 QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Pixel offset ----

	// Compute the data-coordinate offset corresponding to 1 pixel
	static QPointF onePixelOffset(const QwtPlot* plot, QwtAxisId xAxis = QwtAxis::XBottom, QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Visible range ----

	// Get the currently visible data range
	static QRectF visibleRange(const QwtPlot* plot, QwtAxisId xAxis = QwtAxis::XBottom, QwtAxisId yAxis = QwtAxis::YLeft);

	// ---- Total data range ----

	// Get the union of all data item bounding rectangles
	static QRectF totalDataRange(const QwtPlot* plot, bool onlyVisible = true);
};

#endif  // QWT_PLOT_TRANSFORM_H

/*** End of inlined file: qwt_plot_transform.h ***/


/*** Start of inlined file: qwt_plot_styling.h ***/
#ifndef QWT_PLOT_STYLING_H
#define QWT_PLOT_STYLING_H


/*** Start of inlined file: qwt_symbol.h ***/
#ifndef QWT_SYMBOL_H
#define QWT_SYMBOL_H


#include <qpolygon.h>
#include <qpen.h>
#include <qbrush.h>

class QPainter;
class QSize;
class QBrush;
class QPen;
class QColor;
class QPointF;
class QPainterPath;
class QPixmap;
class QByteArray;
class QwtGraphic;

/**
 * @brief A class for drawing symbols
 */
class QWT_EXPORT QwtSymbol
{
public:
	/**
	 * @brief Symbol Style
	 * @sa setStyle(), style()
	 */
	enum Style
	{
		//! No Style. The symbol cannot be drawn.
		NoSymbol = -1,

		//! Ellipse or circle
		Ellipse,

		//! Rectangle
		Rect,

		//! Diamond
		Diamond,

		//! Triangle pointing upwards
		Triangle,

		//! Triangle pointing downwards
		DTriangle,

		//! Triangle pointing upwards
		UTriangle,

		//! Triangle pointing left
		LTriangle,

		//! Triangle pointing right
		RTriangle,

		//! Cross (+)
		Cross,

		//! Diagonal cross (X)
		XCross,

		//! Horizontal line
		HLine,

		//! Vertical line
		VLine,

		//! X combined with +
		Star1,

		//! Six-pointed star
		Star2,

		//! Hexagon
		Hexagon,

		/**
		 * The symbol is represented by a painter path, where the
		 * origin ( 0, 0 ) of the path coordinate system is mapped to
		 * the position of the symbol.
		 * @sa setPath(), path()
		 */
		Path,

		/**
		 * The symbol is represented by a pixmap. The pixmap is centered
		 * or aligned to its pin point.
		 * @sa setPinPoint()
		 */
		Pixmap,

		/**
		 * The symbol is represented by a graphic. The graphic is centered
		 * or aligned to its pin point.
		 * @sa setPinPoint()
		 */
		Graphic,

		/**
		 * The symbol is represented by a SVG graphic. The graphic is centered
		 * or aligned to its pin point.
		 * @sa setPinPoint()
		 */
		SvgDocument,

		/**
		 * Styles >= QwtSymbol::UserSymbol are reserved for derived
		 * classes of QwtSymbol that overload drawSymbols() with
		 * additional application specific symbol types.
		 */
		UserStyle = 1000
	};

	/**
	 * @brief Cache policy for symbol rendering
	 *
	 * Depending on the render engine and the complexity of the
	 * symbol shape it might be faster to render the symbol
	 * to a pixmap and to paint this pixmap.
	 *
	 * F.e. the raster paint engine is a pure software renderer
	 * where in cache mode a draw operation usually ends in
	 * raster operation with the the backing store, that are usually
	 * faster, than the algorithms for rendering polygons.
	 * But the opposite can be expected for graphic pipelines
	 * that can make use of hardware acceleration.
	 *
	 * The default setting is AutoCache
	 *
	 * @sa setCachePolicy(), cachePolicy()
	 *
	 * @note The policy has no effect, when the symbol is painted
	 *       to a vector graphics format ( PDF, SVG ).
	 * @warning Since Qt 4.8 raster is the default backend on X11
	 */
	enum CachePolicy
	{
		//! Don't use a pixmap cache
		NoCache,

		//! Always use a pixmap cache
		Cache,

		/**
		 * Use a cache when one of the following conditions is true:
		 * - The symbol is rendered with the software renderer ( QPaintEngine::Raster )
		 */
		AutoCache
	};

public:
	// Constructor with style
	explicit QwtSymbol(Style = NoSymbol);
	// Constructor with style, brush, pen and size
	QwtSymbol(Style, const QBrush&, const QPen&, const QSize&);
	// Constructor with painter path, brush and pen
	QwtSymbol(const QPainterPath&, const QBrush&, const QPen&);

	// Destructor
	virtual ~QwtSymbol();

	// Set cache policy
	void setCachePolicy(CachePolicy);
	// Get cache policy
	CachePolicy cachePolicy() const;

	// Set size
	void setSize(const QSize&);
	// Set size with width and height
	void setSize(int width, int height = -1);
	// Get size
	const QSize& size() const;

	// Set pin point
	void setPinPoint(const QPointF& pos, bool enable = true);
	// Get pin point
	QPointF pinPoint() const;

	// Enable/disable pin point
	void setPinPointEnabled(bool);
	// Check if pin point is enabled
	bool isPinPointEnabled() const;

	// Set color
	virtual void setColor(const QColor&);

	// Set brush
	void setBrush(const QBrush&);
	// Get brush
	const QBrush& brush() const;

	// Set pen with color, width and style
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	// Set pen
	void setPen(const QPen&);
	// Get pen
	const QPen& pen() const;

	// Set style
	void setStyle(Style);
	// Get style
	Style style() const;

	// Set painter path
	void setPath(const QPainterPath&);
	// Get painter path
	const QPainterPath& path() const;

	// Set pixmap
	void setPixmap(const QPixmap&);
	// Get pixmap
	const QPixmap& pixmap() const;

	// Set graphic
	void setGraphic(const QwtGraphic&);
	// Get graphic
	const QwtGraphic& graphic() const;

#ifndef QWT_NO_SVG
	// Set SVG document
	void setSvgDocument(const QByteArray&);
#endif

	// Draw symbol in rectangle
	void drawSymbol(QPainter*, const QRectF&) const;
	// Draw symbol at point
	void drawSymbol(QPainter*, const QPointF&) const;
	// Draw symbols at polygon points
	void drawSymbols(QPainter*, const QPolygonF&) const;
	// Draw symbols at points
	void drawSymbols(QPainter*, const QPointF*, int numPoints) const;

	// Get bounding rectangle
	virtual QRect boundingRect() const;
	// Invalidate cache
	void invalidateCache();

protected:
	virtual void renderSymbols(QPainter*, const QPointF*, int numPoints) const;

private:
	QwtSymbol(const QwtSymbol&)            = delete;
	QwtSymbol& operator=(const QwtSymbol&) = delete;
	QWT_DECLARE_PRIVATE(QwtSymbol)
};

/**
 * @brief Draw the symbol at a specified position
 * @param painter Painter
 * @param pos Position of the symbol in screen coordinates
 * @sa drawSymbols()
 *
 */
inline void QwtSymbol::drawSymbol(QPainter* painter, const QPointF& pos) const
{
	drawSymbols(painter, &pos, 1);
}

/**
 * @brief Draw symbols at the specified points
 * @param painter Painter
 * @param points Positions of the symbols in screen coordinates
 * @sa drawSymbol()
 *
 */
inline void QwtSymbol::drawSymbols(QPainter* painter, const QPolygonF& points) const
{
	drawSymbols(painter, points.data(), points.size());
}

#endif

/*** End of inlined file: qwt_symbol.h ***/


#include <qbrush.h>
#include <qcolor.h>
#include <qpen.h>
#include <qsize.h>

class QwtPlot;
class QwtPlotItem;
class QwtPlotCurve;

/**
 * @brief Utility class for reading and writing visual style properties of QwtPlotItem
 * @details QwtPlotStyling provides type-safe static methods to get or set the color,
 *          pen, brush, and symbol of any QwtPlotItem, dispatching through the item's
 *          rtti to call the correct type-specific API.
 *
 *          Also provides convenience methods for common styling operations such as
 *          setting a curve's symbol or recommending pen widths based on data density.
 *
 * @code
 * QwtPlotItem* item = ...;
 *
 * // Get color regardless of item type
 * QColor c = Qwt::QwtPlotStyling::color(item);
 *
 * // Set color uniformly
 * Qwt::QwtPlotStyling::setColor(item, Qt::red);
 *
 * // Add a symbol to a curve
 * Qwt::QwtPlotStyling::setSymbol(curve, QwtSymbol::Ellipse, Qt::blue, QSize(6, 6));
 * @endcode
 *
 * @sa QwtPlotItemInfo, QwtPlotDataAccess
 */
class QWT_EXPORT QwtPlotStyling
{
public:
	// ---- Color ----

	// Get the representative color of a plot item
	static QColor color(const QwtPlotItem* item, const QColor& defaultColor = QColor());

	// Set the color of a plot item (dispatches to pen or brush)
	static bool setColor(QwtPlotItem* item, const QColor& color);

	// ---- Pen ----

	// Get the pen of a plot item
	static QPen pen(const QwtPlotItem* item);

	// Set the pen of a plot item
	static bool setPen(QwtPlotItem* item, const QPen& pen);

	// ---- Brush ----

	// Get the brush of a plot item
	static QBrush brush(const QwtPlotItem* item);

	// Set the brush of a plot item
	static bool setBrush(QwtPlotItem* item, const QBrush& brush);

	// ---- Curve symbol ----

	// Set a symbol on a curve with style and size
	static void setSymbol(QwtPlotCurve* curve, QwtSymbol::Style style, const QSize& size = QSize(8, 8));

	// Set a symbol on a curve with style, color and size
	static void setSymbol(QwtPlotCurve* curve, QwtSymbol::Style style, const QColor& color, const QSize& size = QSize(8, 8));

	// ---- Curve line style ----

	// Set curve line pen style and width
	static void setLineStyle(QwtPlotCurve* curve, Qt::PenStyle style, qreal width = 0.0);

	// ---- Recommended values ----

	// Recommend a pen width based on the number of data points
	static qreal recommendPenWidth(int pointCount);

	// ---- Force replot ----

	// Force an immediate replot even when autoReplot is disabled
	static void forceReplot(QwtPlot* plot);
};

#endif  // QWT_PLOT_STYLING_H

/*** End of inlined file: qwt_plot_styling.h ***/


/*** Start of inlined file: qwt_pyplot.h ***/
#ifndef QWT_PYPLOT_H
#define QWT_PYPLOT_H


#include <qobject.h>
#include <qcolor.h>
#include <qpen.h>
#include <qstring.h>
#include <qvector.h>

class QPointF;
class QRectF;
class QwtFigure;
class QwtPlot;
class QwtPlotCurve;
class QwtPlotBarChart;
class QwtPlotHistogram;
class QwtPlotBoxChart;
class QwtPlotIntervalCurve;
class QwtPlotSpectrogram;
class QwtPlotVectorField;
class QwtPlotTradingCurve;
class QwtPlotGrid;
class QwtPlotMarker;
class QwtPlotZoneItem;
class QwtPlotArrowMarker;
class QwtPlotLegendItem;
class QwtBoxSample;
class QwtOHLCSample;

/**
 * @brief Parsed representation of a matplotlib-style format string
 *
 * @details Parses format strings like "r-o", "b--", "g^:", "ko" etc.
 *          The format string can contain up to three components:
 *          - Color character: b, g, r, c, m, y, k, w
 *          - Marker character: o, s, ^, v, D, x, +, *, .
 *          - Line style: -, --, -., :
 *
 *          If only a marker is specified without a line style (e.g. "ro"),
 *          the line is suppressed (noLine = true), matching matplotlib behavior.
 *
 * @sa QwtPyPlot
 */
struct QWT_EXPORT QwtFormatString
{
	QColor color;
	QwtSymbol::Style marker = QwtSymbol::NoSymbol;
	Qt::PenStyle lineStyle  = Qt::SolidLine;
	bool hasColor           = false;
	bool hasMarker          = false;
	bool hasLineStyle       = false;
	bool noLine             = false;

	// Parse a matplotlib format string
	static QwtFormatString parse(const QString& fmt);
};

/**
 * @brief Matplotlib pyplot-like interface for Qwt plotting
 *
 * @details QwtPyPlot provides a high-level, stateful API inspired by
 *          matplotlib's pyplot module. It wraps a QwtFigure (or a single
 *          QwtPlot) and delegates all operations to the existing Qwt
 *          infrastructure (QwtPlotFactory, QwtPlotStyling, etc.).
 *
 *          The class maintains a "current axes" pointer (like matplotlib's
 *          gca()), so successive calls to plot(), setTitle(), etc. always
 *          operate on the active subplot.
 *
 * @par Example:
 * @code
 * // Create a figure with 2 subplots
 * QwtFigure* fig = new QwtFigure;
 * QwtPyPlot plt(fig);
 *
 * plt.subplot(2, 1, 1);
 * plt.plot({0, 1, 2, 3}, {1, 4, 2, 5}, "r-o", "Temperature");
 * plt.setTitle("Sensor Data");
 * plt.grid(true);
 * plt.legend();
 *
 * plt.subplot(2, 1, 2);
 * plt.bar({10, 20, 30, 40}, "b", "Sales");
 *
 * plt.savefig("output.png", 300);
 * fig->show();
 * @endcode
 *
 * @par Single-plot mode:
 * @code
 * QwtPlot* plot = new QwtPlot;
 * QwtPyPlot plt(plot);
 * plt.plot(x, y, "b--");
 * plt.scatter(x2, y2, 50, "r");
 * plot->show();
 * @endcode
 *
 * @sa QwtFigure, QwtPlot, QwtPlotFactory, QwtPlotStyling
 */
class QWT_EXPORT QwtPyPlot : public QObject
{
	Q_OBJECT

public:
	// Construct from a QwtFigure (multi-subplot mode)
	explicit QwtPyPlot(QwtFigure* figure, QObject* parent = nullptr);

	// Construct from a single QwtPlot (single-plot mode)
	explicit QwtPyPlot(QwtPlot* plot, QObject* parent = nullptr);

	~QwtPyPlot() override;

	// ---- State management ----

	// Get the current figure (like matplotlib's gcf)
	QwtFigure* gcf() const;

	// Get the current axes (like matplotlib's gca)
	QwtPlot* gca() const;

	// Set the current axes (like matplotlib's sca)
	void sca(QwtPlot* plot);

	// ---- Figure operations ----

	// Create a subplot in a grid layout (1-based index, like matplotlib)
	QwtPlot* subplot(int rows, int cols, int index);

	// Add axes at a normalized rectangle position
	QwtPlot* addAxes(const QRectF& rect = QRectF(0.1, 0.1, 0.8, 0.8));

	// Create a twin Y-axis (like matplotlib's twinx)
	QwtPlot* twinx(QwtPlot* host = nullptr);

	// Create a twin X-axis (like matplotlib's twiny)
	QwtPlot* twiny(QwtPlot* host = nullptr);

	// Apply tight layout to align all subplot axes
	void tightLayout();

	// ---- Plotting methods (operate on gca()) ----

	// Plot y-only data (x = index)
	QwtPlotCurve* plot(const QVector< double >& y, const QString& fmt = QString(), const QString& label = QString());

	// Plot x-y data from separate vectors
	QwtPlotCurve* plot(const QVector< double >& x,
					   const QVector< double >& y,
					   const QString& fmt   = QString(),
					   const QString& label = QString());

	// Plot from QPointF data
	QwtPlotCurve* plot(const QVector< QPointF >& data, const QString& fmt = QString(), const QString& label = QString());

	// Scatter plot (markers only, no lines)
	QwtPlotCurve* scatter(const QVector< double >& x,
						  const QVector< double >& y,
						  double size          = 20,
						  const QString& color = QString(),
						  const QString& label = QString());

	// Bar chart from y-only values (x = index)
	QwtPlotBarChart* bar(const QVector< double >& values, const QString& color = QString(), const QString& label = QString());

	// Bar chart from x-y data with configurable width
	QwtPlotBarChart* bar(const QVector< double >& x,
						 const QVector< double >& values,
						 double width         = 0.8,
						 const QString& color = QString(),
						 const QString& label = QString());

	// Histogram from raw data with automatic binning
	QwtPlotHistogram*
	hist(const QVector< double >& data, int bins = 10, const QString& color = QString(), const QString& label = QString());

	// Box plot from pre-computed box samples
	QwtPlotBoxChart* boxplot(const QVector< QwtBoxSample >& data, const QString& label = QString());

	// Fill the area between two curves
	QwtPlotIntervalCurve* fillBetween(const QVector< double >& x,
									  const QVector< double >& y1,
									  const QVector< double >& y2,
									  const QString& color = QString(),
									  double alpha         = 0.3);

	// Error bars (symmetric y-error)
	QwtPlotIntervalCurve* errorbar(const QVector< double >& x,
								   const QVector< double >& y,
								   const QVector< double >& yerr,
								   const QString& fmt   = QString(),
								   const QString& label = QString());

	// Display a 2D matrix as a color-mapped image
	QwtPlotSpectrogram*
	imshow(const QVector< QVector< double > >& data, const QString& cmap = "viridis", double vmin = 0.0, double vmax = 0.0);

	// Draw contour lines from a 2D matrix
	QwtPlotSpectrogram* contour(const QVector< QVector< double > >& data,
								const QList< double >& levels = {},
								const QString& cmap           = "viridis");

	// Quiver plot (vector field)
	QwtPlotVectorField* quiver(const QVector< double >& x,
							   const QVector< double >& y,
							   const QVector< double >& u,
							   const QVector< double >& v,
							   const QString& color = QString());

	// Candlestick (OHLC) chart
	QwtPlotTradingCurve* candlestick(const QVector< QwtOHLCSample >& data, const QString& label = QString());

	// ---- Auxiliary elements ----

	// Add or remove a grid
	QwtPlotGrid* grid(bool show = true, bool minor = false);

	// Add a horizontal line at y
	QwtPlotMarker* axhline(double y, const QString& fmt = QString());

	// Add a vertical line at x
	QwtPlotMarker* axvline(double x, const QString& fmt = QString());

	// Add a horizontal colored span between y1 and y2
	QwtPlotZoneItem* axhspan(double y1, double y2, const QString& color = QString(), double alpha = 0.3);

	// Add a vertical colored span between x1 and x2
	QwtPlotZoneItem* axvspan(double x1, double x2, const QString& color = QString(), double alpha = 0.3);

	// Add an arrow annotation from xytext to xy
	QwtPlotArrowMarker* annotate(const QString& text, const QPointF& xy, const QPointF& xytext);

	// Add a legend (in-canvas legend item)
	QwtPlotLegendItem* legend(const QString& loc = "best");

	// ---- Axis configuration ----

	// Set the plot title
	void setTitle(const QString& title);

	// Show or hide the plot title
	void setTitleVisible(bool visible);

	// Set the X-axis label
	void setXLabel(const QString& label);

	// Set the Y-axis label
	void setYLabel(const QString& label);

	// Set X-axis limits
	void setXLim(double min, double max);

	// Set Y-axis limits
	void setYLim(double min, double max);

	// Set X-axis scale type ("linear" or "log")
	void setXScale(const QString& scale);

	// Set Y-axis scale type ("linear" or "log")
	void setYScale(const QString& scale);

	// Set custom X-axis tick positions and optional labels
	void setXTicks(const QVector< double >& ticks, const QStringList& labels = {});

	// Set custom Y-axis tick positions and optional labels
	void setYTicks(const QVector< double >& ticks, const QStringList& labels = {});

	// Invert the X-axis
	void invertXAxis();

	// Invert the Y-axis
	void invertYAxis();

	// ---- Appearance ----

	// Set figure background color
	void setFaceColor(const QString& color);

	// Set axes canvas background color
	void setAxesColor(const QString& color);

	// Add a colorbar for a spectrogram
	void colorbar(QwtPlotSpectrogram* spectro = nullptr);

	// ---- Output ----

	// Save figure to file
	bool savefig(const QString& filename, int dpi = -1);

	// Show the figure or plot widget
	void show();

	// ---- Interaction ----

	// Enable/disable canvas panning
	void enablePan(bool enable = true);

	// Enable/disable canvas zooming (rubber-band)
	void enableZoom(bool enable = true);

private:
	// Apply a parsed format string to a curve
	void applyFormat(QwtPlotCurve* curve, const QwtFormatString& f);

	// Apply a parsed format string to a marker
	void applyFormat(QwtPlotMarker* marker, const QwtFormatString& f);

	// Parse a named color string to QColor
	static QColor namedColor(const QString& name);

	// Create a color map by name
	static class QwtLinearColorMap* createColorMap(const QString& name);

	QWT_DECLARE_PRIVATE(QwtPyPlot)
};

#endif  // QWT_PYPLOT_H

/*** End of inlined file: qwt_pyplot.h ***/

//!@}

/**
 * @brief Expand a size to the global strut (Qt5/Qt6 compatibility function)
 *
 * In Qt 5.0-5.14, QApplication::globalStrut() returns the application-defined
 * minimum widget size. This function expands the given size to at least that
 * minimum size.
 *
 * In Qt 5.15+ and Qt 6, globalStrut() has been removed and this function
 * returns the original size unchanged.
 *
 * @param size Original size
 * @return Size expanded to the global strut, or the original size on Qt 5.15+/Qt 6
 *
 * @internal
 * @warning This function is for internal use by Qwt widget classes only
 *          (such as QwtDial, QwtKnob, QwtSlider, etc.). Application code
 *          should not call this function.
 *
 * @since Qwt 6.0
 */
QSize QWT_EXPORT qwtExpandedToGlobalStrut(const QSize& size);

#endif  // QWT_UTILS_H

/*** End of inlined file: qwt_utils.h ***/


/*** Start of inlined file: qwt_dyngrid_layout.h ***/
#ifndef QWT_DYNGRID_LAYOUT_H
#define QWT_DYNGRID_LAYOUT_H

#include <qlayout.h>

template< typename T >
class QList;

/**
 * @brief Dynamic grid layout that adjusts columns and rows to the current size
 *
 * @details QwtDynGridLayout takes the space it gets, divides it up into rows and
 * columns, and puts each of the widgets it manages into the correct cell(s).
 * It lays out as many number of columns as possible (limited by maxColumns()).
 *
 *
 */
class QWT_EXPORT QwtDynGridLayout : public QLayout
{
	Q_OBJECT
public:
	// Constructor with parent widget, margin and spacing
	explicit QwtDynGridLayout(QWidget*, int margin = 0, int spacing = -1);
	// Constructor with spacing only
	explicit QwtDynGridLayout(int spacing = -1);

	// Destructor
	~QwtDynGridLayout() override;

	// Invalidate all internal caches
	virtual void invalidate() override;

	// Set the maximum number of columns
	void setMaxColumns(uint maxColumns);
	// Get the maximum number of columns
	uint maxColumns() const;

	// Get the number of rows in the current layout
	uint numRows() const;
	// Get the number of columns in the current layout
	uint numColumns() const;

	// Add a layout item to the next free position
	virtual void addItem(QLayoutItem*) override;

	// Get the item at a specific index
	virtual QLayoutItem* itemAt(int index) const override;
	// Remove and return the item at a specific index
	virtual QLayoutItem* takeAt(int index) override;
	// Get the number of items in the layout
	virtual int count() const override;

	// Set the expanding directions for the layout
	void setExpandingDirections(Qt::Orientations);
	// Get the expanding directions for the layout
	virtual Qt::Orientations expandingDirections() const override;
	// Calculate geometries for items with given number of columns
	QList< QRect > layoutItems(const QRect&, uint numColumns) const;

	// Get the maximum width of all layout items
	virtual int maxItemWidth() const;

	// Set the geometry for the layout
	virtual void setGeometry(const QRect&) override;

	// Check if the layout has height for width
	virtual bool hasHeightForWidth() const override;
	// Get the preferred height for a given width
	virtual int heightForWidth(int) const override;

	// Get the size hint for the layout
	virtual QSize sizeHint() const override;

	// Check if the layout is empty
	virtual bool isEmpty() const override;
	// Get the number of layout items
	uint itemCount() const;

	// Calculate the number of columns for a given width
	virtual uint columnsForWidth(int width) const;

protected:
	void layoutGrid(uint numColumns, QVector< int >& rowHeight, QVector< int >& colWidth) const;

	void stretchGrid(const QRect& rect, uint numColumns, QVector< int >& rowHeight, QVector< int >& colWidth) const;

private:
	void init();
	int maxRowWidth(int numColumns) const;

	QWT_DECLARE_PRIVATE(QwtDynGridLayout)
};

#endif

/*** End of inlined file: qwt_dyngrid_layout.h ***/


/*** Start of inlined file: qwt_weeding_curve_fitter.h ***/
#ifndef QWT_WEEDING_CURVE_FITTER_H
#define QWT_WEEDING_CURVE_FITTER_H


/*** Start of inlined file: qwt_curve_fitter.h ***/
#ifndef QWT_CURVE_FITTER_H
#define QWT_CURVE_FITTER_H


class QPainterPath;
class QPolygonF;

/**
 * @brief Abstract base class for curve fitting algorithms
 */
class QWT_EXPORT QwtCurveFitter
{
public:
	/*!
	   @brief Preferred mode of the fitting algorithm
	   @details Even if a QPainterPath can always be created from a QPolygonF,
				the overhead of the conversion can be avoided by indicating
				the preference of the implementation to the application code.
	 */
	enum Mode
	{
		/*!
		   The fitting algorithm creates a polygon - the implementation
		   of fitCurvePath() simply wraps the polygon into a path.
		   @sa QwtWeedingCurveFitter
		 */
		Polygon,

		/*!
		   The fitting algorithm creates a painter path - the implementation
		   of fitCurve() extracts a polygon from the path.
		   @sa QwtSplineCurveFitter
		 */
		Path
	};

	virtual ~QwtCurveFitter();

	// Get the preferred fitting mode
	Mode mode() const;

	// Find a curve which has the best fit to a series of data points
	virtual QPolygonF fitCurve(const QPolygonF& polygon) const = 0;

	// Find a curve path which has the best fit to a series of data points
	virtual QPainterPath fitCurvePath(const QPolygonF& polygon) const = 0;

protected:
	explicit QwtCurveFitter(Mode mode);

private:
	QwtCurveFitter(const QwtCurveFitter&)            = delete;
	QwtCurveFitter& operator=(const QwtCurveFitter&) = delete;

	const Mode m_mode;
};

#endif

/*** End of inlined file: qwt_curve_fitter.h ***/

/*!
   @brief A curve fitter implementing Douglas and Peucker algorithm

   The purpose of the Douglas and Peucker algorithm is that given a 'curve'
   composed of line segments to find a curve not too dissimilar but that
   has fewer points. The algorithm defines 'too dissimilar' based on the
   maximum distance (tolerance) between the original curve and the
   smoothed curve.

   The runtime of the algorithm increases non linear ( worst case O( n*n ) )
   and might be very slow for huge polygons. To avoid performance issues
   it might be useful to split the polygon ( setChunkSize() ) and to run the algorithm
   for these smaller parts. The disadvantage of having no interpolation
   at the borders is for most use cases irrelevant.

   The smoothed curve consists of a subset of the points that defined the
   original curve.

   In opposite to QwtSplineCurveFitter the Douglas and Peucker algorithm reduces
   the number of points. By adjusting the tolerance parameter according to the
   axis scales QwtSplineCurveFitter can be used to implement different
   level of details to speed up painting of curves of many points.
 */
class QWT_EXPORT QwtWeedingCurveFitter : public QwtCurveFitter
{
public:
	// Constructor with tolerance parameter
	explicit QwtWeedingCurveFitter(double tolerance = 1.0);
	// Destructor
	~QwtWeedingCurveFitter() override;

	// Set the tolerance for curve fitting
	void setTolerance(double);
	// Get the current tolerance value
	double tolerance() const;

	// Set the maximum number of points per chunk
	void setChunkSize(uint);
	// Get the current chunk size
	uint chunkSize() const;

	// Find a curve which has the best fit to a series of data points
	virtual QPolygonF fitCurve(const QPolygonF&) const override;
	// Find a curve path which has the best fit to a series of data points
	virtual QPainterPath fitCurvePath(const QPolygonF&) const override;

private:
	virtual QPolygonF simplify(const QPolygonF&) const;

	class Line;

	QWT_DECLARE_PRIVATE(QwtWeedingCurveFitter)
};

#endif

/*** End of inlined file: qwt_weeding_curve_fitter.h ***/


/*** Start of inlined file: qwt_null_paintdevice.h ***/
#ifndef QWT_NULL_PAINT_DEVICE_H
#define QWT_NULL_PAINT_DEVICE_H


#include <qpaintdevice.h>
#include <qpaintengine.h>

/**
 * @brief A null paint device that does nothing
 * @details Sometimes important layout/rendering geometries are not
 *          available or changeable from the public Qt class interface
 *          (e.g., hidden in the style implementation).
 *          QwtNullPaintDevice can be used to manipulate or filter out
 *          this information by analyzing the stream of paint primitives.
 *          For example, QwtNullPaintDevice is used by QwtPlotCanvas to identify
 *          styled backgrounds with rounded corners.
 */
class QWT_EXPORT QwtNullPaintDevice : public QPaintDevice
{
public:
	/**
	 * @brief Render mode for the paint device
	 * @details Controls how vector graphic primitives are processed.
	 */
	enum Mode
	{
		//! All vector graphic primitives are painted by corresponding draw methods
		NormalMode,

		//! Vector graphic primitives (beside polygons) are mapped to QPainterPath
		PolygonPathMode,

		//! All vector graphic primitives are mapped to QPainterPath
		PathMode
	};

	//! Constructor
	QwtNullPaintDevice();
	//! Destructor
	~QwtNullPaintDevice() override;

	//! Set the render mode
	void setMode(Mode);
	//! Get the render mode
	Mode mode() const;

	//! Return the paint engine
	virtual QPaintEngine* paintEngine() const override;

	//! Return metric information for the paint device
	virtual int metric(PaintDeviceMetric) const override;

	//! Draw rectangles (integer version)
	virtual void drawRects(const QRect*, int);
	//! Draw rectangles (floating point version)
	virtual void drawRects(const QRectF*, int);

	//! Draw lines (integer version)
	virtual void drawLines(const QLine*, int);
	//! Draw lines (floating point version)
	virtual void drawLines(const QLineF*, int);

	//! Draw ellipse (floating point version)
	virtual void drawEllipse(const QRectF&);
	//! Draw ellipse (integer version)
	virtual void drawEllipse(const QRect&);

	//! Draw a painter path
	virtual void drawPath(const QPainterPath&);

	//! Draw points (floating point version)
	virtual void drawPoints(const QPointF*, int);
	//! Draw points (integer version)
	virtual void drawPoints(const QPoint*, int);

	//! Draw polygon (floating point version)
	virtual void drawPolygon(const QPointF*, int, QPaintEngine::PolygonDrawMode);

	//! Draw polygon (integer version)
	virtual void drawPolygon(const QPoint*, int, QPaintEngine::PolygonDrawMode);

	//! Draw a pixmap
	virtual void drawPixmap(const QRectF&, const QPixmap&, const QRectF&);

	//! Draw a text item
	virtual void drawTextItem(const QPointF&, const QTextItem&);

	//! Draw a tiled pixmap
	virtual void drawTiledPixmap(const QRectF&, const QPixmap&, const QPointF&);

	//! Draw an image
	virtual void drawImage(const QRectF&, const QImage&, const QRectF&, Qt::ImageConversionFlags);

	//! Update the paint engine state
	virtual void updateState(const QPaintEngineState&);

protected:
	//! @return Size needed to implement metric()
	virtual QSize sizeMetrics() const = 0;

private:
	class PaintEngine;
	PaintEngine* m_engine;

	QWT_DECLARE_PRIVATE(QwtNullPaintDevice)
};

#endif

/*** End of inlined file: qwt_null_paintdevice.h ***/


/*** Start of inlined file: qwt_stylesheet_recorder.h ***/
#ifndef QWTSTYLESHEETRECORDER_H
#define QWTSTYLESHEETRECORDER_H

#include <QList>
#include <QVector>
#include <QRectF>
#include <QRectF>
#include <QPainterPath>
#include <QBrush>
#include <QPointF>

/**
 * @brief A paint device that records style sheet information for rendering.
 *
 * QwtStyleSheetRecorder is used to capture style information (borders, backgrounds, etc.)
 * for rendering styled widgets or elements.
 *
 */
class QWT_EXPORT QwtStyleSheetRecorder final : public QwtNullPaintDevice
{
public:
	/// Constructor with specified size
	explicit QwtStyleSheetRecorder(const QSize& size);
	/// Update the paint engine state
	virtual void updateState(const QPaintEngineState& state) override;
	/// Draw rectangles with floating-point coordinates
	virtual void drawRects(const QRectF* rects, int count) override;
	/// Draw rectangles with integer coordinates
	virtual void drawRects(const QRect* rects, int count) override;
	/// Draw a painter path
	virtual void drawPath(const QPainterPath& path) override;
	/// Set corner rectangles from a path
	void setCornerRects(const QPainterPath& path);

protected:
	/// Get the size metrics of the device
	virtual QSize sizeMetrics() const override;

private:
	/// Align corner rectangles to a reference rectangle
	void alignCornerRects(const QRectF& rect);

public:
	/// Clip rectangles for clipping operations
	QVector< QRectF > clipRects;

	/// Border structure containing path and rectangle information
	struct Border
	{
		QList< QPainterPath > pathList;
		QList< QRectF > rectList;
		QRegion clipRegion;
	} border;

	/// Background structure containing path, brush, and origin
	struct Background
	{
		QPainterPath path;
		QBrush brush;
		QPointF origin;
	} background;

private:
	const QSize m_size;

	QPen m_pen;
	QBrush m_brush;
	QPointF m_origin;
};

#endif  // QWTSTYLESHEETRECORDER_H

/*** End of inlined file: qwt_stylesheet_recorder.h ***/


/*** Start of inlined file: qwt_painter_command.h ***/
#ifndef QWT_PAINTER_COMMAND_H
#define QWT_PAINTER_COMMAND_H


#include <qpaintengine.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qpolygon.h>
#include <qpainterpath.h>

class QPainterPath;

/**
 * @brief Represents the attributes of a paint operation between QPainter and QPaintDevice
 *
 * QwtPainterCommand encapsulates different types of paint operations including
 * drawing paths, pixmaps, images, and state changes. It is used by QwtGraphic
 * to record and replay paint operations.
 *
 * @sa QwtGraphic::commands()
 *
 */
class QWT_EXPORT QwtPainterCommand
{
public:
	//! Type of the paint command
	enum Type
	{
		//! Invalid command
		Invalid = -1,

		//! Draw a QPainterPath
		Path,

		//! Draw a QPixmap
		Pixmap,

		//! Draw a QImage
		Image,

		//! QPainter state change
		State
	};

	//! Attributes how to paint a QPixmap
	struct PixmapData
	{
		QRectF rect;
		QPixmap pixmap;
		QRectF subRect;
	};

	//! Attributes how to paint a QImage
	struct ImageData
	{
		QRectF rect;
		QImage image;
		QRectF subRect;
		Qt::ImageConversionFlags flags;
	};

	//! Attributes of a state change
	struct StateData
	{
		QPaintEngine::DirtyFlags flags;

		QPen pen;
		QBrush brush;
		QPointF brushOrigin;
		QBrush backgroundBrush;
		Qt::BGMode backgroundMode;
		QFont font;
		QTransform transform;

		Qt::ClipOperation clipOperation;
		QRegion clipRegion;
		QPainterPath clipPath;
		bool isClipEnabled;

		QPainter::RenderHints renderHints;
		QPainter::CompositionMode compositionMode;
		qreal opacity;
	};

	QwtPainterCommand();
	QwtPainterCommand(const QwtPainterCommand&);
	QwtPainterCommand(QwtPainterCommand&&) noexcept;

	explicit QwtPainterCommand(const QPainterPath&);

	QwtPainterCommand(const QRectF& rect, const QPixmap&, const QRectF& subRect);

	QwtPainterCommand(const QRectF& rect, const QImage&, const QRectF& subRect, Qt::ImageConversionFlags);

	explicit QwtPainterCommand(const QPaintEngineState&);

	~QwtPainterCommand();

	QwtPainterCommand& operator=(const QwtPainterCommand&);
	QwtPainterCommand& operator=(QwtPainterCommand&&) noexcept;

	Type type() const;

	QPainterPath* path();
	const QPainterPath* path() const;

	PixmapData* pixmapData();
	const PixmapData* pixmapData() const;

	ImageData* imageData();
	const ImageData* imageData() const;

	StateData* stateData();
	const StateData* stateData() const;

private:
	void copy(const QwtPainterCommand&);
	void reset();

	Type m_type;

	union {
		QPainterPath* m_path;
		PixmapData* m_pixmapData;
		ImageData* m_imageData;
		StateData* m_stateData;
	};
};

//! @return Type of the command
inline QwtPainterCommand::Type QwtPainterCommand::type() const
{
	return m_type;
}

//! @return Painter path to be painted
inline const QPainterPath* QwtPainterCommand::path() const
{
	return m_path;
}

//! @return Attributes how to paint a QPixmap
inline const QwtPainterCommand::PixmapData* QwtPainterCommand::pixmapData() const
{
	return m_pixmapData;
}

//! @return Attributes how to paint a QImage
inline const QwtPainterCommand::ImageData* QwtPainterCommand::imageData() const
{
	return m_imageData;
}

//! @return Attributes of a state change
inline const QwtPainterCommand::StateData* QwtPainterCommand::stateData() const
{
	return m_stateData;
}

#endif

/*** End of inlined file: qwt_painter_command.h ***/


/*** Start of inlined file: qwt_graphic.h ***/
#ifndef QWT_GRAPHIC_H
#define QWT_GRAPHIC_H


#include <qmetatype.h>

/**
 * @brief A paint device for scalable graphics
 *
 * @details QwtGraphic is the representation of a graphic that is tailored for
 * scalability. Like QPicture it will be initialized by QPainter
 * operations and can be replayed later to any target paint device.
 *
 * While the usual image representations QImage and QPixmap are not
 * scalable Qt offers two paint devices, that might be candidates
 * for representing a vector graphic:
 *
 * - QPicture: Unfortunately QPicture had been forgotten, when Qt4
 *   introduced floating point based render engines. Its API
 *   is still on integers, what make it unusable for proper scaling.
 *
 * - QSvgRenderer/QSvgGenerator: Unfortunately QSvgRenderer hides too
 *   much information about its nodes in internal APIs, that are necessary
 *   for proper layout calculations. Also it is derived from QObject and
 *   can't be copied like QImage/QPixmap.
 *
 * QwtGraphic maps all scalable drawing primitives to a QPainterPath
 * and stores them together with the painter state changes
 * ( pen, brush, transformation ... ) in a list of QwtPaintCommands.
 * For being a complete QPaintDevice it also stores pixmaps or images,
 * what is somehow against the idea of the class, because these objects
 * can't be scaled without a loss in quality.
 *
 * The main issue about scaling a QwtGraphic object are the pens used for
 * drawing the outlines of the painter paths. While non cosmetic pens
 * ( QPen::isCosmetic() ) are scaled with the same ratio as the path,
 * cosmetic pens have a fixed width. A graphic might have paths with
 * different pens - cosmetic and non-cosmetic.
 *
 * QwtGraphic caches 2 different rectangles:
 *
 * - control point rectangle: The control point rectangle is the bounding
 *   rectangle of all control point rectangles of the painter paths,
 *   or the target rectangle of the pixmaps/images.
 *
 * - bounding rectangle: The bounding rectangle extends the control point
 *   rectangle by what is needed for rendering the outline with an unscaled pen.
 *
 * Because the offset for drawing the outline depends on the shape
 * of the painter path ( the peak of a triangle is different than the flat side )
 * scaling with a fixed aspect ratio always needs to be calculated from the
 * control point rectangle.
 *
 */
class QWT_EXPORT QwtGraphic : public QwtNullPaintDevice
{
public:
	/**
	 * @brief Hint how to render a graphic
	 *
	 */
	enum RenderHint
	{
		/**
		 * When rendering a QwtGraphic a specific scaling between
		 * the controlPointRect() and the coordinates of the target rectangle
		 * is set up internally in render().
		 *
		 * When RenderPensUnscaled is set this specific scaling is applied
		 * for the control points only, but not for the pens.
		 * All other painter transformations ( set up by application code )
		 * are supposed to work like usual.
		 *
		 */
		RenderPensUnscaled = 0x1
	};

	Q_DECLARE_FLAGS(RenderHints, RenderHint)

	/**
	 * @brief Indicator if the graphic contains a specific type of painter command
	 *
	 */
	enum CommandType
	{
		//! The graphic contains scalable vector data
		VectorData = 1 << 0,

		//! The graphic contains raster data ( QPixmap or QImage )
		RasterData = 1 << 1,

		//! The graphic contains transformations beyond simple translations
		Transformation = 1 << 2
	};

	Q_DECLARE_FLAGS(CommandTypes, CommandType)

	// Constructor
	QwtGraphic();
	// Copy constructor
	QwtGraphic(const QwtGraphic&);

	// Destructor
	~QwtGraphic() override;

	// Assignment operator
	QwtGraphic& operator=(const QwtGraphic&);

	// Clear all stored commands
	void reset();

	// Check if the graphic is null
	bool isNull() const;
	// Check if the graphic is empty
	bool isEmpty() const;

	// Get the types of painter commands being used
	CommandTypes commandTypes() const;

	// Replay all recorded painter commands
	void render(QPainter*) const;

	// Render graphic scaled to fit into given size
	void render(QPainter*, const QSizeF&, Qt::AspectRatioMode = Qt::IgnoreAspectRatio) const;

	// Render graphic aligned to a position
	void render(QPainter*, const QPointF&, Qt::Alignment = Qt::AlignTop | Qt::AlignLeft) const;

	// Render graphic scaled to fit into given rectangle
	void render(QPainter*, const QRectF&, Qt::AspectRatioMode = Qt::IgnoreAspectRatio) const;

	// Convert graphic to QPixmap in default size
	QPixmap toPixmap(qreal devicePixelRatio = 0.0) const;

	// Convert graphic to QPixmap with specified size
	QPixmap toPixmap(const QSize&, Qt::AspectRatioMode = Qt::IgnoreAspectRatio, qreal devicePixelRatio = 0.0) const;

	// Convert graphic to QImage in default size
	QImage toImage(qreal devicePixelRatio = 0.0) const;

	// Convert graphic to QImage with specified size
	QImage toImage(const QSize&, Qt::AspectRatioMode = Qt::IgnoreAspectRatio, qreal devicePixelRatio = 0.0) const;

	// Calculate the scaled bounding rectangle
	QRectF scaledBoundingRect(qreal sx, qreal sy) const;

	// Get the bounding rectangle
	QRectF boundingRect() const;
	// Get the control point rectangle
	QRectF controlPointRect() const;

	// Get the list of recorded paint commands
	const QVector< QwtPainterCommand >& commands() const;
	// Set the paint commands
	void setCommands(const QVector< QwtPainterCommand >&);

	// Set the default size
	void setDefaultSize(const QSizeF&);
	// Get the default size
	QSizeF defaultSize() const;

	// Get the height for a given width
	qreal heightForWidth(qreal width) const;
	// Get the width for a given height
	qreal widthForHeight(qreal height) const;

	// Set a render hint
	void setRenderHint(RenderHint, bool on = true);
	// Test a render hint
	bool testRenderHint(RenderHint) const;

	// Get the render hints
	RenderHints renderHints() const;

protected:
	virtual QSize sizeMetrics() const override;

	virtual void drawPath(const QPainterPath&) override;

	virtual void drawPixmap(const QRectF&, const QPixmap&, const QRectF&) override;

	virtual void drawImage(const QRectF&, const QImage&, const QRectF&, Qt::ImageConversionFlags) override;

	virtual void updateState(const QPaintEngineState&) override;

private:
	void renderGraphic(QPainter*, QTransform*) const;

	void updateBoundingRect(const QRectF&);
	void updateControlPointRect(const QRectF&);

	class PathInfo;

	QWT_DECLARE_PRIVATE(QwtGraphic)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtGraphic::RenderHints)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtGraphic::CommandTypes)
Q_DECLARE_METATYPE(QwtGraphic)

#endif

/*** End of inlined file: qwt_graphic.h ***/


/*** Start of inlined file: qwt_event_pattern.h ***/
#ifndef QWT_EVENT_PATTERN
#define QWT_EVENT_PATTERN


#include <qnamespace.h>
#include <qvector.h>

class QMouseEvent;
class QKeyEvent;

/**
 * @brief A collection of event patterns
 * @details QwtEventPattern introduces a level of indirection for mouse and
 *          keyboard inputs. Those are represented by symbolic names, so
 *          the application code can be configured by individual mappings.
 * @sa QwtPicker, QwtPickerMachine, QwtPlotZoomer
 */
class QWT_EXPORT QwtEventPattern
{
public:
	/*!
	   @brief Symbolic mouse input codes

	   QwtEventPattern implements 3 different settings for
	   mice with 1, 2, or 3 buttons that can be activated
	   using initMousePattern(). The default setting is for
	   3 button mice.

	   Individual settings can be configured using setMousePattern().

	   @sa initMousePattern(), setMousePattern(), setKeyPattern()
	 */
	enum MousePatternCode
	{
		/*!
		   The default setting for 1, 2 and 3 button mice is:

		   - Qt::LeftButton
		   - Qt::LeftButton
		   - Qt::LeftButton
		 */
		MouseSelect1,

		/*!
		   The default setting for 1, 2 and 3 button mice is:

		   - Qt::LeftButton + Qt::ControlModifier
		   - Qt::RightButton
		   - Qt::RightButton
		 */
		MouseSelect2,

		/*!
		   The default setting for 1, 2 and 3 button mice is:

		   - Qt::LeftButton + Qt::AltModifier
		   - Qt::LeftButton + Qt::AltModifier
		   - Qt::MidButton
		 */
		MouseSelect3,

		/*!
		   The default setting for 1, 2 and 3 button mice is:

		   - Qt::LeftButton + Qt::ShiftModifier
		   - Qt::LeftButton + Qt::ShiftModifier
		   - Qt::LeftButton + Qt::ShiftModifier
		 */
		MouseSelect4,

		/*!
		   The default setting for 1, 2 and 3 button mice is:

		   - Qt::LeftButton + Qt::ControlButton | Qt::ShiftModifier
		   - Qt::RightButton + Qt::ShiftModifier
		   - Qt::RightButton + Qt::ShiftModifier
		 */
		MouseSelect5,

		/*!
		   The default setting for 1, 2 and 3 button mice is:

		   - Qt::LeftButton + Qt::AltModifier + Qt::ShiftModifier
		   - Qt::LeftButton + Qt::AltModifier | Qt::ShiftModifier
		   - Qt::MidButton + Qt::ShiftModifier
		 */
		MouseSelect6,

		//! Number of mouse patterns
		MousePatternCount
	};

	/*!
	   @brief Symbolic keyboard input codes

	   Individual settings can be configured using setKeyPattern()

	   @sa setKeyPattern(), setMousePattern()
	 */
	enum KeyPatternCode
	{
		//! Qt::Key_Return
		KeySelect1,

		//! Qt::Key_Space
		KeySelect2,

		//! Qt::Key_Escape
		KeyAbort,

		//! Qt::Key_Left
		KeyLeft,

		//! Qt::Key_Right
		KeyRight,

		//! Qt::Key_Up
		KeyUp,

		//! Qt::Key_Down
		KeyDown,

		//! Qt::Key_Plus
		KeyRedo,

		//! Qt::Key_Minus
		KeyUndo,

		//! Qt::Key_Escape
		KeyHome,

		//! Number of key patterns
		KeyPatternCount
	};

	//! A pattern for mouse events
	class MousePattern
	{
	public:
		//! Constructor
		MousePattern(Qt::MouseButton btn = Qt::NoButton, Qt::KeyboardModifiers modifierCodes = Qt::NoModifier)
			: button(btn), modifiers(modifierCodes)
		{
		}

		//! Button
		Qt::MouseButton button;

		//! Keyboard modifier
		Qt::KeyboardModifiers modifiers;
	};

	//! A pattern for key events
	class KeyPattern
	{
	public:
		//! Constructor
		KeyPattern(int keyCode = Qt::Key_unknown, Qt::KeyboardModifiers modifierCodes = Qt::NoModifier)
			: key(keyCode), modifiers(modifierCodes)
		{
		}

		//! Key code
		int key;

		//! Modifiers
		Qt::KeyboardModifiers modifiers;
	};

	// Constructor
	QwtEventPattern();
	// Destructor
	virtual ~QwtEventPattern();

	// Initialize mouse patterns depending on number of mouse buttons
	void initMousePattern(int numButtons);
	// Initialize key patterns with default settings
	void initKeyPattern();

	// Set a single mouse pattern by code
	void setMousePattern(MousePatternCode, Qt::MouseButton button, Qt::KeyboardModifiers = Qt::NoModifier);

	// Set a single key pattern by code
	void setKeyPattern(KeyPatternCode, int key, Qt::KeyboardModifiers modifiers = Qt::NoModifier);

	// Set all mouse patterns
	void setMousePattern(const QVector< MousePattern >&);
	// Set all key patterns
	void setKeyPattern(const QVector< KeyPattern >&);

	// Return the mouse pattern vector (const)
	const QVector< MousePattern >& mousePattern() const;
	// Return the key pattern vector (const)
	const QVector< KeyPattern >& keyPattern() const;

	// Return the mouse pattern vector (mutable)
	QVector< MousePattern >& mousePattern();
	// Return the key pattern vector (mutable)
	QVector< KeyPattern >& keyPattern();

	// Check if mouse event matches a pattern code
	bool mouseMatch(MousePatternCode, const QMouseEvent*) const;
	// Check if key event matches a pattern code
	bool keyMatch(KeyPatternCode, const QKeyEvent*) const;

protected:
	virtual bool mouseMatch(const MousePattern&, const QMouseEvent*) const;
	virtual bool keyMatch(const KeyPattern&, const QKeyEvent*) const;

private:
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4251)
#endif
	QVector< MousePattern > m_mousePattern;
	QVector< KeyPattern > m_keyPattern;
#if defined(_MSC_VER)
#pragma warning(pop)
#endif
};

//! Compare operator
inline bool operator==(QwtEventPattern::MousePattern b1, QwtEventPattern::MousePattern b2)
{
	return b1.button == b2.button && b1.modifiers == b2.modifiers;
}

//! Compare operator
inline bool operator==(QwtEventPattern::KeyPattern b1, QwtEventPattern::KeyPattern b2)
{
	return b1.key == b2.key && b1.modifiers == b2.modifiers;
}

#endif

/*** End of inlined file: qwt_event_pattern.h ***/


/*** Start of inlined file: qwt_painter.h ***/
#ifndef QWT_PAINTER_H
#define QWT_PAINTER_H


#include <qpalette.h>
#include <qpolygon.h>
#include <qpen.h>

#include <cmath>

class QwtScaleMap;
class QwtColorMap;
class QwtInterval;

class QPainter;
class QBrush;
class QWidget;
class QImage;
class QPixmap;
class QFontMetrics;
class QFontMetricsF;
class QTextDocument;
class QPainterPath;

/**
 * @brief A collection of QPainter workarounds
 *
 * QwtPainter provides a set of static methods that wrap QPainter operations
 * with workarounds for various Qt rendering issues. It handles device-specific
 * clipping, coordinate rounding, and performance optimizations for different
 * paint engines (raster, SVG, PDF, etc.).
 *
 */
class QWT_EXPORT QwtPainter
{
public:
	static void setPolylineSplitting(bool);
	static bool polylineSplitting();

	static void setRoundingAlignment(bool);
	static bool roundingAlignment();
	static bool roundingAlignment(const QPainter*);

	static void drawText(QPainter*, qreal x, qreal y, const QString&);
	static void drawText(QPainter*, const QPointF&, const QString&);
	static void drawText(QPainter*, qreal x, qreal y, qreal w, qreal h, int flags, const QString&);
	static void drawText(QPainter*, const QRectF&, int flags, const QString&);

#ifndef QT_NO_RICHTEXT
	static void drawSimpleRichText(QPainter*, const QRectF&, int flags, const QTextDocument&);
#endif

	static void drawRect(QPainter*, qreal x, qreal y, qreal w, qreal h);
	static void drawRect(QPainter*, const QRectF& rect);
	static void fillRect(QPainter*, const QRectF&, const QBrush&);

	static void drawEllipse(QPainter*, const QRectF&);
	static void drawPie(QPainter*, const QRectF& r, int a, int alen);

	static void drawLine(QPainter*, qreal x1, qreal y1, qreal x2, qreal y2);
	static void drawLine(QPainter*, const QPointF& p1, const QPointF& p2);
	static void drawLine(QPainter*, const QLineF&);

	static void drawPolygon(QPainter*, const QPolygonF&);
	static void drawPolyline(QPainter*, const QPolygonF&);
	static void drawPolyline(QPainter*, const QPointF*, int pointCount);

	static void drawPolygon(QPainter*, const QPolygon&);
	static void drawPolyline(QPainter*, const QPolygon&);
	static void drawPolyline(QPainter*, const QPoint*, int pointCount);

	static void drawPoint(QPainter*, const QPoint&);
	static void drawPoints(QPainter*, const QPolygon&);
	static void drawPoints(QPainter*, const QPoint*, int pointCount);

	static void drawPoint(QPainter*, qreal x, qreal y);
	static void drawPoint(QPainter*, const QPointF&);
	static void drawPoints(QPainter*, const QPolygonF&);
	static void drawPoints(QPainter*, const QPointF*, int pointCount);

	static void drawPath(QPainter*, const QPainterPath&);
	static void drawImage(QPainter*, const QRectF&, const QImage&);
	static void drawPixmap(QPainter*, const QRectF&, const QPixmap&);

	static void drawRoundFrame(QPainter*, const QRectF&, const QPalette&, int lineWidth, int frameStyle);

	static void
	drawRoundedFrame(QPainter*, const QRectF&, qreal xRadius, qreal yRadius, const QPalette&, int lineWidth, int frameStyle);

	static void drawFrame(QPainter*,
						  const QRectF& rect,
						  const QPalette& palette,
						  QPalette::ColorRole foregroundRole,
						  int lineWidth,
						  int midLineWidth,
						  int frameStyle);

	static void drawFocusRect(QPainter*, const QWidget*);
	static void drawFocusRect(QPainter*, const QWidget*, const QRect&);

	static void
	drawColorBar(QPainter*, const QwtColorMap&, const QwtInterval&, const QwtScaleMap&, Qt::Orientation, const QRectF&);

	static bool isAligning(const QPainter*);
	static bool isX11GraphicsSystem();

	static void fillPixmap(const QWidget*, QPixmap&, const QPoint& offset = QPoint());
	static void fillRegion(QPainter* painter, const QRegion& region);
	static void fillBackground(QPainter* painter, QWidget* widget, const QVector< QRectF >& fillRects);
	static void fillBackground(QPainter* painter, QWidget* canvas);

	static void drawBackgound(QPainter*, const QRectF&, const QWidget*);
	// Draw the widget background
	static void drawCanvasBackgound(QPainter* painter, QWidget* canvas);

	static void drawStyledBackground(QWidget* w, QPainter* painter);

	static QPixmap backingStore(QWidget*, const QSize&);
	static qreal devicePixelRatio(const QPaintDevice*);

	static qreal effectivePenWidth(const QPen&);

	static int horizontalAdvance(const QFontMetrics&, const QString&);
	static qreal horizontalAdvance(const QFontMetricsF&, const QString&);

	static int horizontalAdvance(const QFontMetrics&, QChar);
	static qreal horizontalAdvance(const QFontMetricsF&, QChar);

	static QFont scaledFont(const QFont&, const QPaintDevice* = nullptr);

	static QWidget* findBackgroundWidget(QWidget* w);

private:
	static bool m_polylineSplitting;
	static bool m_roundingAlignment;
};

//!  Wrapper for QPainter::drawPoint()
inline void QwtPainter::drawPoint(QPainter* painter, qreal x, qreal y)
{
	QwtPainter::drawPoint(painter, QPointF(x, y));
}

//! Wrapper for QPainter::drawPoints()
inline void QwtPainter::drawPoints(QPainter* painter, const QPolygon& polygon)
{
	drawPoints(painter, polygon.data(), polygon.size());
}

//! Wrapper for QPainter::drawPoints()
inline void QwtPainter::drawPoints(QPainter* painter, const QPolygonF& polygon)
{
	drawPoints(painter, polygon.data(), polygon.size());
}

//!  Wrapper for QPainter::drawLine()
inline void QwtPainter::drawLine(QPainter* painter, qreal x1, qreal y1, qreal x2, qreal y2)
{
	QwtPainter::drawLine(painter, QPointF(x1, y1), QPointF(x2, y2));
}

//!  Wrapper for QPainter::drawLine()
inline void QwtPainter::drawLine(QPainter* painter, const QLineF& line)
{
	QwtPainter::drawLine(painter, line.p1(), line.p2());
}

/*!
   @return True, when line splitting for the raster paint engine is enabled.
   @sa setPolylineSplitting()
 */
inline bool QwtPainter::polylineSplitting()
{
	return m_polylineSplitting;
}

/*!
   Check whether coordinates should be rounded, before they are painted
   to a paint engine that rounds to integer values. For other paint engines
   ( PDF, SVG ), this flag has no effect.

   @return True, when rounding is enabled
   @sa setRoundingAlignment(), isAligning()
 */
inline bool QwtPainter::roundingAlignment()
{
	return m_roundingAlignment;
}

/*!
   @return roundingAlignment() && isAligning(painter);
   @param painter Painter
 */
inline bool QwtPainter::roundingAlignment(const QPainter* painter)
{
	return m_roundingAlignment && isAligning(painter);
}

/*!
   @return pen.widthF() expanded to at least 1.0
   @param pen Pen
 */
inline qreal QwtPainter::effectivePenWidth(const QPen& pen)
{
	const qreal width = pen.widthF();
	return (width < 1.0) ? 1.0 : width;
}

/**
 * @brief Overflow-safe rounding of a floating-point coordinate to int
 *
 * Returns 0 for NaN or +/-Inf, clamps the coordinate to [-1.0e8, 1.0e8]
 * (safe for both 32-bit signed integers and QRasterPaintEngine 24.8
 * fixed-point coordinates), and rounds half away from zero without calling
 * unchecked qRound() on out-of-range values.
 *
 * @param value Coordinate value to round
 * @return Clamped and rounded integer coordinate
 */
inline int qwtSafeRound(double value)
{
	if (!std::isfinite(value))
		return 0;

	constexpr double maxCoord = 1.0e8;
	const double clamped      = (value > maxCoord) ? maxCoord : ((value < -maxCoord) ? -maxCoord : value);
	return static_cast< int >((clamped >= 0.0) ? std::floor(clamped + 0.5) : std::ceil(clamped - 0.5));
}

/**
 * @brief Overflow-safe rounding of a floating-point coordinate to double
 *
 * Returns 0.0 for NaN or +/-Inf, clamps the coordinate to [-1.0e8, 1.0e8],
 * and rounds half away from zero directly in double precision without
 * converting through int.
 *
 * @param value Coordinate value to round
 * @return Clamped and rounded double coordinate
 */
inline double qwtSafeRoundF(double value)
{
	if (!std::isfinite(value))
		return 0.0;

	constexpr double maxCoord = 1.0e8;
	const double clamped      = (value > maxCoord) ? maxCoord : ((value < -maxCoord) ? -maxCoord : value);
	return (clamped >= 0.0) ? std::floor(clamped + 0.5) : std::ceil(clamped - 0.5);
}

#endif

/*** End of inlined file: qwt_painter.h ***/


/*** Start of inlined file: qwt_text_engine.h ***/
#ifndef QWT_TEXT_ENGINE_H
#define QWT_TEXT_ENGINE_H

#include <qsize.h>

class QFont;
class QRectF;
class QString;
class QPainter;

/**
 * @brief Abstract base class for rendering text strings
 * @details A text engine is responsible for rendering texts for a
 *          specific text format. They are used by QwtText to render a text.
 * @sa QwtText::setTextEngine()
 */

class QWT_EXPORT QwtTextEngine
{
public:
	// Virtual destructor
	virtual ~QwtTextEngine();

	// Find the height for a given width
	virtual double heightForWidth(const QFont& font, int flags, const QString& text, double width) const = 0;

	// Return the size needed to render text
	virtual QSizeF textSize(const QFont& font, int flags, const QString& text) const = 0;

	// Test if a string can be rendered by this text engine
	virtual bool mightRender(const QString& text) const = 0;

	// Return margins around the texts
	virtual void
	textMargins(const QFont& font, const QString& text, double& left, double& right, double& top, double& bottom) const = 0;

	// Draw the text in a clipping rectangle
	virtual void draw(QPainter* painter, const QRectF& rect, int flags, const QString& text) const = 0;

protected:
	/// Protected constructor
	QwtTextEngine();

private:
	QwtTextEngine(const QwtTextEngine&)            = delete;
	QwtTextEngine& operator=(const QwtTextEngine&) = delete;
};

/**
 * @brief A text engine for plain texts
 * @details QwtPlainTextEngine renders texts using the basic Qt classes
 *          QPainter and QFontMetrics.
 * @sa QwtRichTextEngine
 */
class QWT_EXPORT QwtPlainTextEngine : public QwtTextEngine
{
public:
	// Constructor
	QwtPlainTextEngine();
	// Destructor
	~QwtPlainTextEngine() override;

	// Calculate height for a given width
	virtual double heightForWidth(const QFont& font, int flags, const QString& text, double width) const override;

	// Return the size needed to render text
	virtual QSizeF textSize(const QFont& font, int flags, const QString& text) const override;

	// Draw the text
	virtual void draw(QPainter*, const QRectF& rect, int flags, const QString& text) const override;

	// Test if a string can be rendered
	virtual bool mightRender(const QString&) const override;

	// Return text margins
	virtual void
	textMargins(const QFont&, const QString&, double& left, double& right, double& top, double& bottom) const override;

private:
	QWT_DECLARE_PRIVATE(QwtPlainTextEngine)
};

#ifndef QT_NO_RICHTEXT

/**
 * @brief A text engine for Qt rich texts
 * @details QwtRichTextEngine renders Qt rich texts using the classes
 *          of the Scribe framework of Qt.
 * @sa QwtPlainTextEngine
 */
class QWT_EXPORT QwtRichTextEngine : public QwtTextEngine
{
public:
	// Constructor
	QwtRichTextEngine();

	// Calculate height for a given width
	virtual double heightForWidth(const QFont& font, int flags, const QString& text, double width) const override;

	// Return the size needed to render text
	virtual QSizeF textSize(const QFont& font, int flags, const QString& text) const override;

	// Draw the text
	virtual void draw(QPainter*, const QRectF& rect, int flags, const QString& text) const override;

	// Test if a string can be rendered
	virtual bool mightRender(const QString&) const override;

	// Return text margins
	virtual void
	textMargins(const QFont&, const QString&, double& left, double& right, double& top, double& bottom) const override;

private:
	QString taggedText(const QString&, int flags) const;
};

#endif  // !QT_NO_RICHTEXT

#endif

/*** End of inlined file: qwt_text_engine.h ***/


/*** Start of inlined file: qwt_text.h ***/
#ifndef QWT_TEXT_H
#define QWT_TEXT_H

#include <qmetatype.h>

class QFont;
class QString;
class QColor;
class QPen;
class QBrush;
class QSizeF;
class QRectF;
class QPainter;
class QwtTextEngine;

/**
 * @brief A class representing a text
 *
 * A QwtText is a text including a set of attributes how to render it.
 *
 * - Format\n
 *  A text might include control sequences (f.e tags) describing
 *  how to render it. Each format (f.e MathML, TeX, Qt Rich Text)
 *  has its own set of control sequences, that can be handles by
 *  a special QwtTextEngine for this format.
 * - Background\n
 *  A text might have a background, defined by a QPen and QBrush
 *  to improve its visibility. The corners of the background might
 *  be rounded.
 * - Font\n
 *  A text might have an individual font.
 * - Color\n
 *  A text might have an individual color.
 * - Render Flags\n
 *  Flags from Qt::AlignmentFlag and Qt::TextFlag used like in
 *  QPainter::drawText().
 *
 * @sa QwtTextEngine, QwtTextLabel
 *
 */

class QWT_EXPORT QwtText
{
public:
	/**
	 * @brief Text format
	 *
	 * The text format defines the QwtTextEngine, that is used to render
	 * the text.
	 *
	 * @sa QwtTextEngine, setTextEngine()
	 *
	 */
	enum TextFormat
	{
		/**
		 * The text format is determined using QwtTextEngine::mightRender() for
		 * all available text engines in increasing order > PlainText.
		 * If none of the text engines can render the text is rendered
		 * like QwtText::PlainText.
		 */
		AutoText = 0,

		//! Draw the text as it is, using a QwtPlainTextEngine.
		PlainText,

		//! Use the Scribe framework (Qt Rich Text) to render the text.
		RichText,

		/**
		 * Use a MathML (http://en.wikipedia.org/wiki/MathML) render engine
		 * to display the text. In earlier versions of Qwt such an engine
		 * was included - since Qwt 6.2 it can be found here:
		 * https://github.com/uwerat/qwt-mml-dev
		 *
		 * To enable MathML support the following code needs to be added to the
		 * application:
		 *
		 * @code
		 * QwtText::setTextEngine( QwtText::MathMLText, new QwtMathMLTextEngine() );
		 * @endcode
		 */
		MathMLText,

		/**
		 * Use a TeX (http://en.wikipedia.org/wiki/TeX) render engine
		 * to display the text ( not implemented yet ).
		 */
		TeXText,

		/**
		 * The number of text formats can be extended using setTextEngine.
		 * Formats >= QwtText::OtherFormat are not used by Qwt.
		 */
		OtherFormat = 100
	};

	/**
	 * @brief Paint Attributes
	 *
	 * Font and color and background are optional attributes of a QwtText.
	 * The paint attributes hold the information, if they are set.
	 *
	 */
	enum PaintAttribute
	{
		//! The text has an individual font.
		PaintUsingTextFont = 0x01,

		//! The text has an individual color.
		PaintUsingTextColor = 0x02,

		//! The text has an individual background.
		PaintBackground = 0x04
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/**
	 * @brief Layout Attributes
	 * The layout attributes affects some aspects of the layout of the text.
	 *
	 */
	enum LayoutAttribute
	{
		/**
		 * Layout the text without its margins. This mode is useful if a
		 * text needs to be aligned accurately, like the tick labels of a scale.
		 * If QwtTextEngine::textMargins is not implemented for the format
		 * of the text, MinimumLayout has no effect.
		 */
		MinimumLayout = 0x01
	};

	Q_DECLARE_FLAGS(LayoutAttributes, LayoutAttribute)

	// Default constructor
	QwtText();
	// Constructor with text and format
	QwtText(const QString&, TextFormat textFormat = AutoText);
	// Copy constructor
	QwtText(const QwtText&);
	// Move constructor
	QwtText(QwtText&&) noexcept;

	// Destructor
	~QwtText();

	// Assignment operator
	QwtText& operator=(const QwtText&);
	// Move assignment
	QwtText& operator=(QwtText&&) noexcept;

	// Equality operator
	bool operator==(const QwtText&) const;
	// Inequality operator
	bool operator!=(const QwtText&) const;

	// Set text content and format
	void setText(const QString&, QwtText::TextFormat textFormat = AutoText);
	// Get text content
	QString text() const;

	// Check if text is null
	bool isNull() const;
	// Check if text is empty
	bool isEmpty() const;

	// Set font
	void setFont(const QFont&);
	// Get font
	QFont font() const;

	// Get used font (with fallback)
	QFont usedFont(const QFont&) const;

	// Get the current format
	TextFormat format() const;

	// Set render flags
	void setRenderFlags(int);
	// Get render flags
	int renderFlags() const;

	// Set text color
	void setColor(const QColor&);
	// Get text color
	QColor color() const;

	// Get used color (with fallback)
	QColor usedColor(const QColor&) const;

	// Set border radius
	void setBorderRadius(double);
	// Get border radius
	double borderRadius() const;

	// Set border pen
	void setBorderPen(const QPen&);
	// Get border pen
	QPen borderPen() const;

	// Set background brush
	void setBackgroundBrush(const QBrush&);
	// Get background brush
	QBrush backgroundBrush() const;

	// Set paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	// Test paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set layout attribute
	void setLayoutAttribute(LayoutAttribute, bool on = true);
	// Test layout attribute
	bool testLayoutAttribute(LayoutAttribute) const;

	// Get height for width
	double heightForWidth(double width) const;
	// Get height for width with font
	double heightForWidth(double width, const QFont&) const;

	// Get text size
	QSizeF textSize() const;
	// Get text size with font
	QSizeF textSize(const QFont&) const;

	// Draw text into rectangle
	void draw(QPainter* painter, const QRectF& rect) const;

	// Get text engine for text and format
	static const QwtTextEngine* textEngine(const QString& text, QwtText::TextFormat = AutoText);

	// Get text engine for format
	static const QwtTextEngine* textEngine(QwtText::TextFormat);
	// Set text engine for format
	static void setTextEngine(QwtText::TextFormat, QwtTextEngine*);

private:
	QWT_DECLARE_PRIVATE(QwtText)

	class LayoutCache;
	LayoutCache* m_layoutCache;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtText::PaintAttributes)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtText::LayoutAttributes)

Q_DECLARE_METATYPE(QwtText)

#endif

/*** End of inlined file: qwt_text.h ***/


/*** Start of inlined file: qwt_text_label.h ***/
#ifndef QWT_TEXT_LABEL_H
#define QWT_TEXT_LABEL_H


#include <qframe.h>

class QString;
class QPaintEvent;
class QPainter;

/**
 * @brief A Widget which displays a QwtText
 * @details QwtTextLabel displays a text label supporting rich text formatting
 *          and rotated text. The text can be aligned horizontally and vertically.
 * @sa QwtText
 */

class QWT_EXPORT QwtTextLabel : public QFrame
{
	Q_OBJECT

	Q_PROPERTY(int indent READ indent WRITE setIndent)
	Q_PROPERTY(int margin READ margin WRITE setMargin)
	Q_PROPERTY(QString plainText READ plainText WRITE setPlainText)

public:
	// Constructor with parent
	explicit QwtTextLabel(QWidget* parent = nullptr);
	// Constructor with text and parent
	explicit QwtTextLabel(const QwtText&, QWidget* parent = nullptr);
	// Destructor
	~QwtTextLabel() override;

	// Set the text as plain text
	void setPlainText(const QString&);
	// Return the text as plain text
	QString plainText() const;

public Q_SLOTS:
	// Set the text with auto format detection
	void setText(const QString&, QwtText::TextFormat textFormat = QwtText::AutoText);
	// Set the text
	virtual void setText(const QwtText&);

	// Clear the text
	void clear();

public:
	// Return the text
	const QwtText& text() const;

	// Return the indent
	int indent() const;
	// Set the indent
	void setIndent(int);

	// Return the margin
	int margin() const;
	// Set the margin
	void setMargin(int);

	// Return the size hint
	virtual QSize sizeHint() const override;
	// Return the minimum size hint
	virtual QSize minimumSizeHint() const override;
	// Return the height for a given width
	virtual int heightForWidth(int) const override;

	// Return the rectangle for the text
	QRect textRect() const;

	// Draw the text
	virtual void drawText(QPainter*, const QRectF&);

protected:
	/// Paint event handler
	virtual void paintEvent(QPaintEvent*) override;
	/// Draw the contents
	virtual void drawContents(QPainter*);

private:
	/// Initialize the label
	void init();
	/// Return the default indent
	int defaultIndent() const;

	QWT_DECLARE_PRIVATE(QwtTextLabel)
};

#endif

/*** End of inlined file: qwt_text_label.h ***/


/*** Start of inlined file: qwt_widget_overlay.h ***/
#ifndef QWT_WIDGET_OVERLAY_H
#define QWT_WIDGET_OVERLAY_H

#include <qwidget.h>

class QPainter;
class QRegion;

/**
 * @brief An overlay for a widget
 *
 * The main use case of an widget overlay is to avoid
 * heavy repaint operation of the widget below.
 *
 * F.e. in combination with the plot canvas an overlay
 * avoid replots as the content of the canvas can be restored from
 * its backing store.
 *
 * QwtWidgetOverlay is an abstract base class. Deriving classes are
 * supposed to reimplement the following methods:
 *
 * - drawOverlay()
 * - maskHint()
 *
 * Internally QwtPlotPicker uses overlays for displaying
 * the rubber band and the tracker text.
 *
 * @sa QwtPlotCanvas::BackingStore
 *
 */
class QWT_EXPORT QwtWidgetOverlay : public QWidget
{
	Q_OBJECT
public:
	/**
	 * @brief Mask mode
	 *
	 * When using masks the widget below gets paint events for
	 * the masked regions of the overlay only. Otherwise
	 * Qt triggers full repaints. On less powerful hardware
	 * ( f.e embedded systems ) - or when using the raster paint
	 * engine on a remote desktop - bit blitting is a noticeable
	 * operation, that needs to be avoided.
	 *
	 * If and how to mask depends on how expensive the calculation
	 * of the mask is and how many pixels can be excluded by the mask.
	 *
	 * The default setting is MaskHint.
	 *
	 * @sa setMaskMode(), maskMode()
	 *
	 */
	enum MaskMode
	{
		/**
		 * @brief Don't use a mask.
		 *
		 */
		NoMask,

		/*!
		   @brief Use maskHint() as mask

		   For many situations a fast approximation is good enough
		   and it is not necessary to build a more detailed mask
		   ( f.e the bounding rectangle of a text ).
		   *
		 */
		MaskHint,

		/*!
		   @brief Calculate a mask by checking the alpha values

		   Sometimes it is not possible to give a fast approximation
		   and the mask needs to be calculated by drawing the overlay
		   and testing the result.

		   When a valid maskHint() is available
		   only pixels inside this approximation are checked.
		   *
		 */
		AlphaMask
	};

	/*!
	   @brief Render mode

	   For calculating the alpha mask the overlay has already
	   been painted to a temporary QImage. Instead of rendering
	   the overlay twice this buffer can be copied for drawing
	   the overlay.

	   On graphic systems using the raster paint engine ( QWS, Windows )
	   it means usually copying some memory only. On X11 it results in an
	   expensive operation building a pixmap and for simple overlays
	   it might not be recommended.

	   @note The render mode has no effect, when maskMode() != AlphaMask.
	   *
	 */
	enum RenderMode
	{
		/**
		 * @brief Copy the buffer, when using the raster paint engine.
		 *
		 */
		AutoRenderMode,

		/**
		 * @brief Always copy the buffer
		 *
		 */
		CopyAlphaMask,

		/**
		 * @brief Never copy the buffer
		 *
		 */
		DrawOverlay
	};

	// Constructor with parent widget
	explicit QwtWidgetOverlay(QWidget*);
	// Destructor
	~QwtWidgetOverlay() override;

	// Set the mask mode for the overlay
	void setMaskMode(MaskMode);
	// Get the current mask mode
	MaskMode maskMode() const;

	// Set the render mode for the overlay
	void setRenderMode(RenderMode);
	// Get the current render mode
	RenderMode renderMode() const;

	// Event filter for parent widget resize events
	virtual bool eventFilter(QObject*, QEvent*) override;

public Q_SLOTS:
	/**
	 * @brief Recalculate the mask and repaint the overlay
	 *
	 */
	void updateOverlay();

protected:
	virtual void paintEvent(QPaintEvent*) override;
	virtual void resizeEvent(QResizeEvent*) override;

	virtual QRegion maskHint() const;

	/*!
	   Draw the widget overlay
	   @param painter Painter
	   *
	 */
	virtual void drawOverlay(QPainter* painter) const = 0;

private:
	void updateMask();
	void draw(QPainter*) const;

private:
	QWT_DECLARE_PRIVATE(QwtWidgetOverlay)
};

#endif

/*** End of inlined file: qwt_widget_overlay.h ***/


/*** Start of inlined file: qwt_legend_data.h ***/
#ifndef QWT_LEGEND_DATA_H
#define QWT_LEGEND_DATA_H


#include <qvariant.h>
#include <qmap.h>

class QwtText;
class QwtGraphic;

/**
 * @brief Attributes of an entry on a legend
 * @details QwtLegendData is an abstract container (like QAbstractModel)
 *          to exchange attributes that are only known between the plot item and the legend.
 *          By overloading QwtPlotItem::legendData() any other set of attributes
 *          could be used that can be handled by a modified (or completely different)
 *          implementation of a legend.
 * @sa QwtLegend, QwtPlotLegendItem
 * @note The stockchart example implements a legend as a tree with checkable items
 */
class QWT_EXPORT QwtLegendData
{
public:
	/**
	 * @brief Mode defining how a legend entry interacts
	 */
	enum Mode
	{
		/**
		 * @brief The legend item is not interactive, like a label
		 */
		ReadOnly,

		/**
		 * @brief The legend item is clickable, like a push button
		 */
		Clickable,

		/**
		 * @brief The legend item is checkable, like a checkable button
		 */
		Checkable
	};

	/**
	 * @brief Identifier how to interpret a QVariant
	 */
	enum Role
	{
		/**
		 * @brief The value is a Mode
		 */
		ModeRole,

		/**
		 * @brief The value is a title
		 */
		TitleRole,

		/**
		 * @brief The value is an icon
		 */
		IconRole,

		/**
		 * @brief Values < UserRole are reserved for internal use
		 */
		UserRole = 32
	};

	// Constructor
	QwtLegendData();
	// Copy constructor
	QwtLegendData(const QwtLegendData&);
	// Move constructor
	QwtLegendData(QwtLegendData&&) noexcept = default;
	// Destructor
	~QwtLegendData();
	// Copy assignment
	QwtLegendData& operator=(const QwtLegendData&);
	// Move assignment
	QwtLegendData& operator=(QwtLegendData&&) noexcept = default;

	// Set all values
	void setValues(const QMap< int, QVariant >&);
	// Return all values
	const QMap< int, QVariant >& values() const;

	// Set a value for a specific role
	void setValue(int role, const QVariant&);
	// Return the value for a specific role
	QVariant value(int role) const;

	// Check if a value exists for a specific role
	bool hasRole(int role) const;
	// Check if the legend data is valid
	bool isValid() const;

	// Return the icon
	QwtGraphic icon() const;
	// Return the title
	QwtText title() const;
	// Return the mode
	Mode mode() const;

private:
	QMap< int, QVariant > m_map;
};

#endif

/*** End of inlined file: qwt_legend_data.h ***/


/*** Start of inlined file: qwt_legend_label.h ***/
#ifndef QWT_LEGEND_LABEL_H
#define QWT_LEGEND_LABEL_H


class QwtText;

/**
 * @brief A widget representing an item on a QwtLegend
 * @details QwtLegendLabel is used to display legend items in a QwtLegend.
 *          It can show an icon and a text label, and supports different
 *          interaction modes (ReadOnly, Clickable, Checkable).
 * @sa QwtLegend, QwtLegendData
 */
class QWT_EXPORT QwtLegendLabel : public QwtTextLabel
{
	Q_OBJECT
public:
	// Constructor for QwtLegendLabel
	explicit QwtLegendLabel(QWidget* parent = nullptr);

	// Destructor for QwtLegendLabel
	~QwtLegendLabel() override;

	// Set the legend data
	void setData(const QwtLegendData&);

	// Return the legend data
	const QwtLegendData& data() const;

	// Set the item mode
	void setItemMode(QwtLegendData::Mode);

	// Return the item mode
	QwtLegendData::Mode itemMode() const;

	// Set the spacing between icon and text
	void setSpacing(int spacing);

	// Return the spacing
	int spacing() const;

	// Set the text label
	virtual void setText(const QwtText&) override;

	// Set the icon
	void setIcon(const QPixmap&);

	// Return the icon
	QPixmap icon() const;

	// Return the size hint
	virtual QSize sizeHint() const override;

	// Return whether the item is checked
	bool isChecked() const;

public Q_SLOTS:
	// Set whether the item is checked
	void setChecked(bool on);

Q_SIGNALS:
	/**
	 * @brief Signal emitted when the legend item has been clicked
	 */
	void clicked();

	/**
	 * @brief Signal emitted when the legend item has been pressed
	 */
	void pressed();

	/**
	 * @brief Signal emitted when the legend item has been released
	 */
	void released();

	/**
	 * @brief Signal emitted when the legend item has been toggled
	 * @param on True if checked, false otherwise
	 */
	void checked(bool);

protected:
	/// Set whether the button is down (English only)
	void setDown(bool);

	/// Return whether the button is down (English only)
	bool isDown() const;

	/// Handle paint events (English only)
	virtual void paintEvent(QPaintEvent*) override;

	/// Handle mouse press events (English only)
	virtual void mousePressEvent(QMouseEvent*) override;

	/// Handle mouse release events (English only)
	virtual void mouseReleaseEvent(QMouseEvent*) override;

	/// Handle key press events (English only)
	virtual void keyPressEvent(QKeyEvent*) override;

	/// Handle key release events (English only)
	virtual void keyReleaseEvent(QKeyEvent*) override;

private:
	QWT_DECLARE_PRIVATE(QwtLegendLabel)
};

#endif

/*** End of inlined file: qwt_legend_label.h ***/


/*** Start of inlined file: qwt_legend.h ***/
#ifndef QWT_LEGEND_H
#define QWT_LEGEND_H


/*** Start of inlined file: qwt_abstract_legend.h ***/
#ifndef QWT_ABSTRACT_LEGEND_H
#define QWT_ABSTRACT_LEGEND_H
#include <QFrame>
#include <QVariant>
#include <QList>

/**
 * @brief Abstract base class for legend widgets
 * @details Legends that need to be under control of the QwtPlot layout system
 *          need to be derived from QwtAbstractLegend.
 * @note Other type of legends can be implemented by connecting to
 *       the QwtPlot::legendDataChanged() signal. But as these legends
 *       are unknown to the plot layout system the layout code
 *       (on screen and for QwtPlotRenderer) need to be organized
 *       in application code.
 * @sa QwtLegend
 */
class QWT_EXPORT QwtAbstractLegend : public QFrame
{
	Q_OBJECT

public:
	// Constructor for QwtAbstractLegend
	explicit QwtAbstractLegend(QWidget* parent = nullptr);

	// Destructor for QwtAbstractLegend
	~QwtAbstractLegend() override;

	// Render the legend into a given rectangle
	virtual void renderLegend(QPainter* painter, const QRectF& rect, bool fillBackground) const = 0;

	// Return true when no plot item is inserted
	virtual bool isEmpty() const = 0;

	// Return scroll extent
	virtual int scrollExtent(Qt::Orientation) const;

public Q_SLOTS:

	// Update the entries for a plot item
	virtual void updateLegend(const QVariant& itemInfo, const QList< QwtLegendData >& data) = 0;
};

#endif

/*** End of inlined file: qwt_abstract_legend.h ***/


#include <qvariant.h>

class QScrollBar;

/**
 * @brief The legend widget
 * @details The QwtLegend widget is a tabular arrangement of legend items. Legend
 *          items might be any type of widget, but in general they will be
 *          a QwtLegendLabel.
 * @sa QwtLegendLabel, QwtPlotItem, QwtPlot
 */

class QWT_EXPORT QwtLegend : public QwtAbstractLegend
{
	Q_OBJECT

public:
	// Constructor for QwtLegend
	explicit QwtLegend(QWidget* parent = nullptr);
	// Destructor
	~QwtLegend() override;

	// Set the maximum number of columns
	void setMaxColumns(uint numColums);
	// Return the maximum number of columns
	uint maxColumns() const;

	// Set the default mode for legend items
	void setDefaultItemMode(QwtLegendData::Mode);
	// Return the default mode for legend items
	QwtLegendData::Mode defaultItemMode() const;

	// Return the contents widget
	QWidget* contentsWidget();
	// Return the contents widget (const version)
	const QWidget* contentsWidget() const;

	// Return the legend widget for a specific item
	QWidget* legendWidget(const QVariant&) const;
	// Return all legend widgets for a specific item
	QList< QWidget* > legendWidgets(const QVariant&) const;

	// Return the item info for a specific widget
	QVariant itemInfo(const QWidget*) const;

	// Event filter for event handling
	virtual bool eventFilter(QObject*, QEvent*) override;

	// Return the size hint
	virtual QSize sizeHint() const override;
	// Return the height for a given width
	virtual int heightForWidth(int w) const override;

	// Return the horizontal scroll bar
	QScrollBar* horizontalScrollBar() const;
	// Return the vertical scroll bar
	QScrollBar* verticalScrollBar() const;

	// Render the legend to a painter
	virtual void renderLegend(QPainter*, const QRectF&, bool fillBackground) const override;

	// Render a single legend item
	virtual void renderItem(QPainter*, const QWidget*, const QRectF&, bool fillBackground) const;

	// Check if the legend is empty
	virtual bool isEmpty() const override;
	// Return the scroll extent for a specific orientation
	virtual int scrollExtent(Qt::Orientation) const override;

Q_SIGNALS:
	/**
	 * @brief Signal emitted when the user clicks on a legend label in Clickable mode
	 * @param itemInfo Info for the item of the selected legend item
	 * @param index Index of the legend label in the list of widgets associated with the plot item
	 * @note Clicks are disabled as default
	 * @sa setDefaultItemMode(), defaultItemMode(), QwtPlot::itemToInfo()
	 */
	void clicked(const QVariant& itemInfo, int index);

	/**
	 * @brief Signal emitted when the user clicks on a legend label in Checkable mode
	 * @param itemInfo Info for the item of the selected legend label
	 * @param on True when the legend label is checked
	 * @param index Index of the legend label in the list of widgets associated with the plot item
	 * @note Clicks are disabled as default
	 * @sa setDefaultItemMode(), defaultItemMode(), QwtPlot::itemToInfo()
	 */
	void checked(const QVariant& itemInfo, bool on, int index);

public Q_SLOTS:
	virtual void updateLegend(const QVariant&, const QList< QwtLegendData >&) override;

protected Q_SLOTS:
	void itemClicked();
	void itemChecked(bool);

protected:
	virtual QWidget* createWidget(const QwtLegendData&) const;
	virtual void updateWidget(QWidget*, const QwtLegendData&);

private:
	void updateTabOrder();

	QWT_DECLARE_PRIVATE(QwtLegend)
};

#endif

/*** End of inlined file: qwt_legend.h ***/


/*** Start of inlined file: qwt_arrow_button.h ***/
#ifndef QWT_ARROW_BUTTON_H
#define QWT_ARROW_BUTTON_H

#include <qpushbutton.h>

/**
 *   @brief Arrow Button
 *   @details A push button with one or more filled triangles on its front.
 *            An Arrow button can have 1 to 3 arrows in a row, pointing
 *            up, down, left or right.
 */
class QWT_EXPORT QwtArrowButton : public QPushButton
{
public:
	// Constructs an arrow button with specified number of arrows and arrow type
	explicit QwtArrowButton(int num, Qt::ArrowType, QWidget* parent = nullptr);
	// Destructor
	~QwtArrowButton() override;

	// Returns the direction of the arrows
	Qt::ArrowType arrowType() const;
	// Returns the number of arrows
	int num() const;

	// Returns a size hint for the button
	virtual QSize sizeHint() const override;
	// Returns a minimum size hint for the button
	virtual QSize minimumSizeHint() const override;

protected:
	virtual void paintEvent(QPaintEvent*) override;
	virtual void keyPressEvent(QKeyEvent*) override;

	virtual void drawButtonLabel(QPainter*);
	virtual void drawArrow(QPainter*, const QRect&, Qt::ArrowType) const;
	virtual QRect labelRect() const;
	virtual QSize arrowSize(Qt::ArrowType, const QSize& boundingSize) const;

private:
	QWT_DECLARE_PRIVATE(QwtArrowButton)
};

#endif

/*** End of inlined file: qwt_arrow_button.h ***/


/*** Start of inlined file: qwt_compass_rose.h ***/
#ifndef QWT_COMPASS_ROSE_H
#define QWT_COMPASS_ROSE_H

#include <qpalette.h>

class QPainter;

/**
 *   @brief Abstract base class for a compass rose
 *   @details QwtCompassRose is the abstract base class that defines the interface
 *            for drawing compass roses in QwtCompass.
 */
class QWT_EXPORT QwtCompassRose
{
public:
	// Constructor
	QwtCompassRose();
	// Destructor
	virtual ~QwtCompassRose();

	// Sets the palette for the rose
	virtual void setPalette(const QPalette&);
	// Returns the palette of the rose
	const QPalette& palette() const;

	/**
	 *   @brief Draw the rose
	 *   @param[in] painter Painter
	 *   @param[in] center Center point
	 *   @param[in] radius Radius of the rose
	 *   @param[in] north Position pointing north
	 *   @param[in] colorGroup Color group
	 */
	virtual void draw(QPainter* painter,
					  const QPointF& center,
					  double radius,
					  double north,
					  QPalette::ColorGroup colorGroup = QPalette::Active) const = 0;

private:
	QwtCompassRose(const QwtCompassRose&)            = delete;
	QwtCompassRose& operator=(const QwtCompassRose&) = delete;

	QPalette m_palette;
};

/**
 *   @brief A simple rose for QwtCompass
 *   @details QwtSimpleCompassRose provides a simple compass rose implementation
 *            with configurable thorn count and levels.
 */
class QWT_EXPORT QwtSimpleCompassRose : public QwtCompassRose
{
public:
	// Constructs a simple compass rose with specified number of thorns and levels
	QwtSimpleCompassRose(int numThorns = 8, int numThornLevels = -1);
	// Destructor
	~QwtSimpleCompassRose() override;

	// Sets the width of the rose heads (range: 0.03 to 0.4)
	void setWidth(double);
	// Returns the width of the rose heads
	double width() const;

	// Sets the number of thorns on one level (aligned to multiple of 4, minimum 4)
	void setNumThorns(int);
	// Returns the number of thorns
	int numThorns() const;

	// Sets the number of thorn levels
	void setNumThornLevels(int);
	// Returns the number of thorn levels
	int numThornLevels() const;

	// Sets the shrink factor for thorns with each level (default: 0.9)
	void setShrinkFactor(double factor);
	// Returns the shrink factor for thorns
	double shrinkFactor() const;

	// Set flat style
	void setFlatStyle(bool);
	// Return flat style
	bool flatStyle() const;

	// Draw the rose (override from base class)
	virtual void
	draw(QPainter*, const QPointF& center, double radius, double north, QPalette::ColorGroup = QPalette::Active) const override;

	// Static helper to draw a rose with specified parameters
	static void drawRose(QPainter*,
						 const QPalette&,
						 const QPointF& center,
						 double radius,
						 double north,
						 double width,
						 int numThorns,
						 int numThornLevels,
						 double shrinkFactor,
						 bool flatStyle = true);

private:
	QWT_DECLARE_PRIVATE(QwtSimpleCompassRose)
};

#endif

/*** End of inlined file: qwt_compass_rose.h ***/


/*** Start of inlined file: qwt_counter.h ***/
#ifndef QWT_COUNTER_H
#define QWT_COUNTER_H

#include <qwidget.h>

/**
 * @brief The Counter Widget
 * @details A Counter consists of a label displaying a number and
 *          one or more (up to three) push buttons on each side
 *          of the label which can be used to increment or decrement
 *          the counter's value.
 *          A counter has a range from a minimum value to a maximum value
 *          and a step size. When the wrapping property is set
 *          the counter is circular.
 *          The number of steps by which a button increments or decrements the value
 *          can be specified using setIncSteps(). The number of buttons can be
 *          changed with setNumButtons().
 *          Example:
 *          @code
 *          #include <qwt_counter.h>
 *          QwtCounter *counter = new QwtCounter(parent);
 *          counter->setRange(0.0, 100.0);                  // From 0.0 to 100
 *          counter->setSingleStep( 1.0 );                  // Step size 1.0
 *          counter->setNumButtons(2);                      // Two buttons each side
 *          counter->setIncSteps(QwtCounter::Button1, 1);   // Button 1 increments 1 step
 *          counter->setIncSteps(QwtCounter::Button2, 20);  // Button 2 increments 20 steps
 *          connect(counter, SIGNAL(valueChanged(double)), myClass, SLOT(newValue(double)));
 *          @endcode
 */

class QWT_EXPORT QwtCounter : public QWidget
{
	Q_OBJECT

	Q_PROPERTY(double value READ value WRITE setValue NOTIFY valueChanged USER true)
	Q_PROPERTY(double minimum READ minimum WRITE setMinimum)
	Q_PROPERTY(double maximum READ maximum WRITE setMaximum)
	Q_PROPERTY(double singleStep READ singleStep WRITE setSingleStep)

	Q_PROPERTY(int numButtons READ numButtons WRITE setNumButtons)
	Q_PROPERTY(int stepButton1 READ stepButton1 WRITE setStepButton1)
	Q_PROPERTY(int stepButton2 READ stepButton2 WRITE setStepButton2)
	Q_PROPERTY(int stepButton3 READ stepButton3 WRITE setStepButton3)

	Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)
	Q_PROPERTY(bool wrapping READ wrapping WRITE setWrapping)

public:
	/**
	 * @brief Button index
	 */
	enum Button
	{
		/// Button intended for minor steps
		Button1,

		/// Button intended for medium steps
		Button2,

		/// Button intended for large steps
		Button3,

		/// Number of buttons
		ButtonCnt
	};

	/// Constructor
	explicit QwtCounter(QWidget* parent = nullptr);
	/// Destructor
	~QwtCounter() override;

	/// Set the counter to be in valid/invalid state
	void setValid(bool);
	/// Return true if the value is valid
	bool isValid() const;

	/// Enable or disable wrapping
	void setWrapping(bool);
	/// Return true if wrapping is enabled
	bool wrapping() const;

	/// Return true if the counter is read only
	bool isReadOnly() const;
	/// Set the counter to read only mode
	void setReadOnly(bool);

	/// Set the number of buttons on each side
	void setNumButtons(int);
	/// Return the number of buttons
	int numButtons() const;

	/// Set the number of increment steps for a button
	void setIncSteps(QwtCounter::Button, int numSteps);
	/// Return the number of increment steps for a button
	int incSteps(QwtCounter::Button) const;

	/// Return a size hint
	virtual QSize sizeHint() const override;

	/// Return the single step size
	double singleStep() const;
	/// Set the single step size
	void setSingleStep(double stepSize);

	/// Set the range of the counter
	void setRange(double min, double max);

	/// Return the minimum value
	double minimum() const;
	/// Set the minimum value
	void setMinimum(double);

	/// Return the maximum value
	double maximum() const;
	/// Set the maximum value
	void setMaximum(double);

	/// Set the number of increment steps for button 1
	void setStepButton1(int nSteps);
	/// Return the number of increment steps for button 1
	int stepButton1() const;

	/// Set the number of increment steps for button 2
	void setStepButton2(int nSteps);
	/// Return the number of increment steps for button 2
	int stepButton2() const;

	/// Set the number of increment steps for button 3
	void setStepButton3(int nSteps);
	/// Return the number of increment steps for button 3
	int stepButton3() const;

	/// Return the current value
	double value() const;

public Q_SLOTS:
	void setValue(double);

Q_SIGNALS:
	/**
	 * @brief Signal emitted when a button has been released
	 * @param value The new value
	 */
	void buttonReleased(double value);

	/**
	 * @brief Signal emitted when the counter's value has changed
	 * @param value The new value
	 */
	void valueChanged(double value);

protected:
	virtual bool event(QEvent*) override;
	virtual void wheelEvent(QWheelEvent*) override;
	virtual void keyPressEvent(QKeyEvent*) override;

private Q_SLOTS:
	void btnReleased();
	void btnClicked();
	void textChanged();

private:
	void incrementValue(int numSteps);
	void initCounter();
	void updateButtons();
	void showNumber(double);

	QWT_DECLARE_PRIVATE(QwtCounter)
};

#endif

/*** End of inlined file: qwt_counter.h ***/


/*** Start of inlined file: qwt_polar_fitter.h ***/
#ifndef QWT_POLAR_FITTER_H
#define QWT_POLAR_FITTER_H


/**
 * @brief A simple curve fitter for polar points
 * @details QwtPolarFitter adds equidistant points between 2 curve points,
 *          so that the connection gets rounded according to the nature of
 *          a polar plot.
 *
 * @sa QwtPolarCurve::setCurveFitter()
 */
class QWT_EXPORT QwtPolarFitter : public QwtCurveFitter
{
public:
	/// Constructor
	QwtPolarFitter(int stepCount = 5);
	/// Destructor
	~QwtPolarFitter() override;

	/// Set the step count
	void setStepCount(int size);
	/// Get the step count
	int stepCount() const;

	/// Fit a curve
	virtual QPolygonF fitCurve(const QPolygonF&) const override;
	/// Fit a curve path
	virtual QPainterPath fitCurvePath(const QPolygonF&) const override;

private:
	QWT_DECLARE_PRIVATE(QwtPolarFitter)
};

#endif

/*** End of inlined file: qwt_polar_fitter.h ***/


/*** Start of inlined file: qwt_sampling_thread.h ***/
#ifndef QWT_SAMPLING_THREAD_H
#define QWT_SAMPLING_THREAD_H

#include <qthread.h>

/**
 * @brief A thread collecting samples at regular intervals.
 *
 * Continuous signals are converted into a discrete signal by
 * collecting samples at regular intervals. A discrete signal
 * can be displayed by a QwtPlotSeriesItem on a QwtPlot widget.
 *
 * QwtSamplingThread starts a thread calling periodically sample(),
 * to collect and store ( or emit ) a single sample.
 *
 * @sa QwtPlotCurve, QwtPlotSeriesItem
 *
 */
class QWT_EXPORT QwtSamplingThread : public QThread
{
	Q_OBJECT

public:
	// Destructor
	~QwtSamplingThread() override;

	// Get the interval in seconds
	double interval() const;
	// Get the elapsed time since the thread was started in seconds
	double elapsed() const;

public Q_SLOTS:
	// Set the interval in seconds
	void setInterval(double interval);
	// Stop the thread
	void stop();

protected:
	/// Constructor
	explicit QwtSamplingThread(QObject* parent = nullptr);

	/// Run the thread
	virtual void run() override;

	/**
	 * @brief Collect a sample
	 *
	 * @param elapsed Time since the thread was started in seconds
	 * @note Due to a bug in previous version elapsed was passed as
	 *       seconds instead of miliseconds. To avoid breaking existing
	 *       code we stay with seconds for now.
	 *
	 */
	virtual void sample(double elapsed) = 0;

private:
	QWT_DECLARE_PRIVATE(QwtSamplingThread)
};

#endif

/*** End of inlined file: qwt_sampling_thread.h ***/


/*** Start of inlined file: qwt_scale_draw.h ***/
#ifndef QWT_SCALE_DRAW_H
#define QWT_SCALE_DRAW_H


/*** Start of inlined file: qwt_abstract_scale_draw.h ***/
#ifndef QWT_ABSTRACT_SCALE_DRAW_H
#define QWT_ABSTRACT_SCALE_DRAW_H


class QwtText;
class QPalette;
class QPainter;
class QFont;
class QwtTransform;
class QwtScaleMap;
class QString;

/**
 * @brief An abstract base class for drawing scales
 * @details QwtAbstractScaleDraw can be used to draw linear or logarithmic scales.
 *          After a scale division has been specified as a QwtScaleDiv object
 *          using setScaleDiv(), the scale can be drawn with the draw() member.
 */
class QWT_EXPORT QwtAbstractScaleDraw
{
public:
	/**
	 * @brief Components of a scale
	 * @sa enableComponent(), hasComponent
	 */
	enum ScaleComponent
	{
		//! Backbone = the line where the ticks are located
		Backbone = 0x01,

		//! Ticks
		Ticks = 0x02,

		//! Labels
		Labels = 0x04
	};

	Q_DECLARE_FLAGS(ScaleComponents, ScaleComponent)

	QwtAbstractScaleDraw();
	virtual ~QwtAbstractScaleDraw();

	void setScaleDiv(const QwtScaleDiv&);
	const QwtScaleDiv& scaleDiv() const;

	void setTransformation(QwtTransform*);
	const QwtScaleMap& scaleMap() const;
	QwtScaleMap& scaleMap();

	void enableComponent(ScaleComponent, bool enable = true);
	bool hasComponent(ScaleComponent) const;

	void setTickLength(QwtScaleDiv::TickType, double length);
	double tickLength(QwtScaleDiv::TickType) const;
	double maxTickLength() const;

	void setSpacing(double);
	double spacing() const;

	void setPenWidthF(qreal width);
	qreal penWidthF() const;

	// Set whether the scale draw is selected
	void setSelected(bool on);
	// Check if the scale draw is selected
	bool isSelected() const;

	// Set the pen width adjustment after selection
	void setSelectedPenWidthOffset(qreal offset = 1);
	qreal selectedPenWidthOffset() const;

	virtual void draw(QPainter*, const QPalette&) const;

	virtual QwtText label(double) const;

	/// Set a prefix prepended to the label at the scale lower bound
	void setPrefix(const QString& prefix);
	/// @return the label prefix
	QString prefix() const;

	/// Set a suffix appended to the label at the scale lower bound
	void setSuffix(const QString& suffix);
	/// @return the label suffix
	QString suffix() const;

	// Calculate the extent (distance from baseline to outermost pixel)
	virtual double extent(const QFont& font) const = 0;

	void setMinimumExtent(double);
	double minimumExtent() const;

	void invalidateCache();

protected:
	// Draw a tick
	virtual void drawTick(QPainter* painter, double value, double len) const = 0;

	// Draws the baseline of the scale
	virtual void drawBackbone(QPainter* painter) const = 0;

	// Draws the label for a major scale tick
	virtual void drawLabel(QPainter* painter, double value) const = 0;

	const QwtText& tickLabel(const QFont&, double value) const;

	// Add the prefix and suffix to the label at the scale lower bound
	QwtText decorateLabel(double value, const QwtText& label) const;

	// Pen width including the offset of the selected state
	qreal effectivePenWidthF() const;

private:
	QwtAbstractScaleDraw(const QwtAbstractScaleDraw&)            = delete;
	QwtAbstractScaleDraw& operator=(const QwtAbstractScaleDraw&) = delete;

	QWT_DECLARE_PRIVATE(QwtAbstractScaleDraw)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtAbstractScaleDraw::ScaleComponents)

#endif

/*** End of inlined file: qwt_abstract_scale_draw.h ***/


#include <qpoint.h>

class QTransform;
class QSizeF;
class QRectF;
class QRect;

/**
 * @brief A class for drawing scales
 * @details QwtScaleDraw can be used to draw linear or logarithmic scales.
 *          A scale has a position, an alignment and a length, which can be specified.
 *          The labels can be rotated and aligned to the ticks using setLabelRotation()
 *          and setLabelAlignment().
 *
 *          After a scale division has been specified as a QwtScaleDiv object
 *          using QwtAbstractScaleDraw::setScaleDiv(const QwtScaleDiv &s),
 *          the scale can be drawn with the QwtAbstractScaleDraw::draw() member.
 */
class QWT_EXPORT QwtScaleDraw : public QwtAbstractScaleDraw
{
public:
	/**
	 * @brief Alignment of the scale draw
	 * @sa setAlignment(), alignment()
	 */
	enum Alignment
	{
		/// The scale is below
		BottomScale,

		/// The scale is above
		TopScale,

		/// The scale is left
		LeftScale,

		/// The scale is right
		RightScale
	};

	QwtScaleDraw();
	~QwtScaleDraw() override;

	/**
	 * @brief Corner miter flags
	 * @details When a miter flag is set, the backbone is extended beyond the
	 *          corresponding end of the scale into a corner shared with a
	 *          perpendicular scale, so that both backbones intersect instead
	 *          of ending in a diagonal step. The extension reaches the far
	 *          edge of the perpendicular backbone band closest to the canvas
	 *          when a target has been set with setCornerTargets(), so that
	 *          the whole corner square is covered for any pen width;
	 *          otherwise it falls back to one pixel beyond the end of the
	 *          scale. For vertical scales AtStart/AtEnd refer to the
	 *          top/bottom end, for horizontal scales to the left/right end.
	 * @sa setCornerMiter(), cornerMiter(), setCornerTargets()
	 */
	enum CornerMiterFlag
	{
		/// Do not extend the backbone
		NoMiter = 0x0,

		/// Extend the backbone beyond the start of the scale
		MiterAtStart = 0x1,

		/// Extend the backbone beyond the end of the scale
		MiterAtEnd = 0x2
	};

	Q_DECLARE_FLAGS(CornerMiter, CornerMiterFlag)

	/// Set the corner miter flags
	void setCornerMiter(CornerMiter miter);
	/// @return the corner miter flags
	CornerMiter cornerMiter() const;

	/**
	 * @brief Corner miter target positions in device coordinates
	 * @details Per scale end the target is the device coordinate ( a row for
	 *          vertical scales, a column for horizontal scales ) of the near
	 *          edge of the perpendicular backbone band: the band closest to
	 *          the canvas, where a border tick sits. Bands stacked farther
	 *          out ( parasite axes ) are not crossed. qQNaN() keeps the
	 *          historical fallback of one pixel beyond the end of the scale.
	 *
	 *          The backbone miter reaches width - 1 device pixels beyond the
	 *          target - the far edge of the perpendicular band - so that the
	 *          corner square closes for pen widths above one, while border
	 *          ticks snap to the target itself.
	 * @sa setCornerTargets(), cornerTargets()
	 */
	struct CornerTargets
	{
		/// Target at the start of the scale
		qreal start = qQNaN();
		/// Target at the end of the scale
		qreal end = qQNaN();

		/// Device pen width of the perpendicular band at the start
		qreal startWidth = 1.0;
		/// Device pen width of the perpendicular band at the end
		qreal endWidth = 1.0;
	};

	/// Set the corner miter target positions (device coordinates)
	void setCornerTargets(const CornerTargets& targets);
	/// @return the corner miter target positions
	CornerTargets cornerTargets() const;

	/// Get the border distance hint
	void getBorderDistHint(const QFont&, int& start, int& end) const;
	/// Get the minimum label distance
	int minLabelDist(const QFont&) const;

	/// Get the minimum length
	int minLength(const QFont&) const;
	virtual double extent(const QFont&) const override;

	void move(double x, double y);
	void move(const QPointF&);
	void setLength(double length);

	/// @return the alignment
	Alignment alignment() const;
	/// Set the alignment
	void setAlignment(Alignment);

	/// @return the orientation
	Qt::Orientation orientation() const;

	/// @return the position
	QPointF pos() const;
	/// @return the length
	double length() const;

	/// Set the label alignment
	void setLabelAlignment(Qt::Alignment);
	/// @return the label alignment
	Qt::Alignment labelAlignment() const;

	/// Set the label rotation
	void setLabelRotation(double rotation);
	/// @return the label rotation
	double labelRotation() const;

	/// Get the maximum label height
	int maxLabelHeight(const QFont&) const;
	/// Get the maximum label width
	int maxLabelWidth(const QFont&) const;

	/// Get the label position for a value
	QPointF labelPosition(double value) const;

	/// Get the label rectangle for a value
	QRectF labelRect(const QFont&, double value) const;
	/// Get the label size for a value
	QSizeF labelSize(const QFont&, double value) const;

	/// Get the bounding label rectangle
	QRect boundingLabelRect(const QFont&, double value) const;

	/// Draw the ticks from the edges of a canvas towards its interior
	void drawTicksInside(QPainter*, const QRectF& canvasRect, const QwtScaleMap&) const;

protected:
	QTransform labelTransformation(const QPointF&, const QSizeF&) const;

	virtual void drawTick(QPainter*, double value, double len) const override;

	virtual void drawBackbone(QPainter*) const override;
	virtual void drawLabel(QPainter*, double value) const override;

private:
	void updateMap();

	QWT_DECLARE_PRIVATE(QwtScaleDraw)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtScaleDraw::CornerMiter)

/**
 * @brief Move the position of the scale
 * @param x X coordinate
 * @param y Y coordinate
 * @sa move(const QPointF&)
 */
inline void QwtScaleDraw::move(double x, double y)
{
	move(QPointF(x, y));
}

#endif

/*** End of inlined file: qwt_scale_draw.h ***/


/*** Start of inlined file: qwt_scale_widget.h ***/
#ifndef QWT_SCALE_WIDGET_H
#define QWT_SCALE_WIDGET_H



#include <qwidget.h>
#include <qfont.h>
#include <qcolor.h>
#include <qstring.h>
// Qt
class QPainter;
class QEvent;
class QPaintEvent;
class QResizeEvent;
class QMouseEvent;
class QWheelEvent;
// Qwt
class QwtTransform;
class QwtColorMap;

/**
 * @brief A Widget which contains a scale
 * @details This Widget can be used to decorate composite widgets with a scale.
 *
 * Layout diagram:
 * │<----------------------------- plot yleft edge
 * │      │       │      │tick ┌       ┌-----------------------------------
 * │      │       │      │label│       │
 * │edge  │YLeft  │space │ 6  -│margin │
 * │margin│Title  │      │     │       │
 * │      │       │      │ 5  -│       │
 * │      │       │      │     │       │
 * │      │       │      │ 4  -│       │ plot cavans
 * │      │       │      │     │       │
 * │      │       │      │ 3  -│       │
 * │      │       │      │     │       │
 * │      │       │      │ 2  -│       │
 * │      │       │      │     │       │
 * │      │       │      │ 1  -│       │_________________________________
 */

class QWT_EXPORT QwtScaleWidget : public QWidget
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtScaleWidget)
public:
	/// Layout flags of the title
	enum LayoutFlag
	{
		/// The title of vertical scales is painted from top to bottom. Otherwise it is painted from bottom to top.
		TitleInverted = 1
	};

	Q_DECLARE_FLAGS(LayoutFlags, LayoutFlag)

	/**
	 * @brief Position of the axis title along the backbone
	 * @details Controls where the title is placed along the axis backbone.
	 * The title keeps its natural orientation (vertical for Y axes, horizontal
	 * for X axes); only its position along the backbone changes.
	 *
	 * Visual mapping:
	 * @code
	 *   TitleAtStart   Y axis: bottom end   |   X axis: left end
	 *   TitleCentered  Y axis: centered     |   X axis: centered   (default)
	 *   TitleAtEnd     Y axis: top end      |   X axis: right end
	 * @endcode
	 *
	 * @sa setTitlePosition(), titlePosition()
	 */
	enum TitlePosition
	{
		/// Centered along the backbone (default, equivalent to the legacy behavior).
		TitleCentered = 0,
		/// At the backbone start end: bottom for vertical axes, left for horizontal axes.
		TitleAtStart,
		/// At the backbone end: top for vertical axes, right for horizontal axes.
		TitleAtEnd
	};

	/**
	 * @brief Placement of the axis title relative to the scale widget
	 * @details Controls whether the title is painted inside the scale widget
	 * (the legacy behavior, rotated for vertical axes) or outside of it as a
	 * horizontal caption. In outside mode the title is no longer part of the
	 * widget paint area: QwtPlot reserves a caption strip adjacent to the
	 * scale widget and paints the title there (see QwtPlotLayout::scaleCaptionRect()).
	 *
	 * The caption strip is located:
	 * @code
	 *   YLeft / YRight   below the scale widget (bottom band of the plot)
	 *   XBottom          below the scale widget
	 *   XTop             above the scale widget
	 * @endcode
	 *
	 * In outside mode the title does not contribute to the axis dimension
	 * (dimForLength()); instead its height is reserved in the adjacent
	 * horizontal band. TitlePosition is ignored, titleAlignment() applies
	 * as horizontal alignment within the caption rect.
	 *
	 * @sa setTitlePlacement(), titlePlacement(), TitlePosition
	 */
	enum TitlePlacement
	{
		/// Title painted inside the scale widget (default, legacy behavior).
		TitleInside = 0,
		/// Title painted outside the scale widget as a horizontal caption.
		TitleOutside
	};

	/**
	 * @brief Built-in actions
	 */
	enum BuiltinActions
	{
		/// @brief No action
		ActionNone = 0x00,
		/// @brief Mouse wheel zoom (after clicking to activate the axis, scrolling the wheel zooms the current axis)
		ActionWheelZoom = 0x01,
		/// @brief Mouse click and drag (after clicking to activate the axis, dragging moves the axis left/right)
		ActionClickPan = 0x02,
		/// @brief All actions
		ActionAll = 0xFF
	};
	Q_DECLARE_FLAGS(BuiltinActionsFlags, BuiltinActions)
public:
	/// Constructor
	explicit QwtScaleWidget(QWidget* parent = nullptr);
	/// Constructor with alignment
	explicit QwtScaleWidget(QwtScaleDraw::Alignment, QWidget* parent = nullptr);
	/// Destructor
	~QwtScaleWidget() override;

Q_SIGNALS:

	/**
	 * @brief Signal emitted whenever the scale division changes
	 */
	void scaleDivChanged();

	/**
	 * @brief Request to change the axis scale division
	 * @details Emitted when built-in actions (zoom/pan) need to alter the scale.
	 *          Unlike normal QwtPlot updates, here the axis drives the change:
	 *          QwtPlot receives this signal and adjusts item bounds accordingly.
	 * @param min Minimum scale division requested
	 * @param max Maximum scale division requested
	 */
	void requestScaleRangeUpdate(double min, double max);

	/**
	 * @brief Signal emitted when the axis selection state changes
	 * @param selected True if the axis is selected, false otherwise
	 */
	void selectionChanged(bool selected);

public:
	/// Set the title
	void setTitle(const QString& title);
	/// Set the title
	void setTitle(const QwtText& title);
	/// @return the title
	QwtText title() const;

	/// Set the title position along the backbone
	void setTitlePosition(TitlePosition);
	/// @return the title position along the backbone
	TitlePosition titlePosition() const;

	/// Set the title placement (inside the widget or outside as caption)
	void setTitlePlacement(TitlePlacement);
	/// @return the title placement
	TitlePlacement titlePlacement() const;

	/// Set the title text alignment (horizontal alignment within the title box)
	void setTitleAlignment(Qt::Alignment);
	/// @return the title text alignment
	Qt::Alignment titleAlignment() const;

	/// Set a layout flag
	void setLayoutFlag(LayoutFlag, bool on);
	/// @return true if a layout flag is set
	bool testLayoutFlag(LayoutFlag) const;

	/// Set the border distances
	void setBorderDist(int dist1, int dist2);
	/// @return the start border distance
	int startBorderDist() const;
	/// @return the end border distance
	int endBorderDist() const;

	/// Get the border distance hint
	void getBorderDistHint(int& start, int& end) const;

	/// Reserve logical pixels at the scale ends for the backbone corner miter
	void setCornerExtension(int start, int end);

	/// Get the minimum border distances
	void getMinBorderDist(int& start, int& end) const;
	/// Set the minimum border distances
	void setMinBorderDist(int start, int end);
	/// @return the start minimum border distance
	int startMinBorderDist() const;
	/// @return the end minimum border distance
	int endMinBorderDist() const;

	/// Set the margin
	void setMargin(int);
	/// @return the margin
	int margin() const;

	/// Set the spacing
	void setSpacing(int);
	/// @return the spacing
	int spacing() const;

	/// Set the edge margin (offset between axis and plot canvas)
	void setEdgeMargin(int offset);
	/// @return the edge margin
	int edgeMargin() const;

	/// Set the scale division
	void setScaleDiv(const QwtScaleDiv&);
	/// Set the transformation
	void setTransformation(QwtTransform*);

	/// Set the scale draw
	void setScaleDraw(QwtScaleDraw*);
	/// @return the scale draw (const version)
	const QwtScaleDraw* scaleDraw() const;
	/// @return the scale draw
	QwtScaleDraw* scaleDraw();

	/// Set the label alignment
	void setLabelAlignment(Qt::Alignment);
	/// Set the label rotation
	void setLabelRotation(double rotation);

	/// Set a prefix prepended to the label at the scale lower bound
	void setPrefix(const QString& prefix);
	/// @return the label prefix
	QString prefix() const;
	/// Set a suffix appended to the label at the scale lower bound
	void setSuffix(const QString& suffix);
	/// @return the label suffix
	QString suffix() const;

	/// Enable/disable the color bar
	void setColorBarEnabled(bool);
	/// @return true if color bar is enabled
	bool isColorBarEnabled() const;

	/// Set the color bar width
	void setColorBarWidth(int);
	/// @return the color bar width
	int colorBarWidth() const;

	/// Set the color map
	void setColorMap(const QwtInterval&, QwtColorMap*);

	/// @return the color bar interval
	QwtInterval colorBarInterval() const;
	/// @return the color map
	const QwtColorMap* colorMap() const;

	virtual QSize sizeHint() const override;
	virtual QSize minimumSizeHint() const override;

	/// @return the height required for the title for a given width
	int titleHeightForWidth(int width) const;
	/// @return the dimension required for a given length
	int dimForLength(int length, const QFont& scaleFont) const;

	/// Draw the color bar
	void drawColorBar(QPainter*, const QRectF&) const;
	/// Draw the title
	void drawTitle(QPainter*, QwtScaleDraw::Alignment, const QRectF& rect) const;

	/// Set the alignment
	void setAlignment(QwtScaleDraw::Alignment);
	/// @return the alignment
	QwtScaleDraw::Alignment alignment() const;

	/// @return the rectangle for the color bar
	QRectF colorBarRect(const QRectF&) const;

	/// @return the scale rectangle (excluding color bar, margin, edge margin, border distances, corner extension)
	QRect scaleRect() const;
	/// Set the text color (font color of the coordinate axis)
	void setTextColor(const QColor& c);
	/// @return the text color
	QColor textColor() const;

	/// Set the scale color (color of the coordinate axis)
	void setScaleColor(const QColor& c);
	/// @return the scale color
	QColor scaleColor() const;

	/// Layout the scale
	void layoutScale(bool update_geometry = true);

	/// @return the axis ID for this scale widget
	QwtAxisId axisID() const;
	/// @return true if this is an X axis
	bool isXAxis() const;
	/// @return true if this is a Y axis
	bool isYAxis() const;
	//===============================================
	// Built-in action methods
	//===============================================

	/// Enable/disable built-in actions
	void setBuildinActions(BuiltinActionsFlags acts);
	/// @return the built-in actions flags
	BuiltinActionsFlags buildinActions() const;
	/// @return true if a built-in action is active
	bool testBuildinActions(BuiltinActions ba) const;

	/// Set the selected state
	void setSelected(bool selected);
	/// @return true if selected
	bool isSelected() const;

	/// Set the selection color
	void setSelectionColor(const QColor& color);
	/// @return the selection color
	QColor selectionColor() const;

	/// Set the zoom factor (default 1.2)
	void setZoomFactor(double factor);
	/// @return the zoom factor
	double zoomFactor() const;

	/// Set the selected pen width offset
	void setSelectedPenWidthOffset(qreal offset = 1);
	/// @return the selected pen width offset
	qreal selectedPenWidthOffset() const;

	/// Check if a point is on the scale area
	bool isOnScale(const QPoint& pos) const;

protected:
	virtual void paintEvent(QPaintEvent*) override;
	virtual void resizeEvent(QResizeEvent*) override;
	virtual void changeEvent(QEvent*) override;

	void draw(QPainter*) const;

	void scaleChange();

private:
	void initScale(QwtScaleDraw::Alignment);
	/// Contents rectangle without the corner extension reserved for the miter
	QRect scaleContentsRect() const;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtScaleWidget::LayoutFlags)

#endif

/*** End of inlined file: qwt_scale_widget.h ***/


/*** Start of inlined file: qwt_scale_corner.h ***/
#ifndef QWT_SCALE_CORNER_H
#define QWT_SCALE_CORNER_H


class QwtPlot;

/**
 * @brief Helpers for the corners where perpendicular scale backbones meet
 * @details When two perpendicular axes are visible, their backbones should
 *          intersect at the shared canvas corner instead of ending in a
 *          diagonal step. QwtScaleDraw extends (miters) the backbone into
 *          the corner for this purpose. These helpers answer the questions
 *          around that extension:
 *
 *          - which corners exist (miterFlags()),
 *          - where the perpendicular backbone actually is, so that the
 *            extension reaches it exactly (widgetTargetPositions() for the
 *            on-screen widgets, layoutTargetPositions() for QwtPlotRenderer,
 *            which lays out independently of the widget geometries),
 *          - how many logical pixels an axis widget has to reserve beyond
 *            its ends, so that the extension is not clipped away by the
 *            widget rectangle (widgetExtensions()).
 *
 *          Parasite plots share the canvas of their host and stack their
 *          axis bands outside of the bands of the host, so the perpendicular
 *          band adjacent to the canvas may belong to any plot of the family.
 *          The target is the near edge of that innermost band - the band a
 *          border tick sits on. Bands stacked farther out are not crossed:
 *          extending a backbone to them would draw long lines through the
 *          whole axis stack and close the corners of unrelated bands.
 *
 *          All positions are in logical coordinates of the plot the axis
 *          belongs to; qQNaN() means "no corner at this end".
 */
namespace QwtScaleCorner
{
/// @brief Target positions of the perpendicular backbones at one corner
struct QWT_EXPORT Targets
{
	/// Near edge of the innermost perpendicular band at the start of the scale
	qreal start = qQNaN();
	/// Near edge of the innermost perpendicular band at the end of the scale
	qreal end = qQNaN();

	/// Device pen width of the perpendicular band at the start of the scale
	int startWidth = 1;
	/// Device pen width of the perpendicular band at the end of the scale
	int endWidth = 1;

	/// @return true when any target is set
	bool isValid() const
	{
		return !qIsNaN(start) || !qIsNaN(end);
	}
};

/// The perpendicular axes sharing the start/end corner of an axis
QWT_EXPORT void cornerAxes(QwtAxisId axisId, QwtAxisId& startAxis, QwtAxisId& endAxis);

/// @return 1 for top/left axes, 0 for bottom/right axes
/// @details Added to a band position before rounding it to device pixels,
///          and subtracted again afterwards: the near edge of a top/left
///          backbone band is the last device pixel of its logical pixel,
///          while the near edge of a bottom/right band is the first one.
QWT_EXPORT qreal nearEdgeShift(QwtAxisId axisId);

/// @return the corner miter flags for an axis of a plot
QWT_EXPORT QwtScaleDraw::CornerMiter miterFlags(const QwtPlot* plot, QwtAxisId axisId);

/// Target positions derived from the axis widgets of the whole plot family
QWT_EXPORT Targets widgetTargetPositions(const QwtPlot* plot, QwtAxisId axisId);

/// Target positions derived from the plot layout (for QwtPlotRenderer)
QWT_EXPORT Targets layoutTargetPositions(const QwtPlot* plot, QwtAxisId axisId);

/// Logical pixels an axis widget must reserve at its ends for the miter
QWT_EXPORT void widgetExtensions(const QwtPlot* plot, QwtAxisId axisId,
								 qreal devicePixelRatio, int& startExtension, int& endExtension);
}

#endif

/*** End of inlined file: qwt_scale_corner.h ***/


/*** Start of inlined file: qwt_abstract_scale.h ***/
#ifndef QWT_ABSTRACT_SCALE_H
#define QWT_ABSTRACT_SCALE_H

#include <qwidget.h>

class QwtScaleEngine;
class QwtAbstractScaleDraw;
class QwtScaleDiv;
class QwtScaleMap;
class QwtInterval;

/**
 * @brief An abstract base class for widgets having a scale
 * @details The scale of an QwtAbstractScale is determined by a QwtScaleDiv
 *          definition that contains the boundaries and the ticks of the scale.
 *          The scale is painted using a QwtScaleDraw object.
 *          The scale division might be assigned explicitly - but usually
 *          it is calculated from the boundaries using a QwtScaleEngine.
 *          The scale engine also decides the type of transformation of the scale
 *          (linear, logarithmic ...).
 */

class QWT_EXPORT QwtAbstractScale : public QWidget
{
	Q_OBJECT

	Q_PROPERTY(double lowerBound READ lowerBound WRITE setLowerBound)
	Q_PROPERTY(double upperBound READ upperBound WRITE setUpperBound)

	Q_PROPERTY(int scaleMaxMajor READ scaleMaxMajor WRITE setScaleMaxMajor)
	Q_PROPERTY(int scaleMaxMinor READ scaleMaxMinor WRITE setScaleMaxMinor)

	Q_PROPERTY(double scaleStepSize READ scaleStepSize WRITE setScaleStepSize)

public:
	// Constructor for QwtAbstractScale
	explicit QwtAbstractScale(QWidget* parent = nullptr);

	// Destructor for QwtAbstractScale
	~QwtAbstractScale() override;

	// Set scale by lower and upper bounds
	void setScale(double lowerBound, double upperBound);

	// Set scale by interval
	void setScale(const QwtInterval&);

	// Set scale by scale division
	void setScale(const QwtScaleDiv&);

	// Return the current scale division
	const QwtScaleDiv& scaleDiv() const;

	// Set the lower bound of the scale
	void setLowerBound(double value);

	// Return the lower bound of the scale
	double lowerBound() const;

	// Set the upper bound of the scale
	void setUpperBound(double value);

	// Return the upper bound of the scale
	double upperBound() const;

	// Set the step size for scale calculation
	void setScaleStepSize(double stepSize);

	// Return the current step size hint
	double scaleStepSize() const;

	// Set the maximum number of major tick intervals
	void setScaleMaxMajor(int ticks);

	// Return the maximum number of minor tick intervals
	int scaleMaxMinor() const;

	// Set the maximum number of minor tick intervals
	void setScaleMaxMinor(int ticks);

	// Return the maximum number of major tick intervals
	int scaleMaxMajor() const;

	// Set the scale engine
	void setScaleEngine(QwtScaleEngine*);

	// Return the scale engine (const version)
	const QwtScaleEngine* scaleEngine() const;

	// Return the scale engine (non-const version)
	QwtScaleEngine* scaleEngine();

	// Transform a scale value to widget coordinates
	int transform(double) const;

	// Transform a widget coordinate to scale value
	double invTransform(int) const;

	// Return true if scale is inverted
	bool isInverted() const;

	// Return the minimum boundary value
	double minimum() const;

	// Return the maximum boundary value
	double maximum() const;

	// Return the scale map
	const QwtScaleMap& scaleMap() const;

protected:
	/// Handle change events (English only)
	virtual void changeEvent(QEvent*) override;

	/// Recalculate scale and update scale draw (English only)
	void rescale(double lowerBound, double upperBound, double stepSize);

	/// Set the scale draw object (English only)
	void setAbstractScaleDraw(QwtAbstractScaleDraw*);

	/// Return the scale draw (const version) (English only)
	const QwtAbstractScaleDraw* abstractScaleDraw() const;

	/// Return the scale draw (non-const version) (English only)
	QwtAbstractScaleDraw* abstractScaleDraw();

	/// Update the scale draw (English only)
	void updateScaleDraw();

	/// Notify about scale changes (English only)
	virtual void scaleChange();

private:
	QWT_DECLARE_PRIVATE(QwtAbstractScale)
};

#endif

/*** End of inlined file: qwt_abstract_scale.h ***/


/*** Start of inlined file: qwt_abstract_slider.h ***/
#ifndef QWT_ABSTRACT_SLIDER_H
#define QWT_ABSTRACT_SLIDER_H


/**
 * @brief An abstract base class for slider widgets with a scale
 * @details A slider widget displays a value according to a scale.
 *          The class is designed as a common super class for widgets like
 *          QwtKnob, QwtDial and QwtSlider.
 *          When the slider is not readOnly(), its value can be modified
 *          by keyboard, mouse and wheel inputs.
 *          The range of the slider is divided into a number of steps from
 *          which the value increments according to user inputs depend.
 *          Only for linear scales the number of steps correspond with
 *          a fixed step size.
 */

class QWT_EXPORT QwtAbstractSlider : public QwtAbstractScale
{
	Q_OBJECT

	Q_PROPERTY(double value READ value WRITE setValue NOTIFY valueChanged USER true)

	Q_PROPERTY(uint totalSteps READ totalSteps WRITE setTotalSteps)
	Q_PROPERTY(uint singleSteps READ singleSteps WRITE setSingleSteps)
	Q_PROPERTY(uint pageSteps READ pageSteps WRITE setPageSteps)
	Q_PROPERTY(bool stepAlignment READ stepAlignment WRITE setStepAlignment)

	Q_PROPERTY(bool readOnly READ isReadOnly WRITE setReadOnly)
	Q_PROPERTY(bool tracking READ isTracking WRITE setTracking)
	Q_PROPERTY(bool wrapping READ wrapping WRITE setWrapping)

	Q_PROPERTY(bool invertedControls READ invertedControls WRITE setInvertedControls)

public:
	/// Constructor for QwtAbstractSlider (English only)
	explicit QwtAbstractSlider(QWidget* parent = nullptr);

	/// Destructor for QwtAbstractSlider (English only)
	~QwtAbstractSlider() override;

	/// Set whether the slider is valid (English only)
	void setValid(bool);

	/// Return whether the slider is valid (English only)
	bool isValid() const;

	/// Return the current value (English only)
	double value() const;

	/// Set whether wrapping is enabled (English only)
	void setWrapping(bool);

	/// Return whether wrapping is enabled (English only)
	bool wrapping() const;

	/// Set the total number of steps (English only)
	void setTotalSteps(uint);

	/// Return the total number of steps (English only)
	uint totalSteps() const;

	/// Set the number of single steps (English only)
	void setSingleSteps(uint);

	/// Return the number of single steps (English only)
	uint singleSteps() const;

	/// Set the number of page steps (English only)
	void setPageSteps(uint);

	/// Return the number of page steps (English only)
	uint pageSteps() const;

	/// Set whether step alignment is enabled (English only)
	void setStepAlignment(bool);

	/// Return whether step alignment is enabled (English only)
	bool stepAlignment() const;

	/// Set whether tracking is enabled (English only)
	void setTracking(bool);

	/// Return whether tracking is enabled (English only)
	bool isTracking() const;

	/// Set whether the slider is read-only (English only)
	void setReadOnly(bool);

	/// Return whether the slider is read-only (English only)
	bool isReadOnly() const;

	/// Set whether controls are inverted (English only)
	void setInvertedControls(bool);

	/// Return whether controls are inverted (English only)
	bool invertedControls() const;

public Q_SLOTS:
	/// Set the slider value (English only)
	void setValue(double value);

Q_SIGNALS:

	/**
	 * @brief Notify a change of value
	 * @details When tracking is enabled (default setting),
	 *          this signal will be emitted every time the value changes.
	 * @param value New value
	 * @sa setTracking(), sliderMoved()
	 */
	void valueChanged(double value);

	/**
	 * @brief Signal emitted when the user presses the movable part of the slider
	 */
	void sliderPressed();

	/**
	 * @brief Signal emitted when the user releases the movable part of the slider
	 */
	void sliderReleased();

	/**
	 * @brief Signal emitted when the user moves the slider with the mouse
	 * @param value New value
	 * @sa valueChanged()
	 */
	void sliderMoved(double value);

protected:
	/// Handle mouse press events (English only)
	virtual void mousePressEvent(QMouseEvent*) override;

	/// Handle mouse release events (English only)
	virtual void mouseReleaseEvent(QMouseEvent*) override;

	/// Handle mouse move events (English only)
	virtual void mouseMoveEvent(QMouseEvent*) override;

	/// Handle key press events (English only)
	virtual void keyPressEvent(QKeyEvent*) override;

	/// Handle wheel events (English only)
	virtual void wheelEvent(QWheelEvent*) override;

	// Determine what to do when the user presses a mouse button
	virtual bool isScrollPosition(const QPoint& pos) const = 0;

	// Determine the value for a new position of the movable part of the slider
	virtual double scrolledTo(const QPoint& pos) const = 0;

	/// Increment the value by a number of steps (English only)
	void incrementValue(int stepCount);

	/// Handle scale changes (English only)
	virtual void scaleChange() override;

protected:
	/// Handle slider changes (English only)
	virtual void sliderChange();

	/// Calculate incremented value (English only)
	double incrementedValue(double value, int stepCount) const;

private:
	double alignedValue(double) const;
	double boundedValue(double) const;

	QWT_DECLARE_PRIVATE(QwtAbstractSlider)
};

#endif

/*** End of inlined file: qwt_abstract_slider.h ***/


/*** Start of inlined file: qwt_slider.h ***/
#ifndef QWT_SLIDER_H
#define QWT_SLIDER_H


class QwtScaleDraw;

/**
 * @brief The Slider Widget
 * @details QwtSlider is a slider widget which operates on an interval
 *          of type double. Its position is related to a scale showing
 *          the current value.
 *          The slider can be customized by having a through, a groove - or both.
 * @image html sliders.png
 */

class QWT_EXPORT QwtSlider : public QwtAbstractSlider
{
	Q_OBJECT

	Q_ENUMS(ScalePosition)

	Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation)
	Q_PROPERTY(ScalePosition scalePosition READ scalePosition WRITE setScalePosition)

	Q_PROPERTY(bool trough READ hasTrough WRITE setTrough)
	Q_PROPERTY(bool groove READ hasGroove WRITE setGroove)

	Q_PROPERTY(QSize handleSize READ handleSize WRITE setHandleSize)
	Q_PROPERTY(int borderWidth READ borderWidth WRITE setBorderWidth)
	Q_PROPERTY(int spacing READ spacing WRITE setSpacing)
	Q_PROPERTY(bool flatStyle READ flatStyle WRITE setFlatStyle)

public:
	/**
	 * @brief Position of the scale
	 * @sa QwtSlider(), setScalePosition(), setOrientation()
	 */
	enum ScalePosition
	{
		/// The slider has no scale
		NoScale,

		/// The scale is right of a vertical or below a horizontal slider
		LeadingScale,

		/// The scale is left of a vertical or above a horizontal slider
		TrailingScale
	};

	/// Constructor
	explicit QwtSlider(QWidget* parent = nullptr);
	/// Constructor with orientation
	explicit QwtSlider(Qt::Orientation, QWidget* parent = nullptr);

	/// Destructor
	~QwtSlider() override;

	/// Set orientation
	void setOrientation(Qt::Orientation);
	/// Return orientation
	Qt::Orientation orientation() const;

	/// Set scale position
	void setScalePosition(ScalePosition);
	/// Return scale position
	ScalePosition scalePosition() const;

	/// Enable/disable trough
	void setTrough(bool);
	/// Check if has trough
	bool hasTrough() const;

	/// Enable/disable groove
	void setGroove(bool);
	/// Check if has groove
	bool hasGroove() const;

	/// Set handle size
	void setHandleSize(const QSize&);
	/// Return handle size
	QSize handleSize() const;

	/// Set border width
	void setBorderWidth(int);
	/// Return border width
	int borderWidth() const;

	/// Set spacing
	void setSpacing(int);
	/// Return spacing
	int spacing() const;

	/// Set flat style
	void setFlatStyle(bool);
	/// Return flat style
	bool flatStyle() const;

	/// Return size hint
	virtual QSize sizeHint() const override;
	/// Return minimum size hint
	virtual QSize minimumSizeHint() const override;

	/// Set scale draw
	void setScaleDraw(QwtScaleDraw*);
	/// Return scale draw (const version)
	const QwtScaleDraw* scaleDraw() const;

	/// Set update interval
	void setUpdateInterval(int);
	/// Return update interval
	int updateInterval() const;

protected:
	/// Calculate scrolled position
	virtual double scrolledTo(const QPoint&) const override;
	/// Check if position is scroll position
	virtual bool isScrollPosition(const QPoint&) const override;

	/// Draw slider
	virtual void drawSlider(QPainter*, const QRect&) const;
	/// Draw handle
	virtual void drawHandle(QPainter*, const QRect&, int pos) const;

	/// Mouse press event
	virtual void mousePressEvent(QMouseEvent*) override;
	/// Mouse release event
	virtual void mouseReleaseEvent(QMouseEvent*) override;
	/// Resize event
	virtual void resizeEvent(QResizeEvent*) override;
	/// Paint event
	virtual void paintEvent(QPaintEvent*) override;
	/// Change event
	virtual void changeEvent(QEvent*) override;
	/// Timer event
	virtual void timerEvent(QTimerEvent*) override;

	/// Event handler
	virtual bool event(QEvent*) override;

	/// Scale change notification
	virtual void scaleChange() override;

	/// Return slider rectangle
	QRect sliderRect() const;
	/// Return handle rectangle
	QRect handleRect() const;

private:
	/// Return scale draw (non-const version)
	QwtScaleDraw* scaleDraw();

	/// Layout slider
	void layoutSlider(bool);
	/// Initialize slider
	void initSlider(Qt::Orientation);

	QWT_DECLARE_PRIVATE(QwtSlider)
};

#endif

/*** End of inlined file: qwt_slider.h ***/


/*** Start of inlined file: qwt_thermo.h ***/
#ifndef QWT_THERMO_H
#define QWT_THERMO_H



class QwtScaleDraw;
class QwtColorMap;

/**
 * @brief The Thermometer Widget
 * @details QwtThermo is a widget which displays a value in an interval. It supports:
 *          - a horizontal or vertical layout;
 *          - a range;
 *          - a scale;
 *          - an alarm level.
 *          The fill colors might be calculated from an optional color map.
 *          If no color map has been assigned QwtThermo uses the following
 *          colors/brushes from the widget palette:
 *          - QPalette::Base: Background of the pipe
 *          - QPalette::ButtonText: Fill brush below the alarm level
 *          - QPalette::Highlight: Fill brush for the values above the alarm level
 *          - QPalette::WindowText: For the axis of the scale
 *          - QPalette::Text: For the labels of the scale
 * @sa QwtAbstractScale
 */
class QWT_EXPORT QwtThermo : public QwtAbstractScale
{
	Q_OBJECT

	Q_ENUMS(ScalePosition)
	Q_ENUMS(OriginMode)

	Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation)
	Q_PROPERTY(ScalePosition scalePosition READ scalePosition WRITE setScalePosition)
	Q_PROPERTY(OriginMode originMode READ originMode WRITE setOriginMode)

	Q_PROPERTY(bool alarmEnabled READ alarmEnabled WRITE setAlarmEnabled)
	Q_PROPERTY(double alarmLevel READ alarmLevel WRITE setAlarmLevel)
	Q_PROPERTY(double origin READ origin WRITE setOrigin)
	Q_PROPERTY(int spacing READ spacing WRITE setSpacing)
	Q_PROPERTY(int borderWidth READ borderWidth WRITE setBorderWidth)
	Q_PROPERTY(int pipeWidth READ pipeWidth WRITE setPipeWidth)
	Q_PROPERTY(bool flatStyle READ flatStyle WRITE setFlatStyle)
	Q_PROPERTY(double value READ value WRITE setValue USER true)

public:
	/**
	 * @brief Position of the scale
	 * @sa setScalePosition(), setOrientation()
	 */
	enum ScalePosition
	{
		/// The slider has no scale
		NoScale,

		/// The scale is right of a vertical or below of a horizontal slider
		LeadingScale,

		/// The scale is left of a vertical or above of a horizontal slider
		TrailingScale
	};

	/**
	 * @brief Origin mode. This property specifies where the beginning of the liquid is placed.
	 * @sa setOriginMode(), setOrigin()
	 */
	enum OriginMode
	{
		/// The origin is the minimum of the scale
		OriginMinimum,

		/// The origin is the maximum of the scale
		OriginMaximum,

		/// The origin is specified using the origin() property
		OriginCustom
	};

	// Constructor
	explicit QwtThermo(QWidget* parent = nullptr);
	// Destructor
	~QwtThermo() override;

	// Set the orientation
	void setOrientation(Qt::Orientation);
	// Return the orientation
	Qt::Orientation orientation() const;

	// Set the scale position
	void setScalePosition(ScalePosition);
	// Return the scale position
	ScalePosition scalePosition() const;

	// Set the spacing
	void setSpacing(int);
	// Return the spacing
	int spacing() const;

	// Set the border width
	void setBorderWidth(int);
	// Return the border width
	int borderWidth() const;

	// Set the origin mode
	void setOriginMode(OriginMode);
	// Return the origin mode
	OriginMode originMode() const;

	// Set the origin
	void setOrigin(double);
	// Return the origin
	double origin() const;

	// Set the fill brush
	void setFillBrush(const QBrush&);
	// Return the fill brush
	QBrush fillBrush() const;

	// Set the alarm brush
	void setAlarmBrush(const QBrush&);
	// Return the alarm brush
	QBrush alarmBrush() const;

	// Set the alarm level
	void setAlarmLevel(double);
	// Return the alarm level
	double alarmLevel() const;

	// Set whether alarm is enabled
	void setAlarmEnabled(bool);
	// Return whether alarm is enabled
	bool alarmEnabled() const;

	// Set the color map
	void setColorMap(QwtColorMap*);
	// Return the color map
	QwtColorMap* colorMap();
	// Return the color map (const version)
	const QwtColorMap* colorMap() const;

	// Set the pipe width
	void setPipeWidth(int);
	// Return the pipe width
	int pipeWidth() const;

	// Set flat style
	void setFlatStyle(bool);
	// Return flat style
	bool flatStyle() const;

	// Set the range flags
	void setRangeFlags(QwtInterval::BorderFlags);
	// Return the range flags
	QwtInterval::BorderFlags rangeFlags() const;

	// Return the current value
	double value() const;

	// Return the size hint
	virtual QSize sizeHint() const override;
	// Return the minimum size hint
	virtual QSize minimumSizeHint() const override;

	// Set the scale draw
	void setScaleDraw(QwtScaleDraw*);
	// Return the scale draw
	const QwtScaleDraw* scaleDraw() const;

public Q_SLOTS:
	// Set the current value
	virtual void setValue(double);

protected:
	/// Draw the liquid
	virtual void drawLiquid(QPainter*, const QRect&) const;
	/// Handle scale changes
	virtual void scaleChange() override;

	/// Handle paint events
	virtual void paintEvent(QPaintEvent*) override;
	/// Handle resize events
	virtual void resizeEvent(QResizeEvent*) override;
	/// Handle change events
	virtual void changeEvent(QEvent*) override;

	/// Return the scale draw
	QwtScaleDraw* scaleDraw();

	/// Return the pipe rectangle
	QRect pipeRect() const;
	/// Return the fill rectangle
	QRect fillRect(const QRect&) const;
	/// Return the alarm rectangle
	QRect alarmRect(const QRect&) const;

private:
	/// Layout the thermo
	void layoutThermo(bool);

	QWT_DECLARE_PRIVATE(QwtThermo)
};

#endif

/*** End of inlined file: qwt_thermo.h ***/


/*** Start of inlined file: qwt_interval_symbol.h ***/
#ifndef QWT_INTERVAL_SYMBOL_H
#define QWT_INTERVAL_SYMBOL_H

#include <qnamespace.h>

class QPainter;
class QPen;
class QBrush;
class QPointF;
class QColor;

/**
 * @brief A drawing primitive for displaying an interval like an error bar
 * @sa QwtPlotIntervalCurve
 */
class QWT_EXPORT QwtIntervalSymbol
{
public:
	//! Symbol style
	enum Style
	{
		//! No Style. The symbol cannot be drawn.
		NoSymbol = -1,

		/*!
		   The symbol displays a line with caps at the beginning/end.
		   The size of the caps depends on the symbol width().
		 */
		Bar,

		/*!
		   The symbol displays a plain rectangle using pen() and brush().
		   The size of the rectangle depends on the translated interval and the width().
		 */
		Box,

		/*!
		   Styles >= UserSymbol are reserved for derived classes of QwtIntervalSymbol
		   that overload draw() with additional application specific symbol types.
		 */
		UserSymbol = 1000
	};

public:
	// Constructor
	explicit QwtIntervalSymbol(Style = NoSymbol);
	// Copy constructor
	QwtIntervalSymbol(const QwtIntervalSymbol&);

	// Destructor
	virtual ~QwtIntervalSymbol();

	// Assignment operator
	QwtIntervalSymbol& operator=(const QwtIntervalSymbol&);
	// Compare two symbols
	bool operator==(const QwtIntervalSymbol&) const;
	// Compare two symbols
	bool operator!=(const QwtIntervalSymbol&) const;

	// Set the symbol width
	void setWidth(int);
	// Get the symbol width
	int width() const;

	// Set the brush for Box style
	void setBrush(const QBrush&);
	// Get the brush
	const QBrush& brush() const;

	// Build and set a pen with color, width and style
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	// Set the pen
	void setPen(const QPen&);
	// Get the pen
	const QPen& pen() const;

	// Set the symbol style
	void setStyle(Style);
	// Get the symbol style
	Style style() const;

	// Draw the symbol
	virtual void draw(QPainter*, Qt::Orientation, const QPointF& from, const QPointF& to) const;

private:
	QWT_DECLARE_PRIVATE(QwtIntervalSymbol)
};

#endif

/*** End of inlined file: qwt_interval_symbol.h ***/


/*** Start of inlined file: qwt_column_symbol.h ***/
#ifndef QWT_COLUMN_SYMBOL_H
#define QWT_COLUMN_SYMBOL_H


#include <qnamespace.h>

class QPainter;
class QPalette;
class QRectF;

/**
 * @brief Directed rectangle representing bounding rectangle and orientation of a column
 * @details QwtColumnRect is a data structure that stores the horizontal and vertical
 *          intervals defining a column's extent, along with a direction that indicates
 *          how the column should be drawn. It is used by QwtColumnSymbol to determine
 *          the column's orientation and boundaries.
 */
class QWT_EXPORT QwtColumnRect
{
public:
	//! Direction of the column
	enum Direction
	{
		//! From left to right
		LeftToRight,

		//! From right to left
		RightToLeft,

		//! From bottom to top
		BottomToTop,

		//! From top to bottom
		TopToBottom
	};

	/**
	 * @brief Build a rectangle with invalid intervals directed BottomToTop
	 */
	QwtColumnRect() : direction(BottomToTop)
	{
	}

	//! Return a normalized QRect built from the intervals
	QRectF toRect() const;

	//! Return Orientation
	Qt::Orientation orientation() const
	{
		if (direction == LeftToRight || direction == RightToLeft)
			return Qt::Horizontal;

		return Qt::Vertical;
	}

	//! Interval for the horizontal coordinates
	QwtInterval hInterval;

	//! Interval for the vertical coordinates
	QwtInterval vInterval;

	//! Direction
	Direction direction;
};

/**
 * @brief A drawing primitive for columns
 * @details QwtColumnSymbol defines how columns are rendered in column-based charts
 *          like bar charts. It provides different styles (Box, etc.) and frame styles
 *          (Plain, Raised, NoFrame) to customize the appearance of column graphics.
 *          The symbol can be extended by deriving new types with UserStyle.
 */
class QWT_EXPORT QwtColumnSymbol
{
public:
	/*!
	   @brief Style
	   @sa setStyle(), style()
	 */
	enum Style
	{
		//! No Style, the symbol draws nothing
		NoStyle = -1,

		/*!
		   The column is painted with a frame depending on the frameStyle() and lineWidth() using the palette().
		 */
		Box,

		/*!
		   Styles >= QwtColumnSymbol::UserStyle are reserved for derived classes of QwtColumnSymbol
		   that overload draw() with additional application specific symbol types.
		 */
		UserStyle = 1000
	};

	/*!
	   @brief Frame Style used in Box style()
	   @sa Style, setFrameStyle(), frameStyle(), setStyle(), setPalette()
	 */
	enum FrameStyle
	{
		//! No frame
		NoFrame,

		//! A plain frame style
		Plain,

		//! A raised frame style
		Raised
	};

public:
	//! Constructor with style parameter
	explicit QwtColumnSymbol(Style = NoStyle);
	//! Destructor
	virtual ~QwtColumnSymbol();

	//! Set the frame style
	void setFrameStyle(FrameStyle);
	//! Return the frame style
	FrameStyle frameStyle() const;

	//! Set the line width for the frame
	void setLineWidth(int width);
	//! Return the line width
	int lineWidth() const;

	//! Set the column style
	void setStyle(Style);
	//! Return the column style
	Style style() const;

	//! Set the outline pen
	void setPen(const QPen& pen);
	//! Return the outline pen
	QPen pen() const;

	//! Set the fill brush
	void setBrush(const QBrush& b);
	//! Return the fill brush
	QBrush brush() const;

	//! Draw the column symbol
	virtual void draw(QPainter*, const QwtColumnRect&) const;

protected:
	void drawBox(QPainter*, const QwtColumnRect&) const;

private:
	QwtColumnSymbol(const QwtColumnSymbol&)            = delete;
	QwtColumnSymbol& operator=(const QwtColumnSymbol&) = delete;

	QWT_DECLARE_PRIVATE(QwtColumnSymbol)
};

#endif

/*** End of inlined file: qwt_column_symbol.h ***/


/*** Start of inlined file: qwt_wheel.h ***/
#ifndef QWT_WHEEL_H
#define QWT_WHEEL_H

#include <qwidget.h>

/**
 * @brief The Wheel Widget
 * @details The wheel widget can be used to change values over a very large range
 *          in very small steps. Using the setMass() member, it can be configured
 *          as a flying wheel.
 *          The default range of the wheel is [0.0, 100.0]
 * @sa The radio example.
 */
class QWT_EXPORT QwtWheel : public QWidget
{
	Q_OBJECT

	Q_PROPERTY(Qt::Orientation orientation READ orientation WRITE setOrientation)

	Q_PROPERTY(double value READ value WRITE setValue NOTIFY valueChanged USER true)

	Q_PROPERTY(double minimum READ minimum WRITE setMinimum)
	Q_PROPERTY(double maximum READ maximum WRITE setMaximum)

	Q_PROPERTY(double singleStep READ singleStep WRITE setSingleStep)
	Q_PROPERTY(int pageStepCount READ pageStepCount WRITE setPageStepCount)
	Q_PROPERTY(bool stepAlignment READ stepAlignment WRITE setStepAlignment)

	Q_PROPERTY(bool tracking READ isTracking WRITE setTracking)
	Q_PROPERTY(bool wrapping READ wrapping WRITE setWrapping)
	Q_PROPERTY(bool inverted READ isInverted WRITE setInverted)

	Q_PROPERTY(double mass READ mass WRITE setMass)
	Q_PROPERTY(int updateInterval READ updateInterval WRITE setUpdateInterval)

	Q_PROPERTY(double totalAngle READ totalAngle WRITE setTotalAngle)
	Q_PROPERTY(double viewAngle READ viewAngle WRITE setViewAngle)
	Q_PROPERTY(int tickCount READ tickCount WRITE setTickCount)
	Q_PROPERTY(int wheelWidth READ wheelWidth WRITE setWheelWidth)
	Q_PROPERTY(int borderWidth READ borderWidth WRITE setBorderWidth)
	Q_PROPERTY(int wheelBorderWidth READ wheelBorderWidth WRITE setWheelBorderWidth)
	Q_PROPERTY(bool flatStyle READ flatStyle WRITE setFlatStyle)

public:
	/// Constructor
	explicit QwtWheel(QWidget* parent = nullptr);
	/// Destructor
	~QwtWheel() override;

	/// Return the current value
	double value() const;

	/// Set the wheel orientation
	void setOrientation(Qt::Orientation);
	/// Return the orientation
	Qt::Orientation orientation() const;

	/// Return the total angle
	double totalAngle() const;
	/// Return the view angle
	double viewAngle() const;

	/// Set the number of ticks
	void setTickCount(int);
	/// Return the number of ticks
	int tickCount() const;

	/// Set the wheel width
	void setWheelWidth(int);
	/// Return the wheel width
	int wheelWidth() const;

	/// Set the wheel border width
	void setWheelBorderWidth(int);
	/// Return the wheel border width
	int wheelBorderWidth() const;

	/// Set the outer border width
	void setBorderWidth(int);
	/// Return the outer border width
	int borderWidth() const;

	/// Set flat style
	void setFlatStyle(bool);
	/// Return flat style
	bool flatStyle() const;

	/// Set inverted appearance
	void setInverted(bool);
	/// Return whether the wheel is inverted
	bool isInverted() const;

	/// Set wrapping mode
	void setWrapping(bool);
	/// Return whether wrapping is enabled
	bool wrapping() const;

	/// Set single step size
	void setSingleStep(double);
	/// Return single step size
	double singleStep() const;

	/// Set page step count
	void setPageStepCount(int);
	/// Return page step count
	int pageStepCount() const;

	/// Set step alignment
	void setStepAlignment(bool on);
	/// Return whether step alignment is enabled
	bool stepAlignment() const;

	/// Set value range
	void setRange(double min, double max);

	/// Set minimum value
	void setMinimum(double);
	/// Return minimum value
	double minimum() const;

	/// Set maximum value
	void setMaximum(double);
	/// Return maximum value
	double maximum() const;

	/// Set update interval
	void setUpdateInterval(int);
	/// Return update interval
	int updateInterval() const;

	/// Set tracking mode
	void setTracking(bool);
	/// Return whether tracking is enabled
	bool isTracking() const;

	/// Return mass for flywheel effect
	double mass() const;

public Q_SLOTS:
	void setValue(double);
	void setTotalAngle(double);
	void setViewAngle(double);
	void setMass(double);

Q_SIGNALS:

	/**
	 * @brief Notify a change of value
	 * @details When tracking is enabled this signal will be emitted every
	 *          time the value changes.
	 * @param[in] value New value
	 * @sa setTracking()
	 */
	void valueChanged(double value);

	/**
	 * @brief Signal emitted when the user presses the wheel with the mouse
	 */
	void wheelPressed();

	/**
	 * @brief Signal emitted when the user releases the mouse
	 */
	void wheelReleased();

	/**
	 * @brief Signal emitted when the user moves the wheel with the mouse
	 * @param[in] value New value
	 */
	void wheelMoved(double value);

protected:
	virtual void paintEvent(QPaintEvent*) override;
	virtual void mousePressEvent(QMouseEvent*) override;
	virtual void mouseReleaseEvent(QMouseEvent*) override;
	virtual void mouseMoveEvent(QMouseEvent*) override;
	virtual void keyPressEvent(QKeyEvent*) override;
	virtual void wheelEvent(QWheelEvent*) override;
	virtual void timerEvent(QTimerEvent*) override;

	void stopFlying();

	QRect wheelRect() const;

	virtual QSize sizeHint() const override;
	virtual QSize minimumSizeHint() const override;

	virtual void drawTicks(QPainter*, const QRectF&);
	virtual void drawWheelBackground(QPainter*, const QRectF&);

	virtual double valueAt(const QPoint&) const;

private:
	double alignedValue(double) const;
	double boundedValue(double) const;

	QWT_DECLARE_PRIVATE(QwtWheel)
};

#endif

/*** End of inlined file: qwt_wheel.h ***/


/*** Start of inlined file: qwt_vectorfield_symbol.h ***/
#ifndef QWT_VECTOR_FIELD_SYMBOL_H
#define QWT_VECTOR_FIELD_SYMBOL_H


class QPainter;
class QPainterPath;

/*!
	Defines abstract interface for arrow drawing routines.

	Arrow needs to be drawn horizontally with arrow tip at coordinate 0,0.
	arrowLength() shall return the entire length of the arrow (needed
	to translate the arrow for tail/centered alignment).
	setArrowLength() defines arror length in pixels (screen coordinates). It
	can be implemented to adjust other geometric properties such as
	the head size and width of the arrow. It is _always_ called before
	paint().

	A new arrow implementation can be set with QwtPlotVectorField::setArrowSymbol(), whereby
	ownership is transferred to the plot field.
	*
 */
class QWT_EXPORT QwtVectorFieldSymbol
{
public:
	//! Constructor
	QwtVectorFieldSymbol();
	//! Destructor
	virtual ~QwtVectorFieldSymbol();

	//! Set the length of the symbol/arrow
	virtual void setLength(qreal length) = 0;
	//! Return the length of the symbol/arrow
	virtual qreal length() const = 0;
	//! Draw the symbol/arrow
	virtual void paint(QPainter*) const = 0;

private:
	QwtVectorFieldSymbol(const QwtVectorFieldSymbol&)            = delete;
	QwtVectorFieldSymbol& operator=(const QwtVectorFieldSymbol&) = delete;
};

/*!
	Arrow implementation that draws a filled arrow with outline, using
	a triangular head of constant width.
	*
 */
class QWT_EXPORT QwtVectorFieldArrow : public QwtVectorFieldSymbol
{
public:
	//! Constructor with head and tail width parameters
	QwtVectorFieldArrow(qreal headWidth = 6.0, qreal tailWidth = 1.0);
	//! Destructor
	virtual ~QwtVectorFieldArrow() override;

	//! Set the length of the arrow
	virtual void setLength(qreal length) override;
	//! Return the length of the arrow
	virtual qreal length() const override;
	//! Draw the arrow
	virtual void paint(QPainter*) const override;

private:
	QWT_DECLARE_PRIVATE(QwtVectorFieldArrow)
};

/*!
	Arrow implementation that only used lines, with optionally a filled arrow or only
	lines.
	*
 */
class QWT_EXPORT QwtVectorFieldThinArrow : public QwtVectorFieldSymbol
{
public:
	//! Constructor with head width parameter
	QwtVectorFieldThinArrow(qreal headWidth = 6.0);
	//! Destructor
	virtual ~QwtVectorFieldThinArrow() override;

	//! Set the length of the arrow
	virtual void setLength(qreal length) override;
	//! Return the length of the arrow
	virtual qreal length() const override;
	//! Draw the arrow
	virtual void paint(QPainter*) const override;

private:
	QWT_DECLARE_PRIVATE(QwtVectorFieldThinArrow)
};

#endif

/*** End of inlined file: qwt_vectorfield_symbol.h ***/


/*** Start of inlined file: qwt_spline_polynomial.h ***/
#ifndef QWT_SPLINE_POLYNOMIAL_H
#define QWT_SPLINE_POLYNOMIAL_H


#include <qpoint.h>
#include <qmetatype.h>

/**
 * @brief A cubic polynomial without constant term
 *
 * QwtSplinePolynomial is a 3rd degree polynomial
 * of the form: y = c3 * x³ + c2 * x² + c1 * x;
 *
 * QwtSplinePolynomial is usually used in combination with polygon
 * interpolation, where it is not necessary to store a constant term ( c0 ),
 * as the translation is known from the corresponding polygon points.
 *
 * @sa QwtSplineC1
 */
class QWT_EXPORT QwtSplinePolynomial
{
public:
	QwtSplinePolynomial(double c3 = 0.0, double c2 = 0.0, double c1 = 0.0);

	bool operator==(const QwtSplinePolynomial&) const;
	bool operator!=(const QwtSplinePolynomial&) const;

	double valueAt(double x) const;
	double slopeAt(double x) const;
	double curvatureAt(double x) const;

	static QwtSplinePolynomial fromSlopes(const QPointF& p1, double m1, const QPointF& p2, double m2);

	static QwtSplinePolynomial fromSlopes(double x, double y, double m1, double m2);

	static QwtSplinePolynomial fromCurvatures(const QPointF& p1, double cv1, const QPointF& p2, double cv2);

	static QwtSplinePolynomial fromCurvatures(double dx, double dy, double cv1, double cv2);

public:
	//! coefficient of the cubic summand
	double c3;

	//! coefficient of the quadratic summand
	double c2;

	//! coefficient of the linear summand
	double c1;
};

Q_DECLARE_TYPEINFO(QwtSplinePolynomial, Q_MOVABLE_TYPE);
Q_DECLARE_METATYPE(QwtSplinePolynomial)

/**
 * @brief Constructor
 *
 * @param[in] a3 Coefficient of the cubic summand
 * @param[in] a2 Coefficient of the quadratic summand
 * @param[in] a1 Coefficient of the linear summand
 */
inline QwtSplinePolynomial::QwtSplinePolynomial(double a3, double a2, double a1) : c3(a3), c2(a2), c1(a1)
{
}

/**
 * @brief Compare two polynomials for equality
 *
 * @param[in] other Other polynomial
 * @return true, when both polynomials have the same coefficients
 */
inline bool QwtSplinePolynomial::operator==(const QwtSplinePolynomial& other) const
{
	return (c3 == other.c3) && (c2 == other.c2) && (c1 == other.c1);
}

/**
 * @brief Compare two polynomials for inequality
 *
 * @param[in] other Other polynomial
 * @return true, when the polynomials have different coefficients
 */
inline bool QwtSplinePolynomial::operator!=(const QwtSplinePolynomial& other) const
{
	return (!(*this == other));
}

/**
 * @brief Calculate the value of a polynomial for a given x
 *
 * @param[in] x Parameter
 * @return Value at x
 */
inline double QwtSplinePolynomial::valueAt(double x) const
{
	return (((c3 * x) + c2) * x + c1) * x;
}

/**
 * @brief Calculate the value of the first derivate of a polynomial for a given x
 *
 * @param[in] x Parameter
 * @return Slope at x
 */
inline double QwtSplinePolynomial::slopeAt(double x) const
{
	return (3.0 * c3 * x + 2.0 * c2) * x + c1;
}

/**
 * @brief Calculate the value of the second derivate of a polynomial for a given x
 *
 * @param[in] x Parameter
 * @return Curvature at x
 */
inline double QwtSplinePolynomial::curvatureAt(double x) const
{
	return 6.0 * c3 * x + 2.0 * c2;
}

/**
 * @brief Find the coefficients for the polynomial including 2 points with
 *        specific values for the 1st derivates at these points.
 *
 * @param[in] p1 First point
 * @param[in] m1 Value of the first derivate at p1
 * @param[in] p2 Second point
 * @param[in] m2 Value of the first derivate at p2
 *
 * @return Coefficients of the polynomials
 * @note The missing constant term of the polynomial is p1.y()
 */
inline QwtSplinePolynomial QwtSplinePolynomial::fromSlopes(const QPointF& p1, double m1, const QPointF& p2, double m2)
{
	return fromSlopes(p2.x() - p1.x(), p2.y() - p1.y(), m1, m2);
}

/**
 * @brief Find the coefficients for the polynomial from the offset between 2 points
 *        and specific values for the 1st derivates at these points.
 *
 * @param[in] dx X-offset
 * @param[in] dy Y-offset
 * @param[in] m1 Value of the first derivate at p1
 * @param[in] m2 Value of the first derivate at p2
 *
 * @return Coefficients of the polynomials
 */
inline QwtSplinePolynomial QwtSplinePolynomial::fromSlopes(double dx, double dy, double m1, double m2)
{
	const double c2 = (3.0 * dy / dx - 2 * m1 - m2) / dx;
	const double c3 = ((m2 - m1) / dx - 2.0 * c2) / (3.0 * dx);

	return QwtSplinePolynomial(c3, c2, m1);
}

/**
 * @brief Find the coefficients for the polynomial including 2 points with
 *        specific values for the 2nd derivates at these points.
 *
 * @param[in] p1 First point
 * @param[in] cv1 Value of the second derivate at p1
 * @param[in] p2 Second point
 * @param[in] cv2 Value of the second derivate at p2
 *
 * @return Coefficients of the polynomials
 * @note The missing constant term of the polynomial is p1.y()
 */
inline QwtSplinePolynomial QwtSplinePolynomial::fromCurvatures(const QPointF& p1, double cv1, const QPointF& p2, double cv2)
{
	return fromCurvatures(p2.x() - p1.x(), p2.y() - p1.y(), cv1, cv2);
}

/**
 * @brief Find the coefficients for the polynomial from the offset between 2 points
 *        and specific values for the 2nd derivates at these points.
 *
 * @param[in] dx X-offset
 * @param[in] dy Y-offset
 * @param[in] cv1 Value of the second derivate at p1
 * @param[in] cv2 Value of the second derivate at p2
 *
 * @return Coefficients of the polynomials
 */
inline QwtSplinePolynomial QwtSplinePolynomial::fromCurvatures(double dx, double dy, double cv1, double cv2)
{
	const double c3 = (cv2 - cv1) / (6.0 * dx);
	const double c2 = 0.5 * cv1;
	const double c1 = dy / dx - (c3 * dx + c2) * dx;

	return QwtSplinePolynomial(c3, c2, c1);
}

#ifndef QT_NO_DEBUG_STREAM

class QDebug;
QWT_EXPORT QDebug operator<<(QDebug, const QwtSplinePolynomial&);

#endif

#endif

/*** End of inlined file: qwt_spline_polynomial.h ***/


/*** Start of inlined file: qwt_spline_parametrization.h ***/
#ifndef QWT_SPLINE_PARAMETRIZATION_H
#define QWT_SPLINE_PARAMETRIZATION_H


#include <qpoint.h>

/**
 * @brief Curve parametrization used for a spline interpolation
 *
 * Parametrization is the process of finding a parameter value for
 * each curve point - usually related to some physical quantity
 * ( distance, time ... ).
 *
 * Often accumulating the curve length is the intended way of parametrization,
 * but as the interpolated curve is not known in advance an approximation
 * needs to be used.
 *
 * The values are calculated by cumulating increments, that are provided
 * by QwtSplineParametrization. As the curve parameters need to be
 * montonically increasing, each increment need to be positive.
 *
 * - t[0] = 0;
 * - t[i] = t[i-1] + valueIncrement( point[i-1], p[i] );
 *
 * QwtSplineParametrization provides the most common used type of
 * parametrizations and offers an interface to inject custom implementations.
 *
 * @note The most relevant types of parametrization are trying to provide an
 *       approximation of the curve length.
 *
 * @sa QwtSpline::setParametrization()
 */
class QWT_EXPORT QwtSplineParametrization
{
public:
	//! Parametrization type
	enum Type
	{
		/*!
		   No parametrization: t[i] = x[i]
		   @sa valueIncrementX()
		 */
		ParameterX,

		/*!
		   No parametrization: t[i] = y[i]
		   @sa valueIncrementY()
		 */
		ParameterY,

		/*!
		   Uniform parametrization: t[i] = i;

		   A very fast parametrization, with good results, when the geometry
		   of the control points is somehow "equidistant". F.e. when
		   recording the position of a body, that is moving with constant
		   speed every n seconds.

		   @sa valueIncrementUniform()
		 */
		ParameterUniform,

		/*!
		   Parametrization using the chordal length between two control points

		   The chordal length is the most commonly used approximation for
		   the curve length.

		   @sa valueIncrementChordal()
		 */
		ParameterChordal,

		/*!
		   Centripetal parametrization

		   Based on the square root of the chordal length.

		   Its name stems from the physical observations regarding
		   the centripetal force, of a body moving along the curve.

		   @sa valueIncrementCentripetal()
		 */
		ParameterCentripetal,

		/*!
		   Parametrization using the manhattan length between two control points

		   Approximating the curve length by the manhattan length is faster
		   than the chordal length, but usually gives worse results.

		   @sa valueIncrementManhattan()
		 */
		ParameterManhattan
	};

	// Constructor with parametrization type
	explicit QwtSplineParametrization(int type);
	// Destructor
	virtual ~QwtSplineParametrization();

	// Get parametrization type
	int type() const;

	// Calculate parameter value increment for 2 points
	virtual double valueIncrement(const QPointF&, const QPointF&) const;

	static double valueIncrementX(const QPointF&, const QPointF&);
	static double valueIncrementY(const QPointF&, const QPointF&);
	static double valueIncrementUniform(const QPointF&, const QPointF&);
	static double valueIncrementChordal(const QPointF&, const QPointF&);
	static double valueIncrementCentripetal(const QPointF&, const QPointF&);
	static double valueIncrementManhattan(const QPointF&, const QPointF&);

private:
	const int m_type;
};

/**
 * @brief Calculate the ParameterX value increment for 2 points
 *
 * @param[in] point1 First point
 * @param[in] point2 Second point
 *
 * @return point2.x() - point1.x()
 */
inline double QwtSplineParametrization::valueIncrementX(const QPointF& point1, const QPointF& point2)
{
	return point2.x() - point1.x();
}

/**
 * @brief Calculate the ParameterY value increment for 2 points
 *
 * @param[in] point1 First point
 * @param[in] point2 Second point
 *
 * @return point2.y() - point1.y()
 */
inline double QwtSplineParametrization::valueIncrementY(const QPointF& point1, const QPointF& point2)
{
	return point2.y() - point1.y();
}

/**
 * @brief Calculate the ParameterUniform value increment
 *
 * @param[in] point1 First point
 * @param[in] point2 Second point
 *
 * @return 1.0
 */
inline double QwtSplineParametrization::valueIncrementUniform(const QPointF& point1, const QPointF& point2)
{
	Q_UNUSED(point1)
	Q_UNUSED(point2)

	return 1.0;
}

/**
 * @brief Calculate the ParameterChordal value increment for 2 points
 *
 * @param[in] point1 First point
 * @param[in] point2 Second point
 *
 * @return qSqrt( dx * dx + dy * dy )
 */
inline double QwtSplineParametrization::valueIncrementChordal(const QPointF& point1, const QPointF& point2)
{
	const double dx = point2.x() - point1.x();
	const double dy = point2.y() - point1.y();

	return std::sqrt(dx * dx + dy * dy);
}

/**
 * @brief Calculate the ParameterCentripetal value increment for 2 points
 *
 * @param[in] point1 First point
 * @param[in] point2 Second point
 *
 * @return The square root of a chordal increment
 */
inline double QwtSplineParametrization::valueIncrementCentripetal(const QPointF& point1, const QPointF& point2)
{
	return std::sqrt(valueIncrementChordal(point1, point2));
}

/**
 * @brief Calculate the ParameterManhattan value increment for 2 points
 *
 * @param[in] point1 First point
 * @param[in] point2 Second point
 *
 * @return | point2.x() - point1.x() | + | point2.y() - point1.y() |
 */
inline double QwtSplineParametrization::valueIncrementManhattan(const QPointF& point1, const QPointF& point2)
{
	return qAbs(point2.x() - point1.x()) + qAbs(point2.y() - point1.y());
}

#endif

/*** End of inlined file: qwt_spline_parametrization.h ***/


/*** Start of inlined file: qwt_spline_pleasing.h ***/
#ifndef QWT_SPLINE_PLEASING_H
#define QWT_SPLINE_PLEASING_H


/*** Start of inlined file: qwt_spline.h ***/
#ifndef QWT_SPLINE_H
#define QWT_SPLINE_H


class QwtSplineParametrization;
class QwtSplinePolynomial;
class QPainterPath;
class QLineF;
class QPolygonF;

#if QT_VERSION < 0x060000
template< typename T >
class QVector;
#endif

/**
 * @brief Base class for all splines
 *
 * A spline is a curve represented by a sequence of polynomials. Spline approximation
 * is the process of finding polynomials for a given set of points.
 * When the algorithm preserves the initial points it is called interpolating.
 *
 * Splines can be classified according to conditions of the polynomials that
 * are met at the start/endpoints of the pieces:
 *
 * - Geometric Continuity
 *   - G0: polynomials are joined
 *   - G1: first derivatives are proportional at the join point
 *         The curve tangents thus have the same direction, but not necessarily the
 *         same magnitude. i.e., C1'(1) = (a,b,c) and C2'(0) = (k*a, k*b, k*c).
 *   - G2: first and second derivatives are proportional at join point
 *
 * - Parametric Continuity
 *   - C0: curves are joined
 *   - C1: first derivatives equal
 *   - C2: first and second derivatives are equal
 *
 * Geometric continuity requires the geometry to be continuous, while parametric
 * continuity requires that the underlying parameterization be continuous as well.
 * Parametric continuity of order n implies geometric continuity of order n,
 * but not vice-versa.
 *
 * QwtSpline is the base class for spline approximations of any continuity.
 */
class QWT_EXPORT QwtSpline
{
public:
	/**
	 * @brief Boundary type specifying the spline at its endpoints
	 *
	 * @sa setBoundaryType(), boundaryType()
	 */
	enum BoundaryType
	{
		/**
		 * The polynomials at the start/endpoint depend on specific conditions
		 *
		 * @sa QwtSpline::BoundaryCondition
		 */
		ConditionalBoundaries,

		/**
		 * The polynomials at the start/endpoint are found by using
		 * imaginary additional points. Additional points at the end
		 * are found by translating points from the beginning or v.v.
		 */
		PeriodicPolygon,

		/**
		 * ClosedPolygon is similar to PeriodicPolygon beside, that
		 * the interpolation includes the connection between the last
		 * and the first control point.
		 *
		 * @note Only works for parametrizations, where the parameter increment
		 *      for the the final closing line is positive.
		 *      This excludes QwtSplineParametrization::ParameterX and
		 *      QwtSplineParametrization::ParameterY
		 */

		ClosedPolygon
	};

	/**
	 * @brief position of a boundary condition
	 * @sa boundaryCondition(), boundaryValue()
	 */
	enum BoundaryPosition
	{
		//! the condition is at the beginning of the polynomial
		AtBeginning,

		//! the condition is at the end of the polynomial
		AtEnd
	};

	/**
	 * @brief Boundary condition
	 *
	 * A spline algorithm calculates polynomials by looking
	 * a couple of points back/ahead ( locality() ). At the ends
	 * additional rules are necessary to compensate the missing
	 * points.
	 *
	 * @sa boundaryCondition(), boundaryValue()
	 * @sa QwtSplineC2::BoundaryConditionC2
	 */
	enum BoundaryCondition
	{
		/**
		 * The first derivative at the end point is given
		 * @sa boundaryValue()
		 */
		Clamped1,

		/**
		 * The second derivative at the end point is given
		 *
		 * @sa boundaryValue()
		 * @note a condition having a second derivative of 0
		 *      is also called "natural".
		 */
		Clamped2,

		/**
		 * The third derivative at the end point is given
		 *
		 * @sa boundaryValue()
		 * @note a condition having a third derivative of 0
		 *      is also called "parabolic runout".
		 */
		Clamped3,

		/**
		 * The first derivate at the endpoint is related to the first derivative
		 * at its neighbour by the boundary value. F,e when the boundary
		 * value at the end is 1.0 then the slope at the last 2 points is
		 * the same.
		 *
		 * @sa boundaryValue().
		 */
		LinearRunout
	};

	//! Constructor
	QwtSpline();
	//! Destructor
	virtual ~QwtSpline();

	//! Set parametrization by type
	void setParametrization(int type);
	//! Set parametrization object
	void setParametrization(QwtSplineParametrization*);
	//! Get parametrization
	const QwtSplineParametrization* parametrization() const;

	//! Set boundary type
	void setBoundaryType(BoundaryType);
	//! Get boundary type
	BoundaryType boundaryType() const;

	//! Set boundary value
	void setBoundaryValue(BoundaryPosition, double value);
	//! Get boundary value
	double boundaryValue(BoundaryPosition) const;

	//! Set boundary condition
	void setBoundaryCondition(BoundaryPosition, int condition);
	//! Get boundary condition
	int boundaryCondition(BoundaryPosition) const;

	//! Set boundary conditions for both ends
	void setBoundaryConditions(int condition, double valueBegin = 0.0, double valueEnd = 0.0);

	//! Get polygon approximation with tolerance
	virtual QPolygonF polygon(const QPolygonF&, double tolerance) const;
	//! Get painter path from polygon (pure virtual)
	virtual QPainterPath painterPath(const QPolygonF&) const = 0;

	//! Get locality (number of points used for calculation)
	virtual uint locality() const;

private:
	QwtSpline(const QwtSpline&)            = delete;
	QwtSpline& operator=(const QwtSpline&) = delete;

	QWT_DECLARE_PRIVATE(QwtSpline)
};

/**
 * @brief Base class for spline interpolation
 *
 * Spline interpolation is the process of interpolating a set of points
 * piecewise with polynomials. The initial set of points is preserved.
 */
class QWT_EXPORT QwtSplineInterpolating : public QwtSpline
{
public:
	QwtSplineInterpolating();
	~QwtSplineInterpolating() override;

	virtual QPolygonF equidistantPolygon(const QPolygonF&, double distance, bool withNodes) const;

	virtual QPolygonF polygon(const QPolygonF&, double tolerance) const override;

	virtual QPainterPath painterPath(const QPolygonF&) const override;
	virtual QVector< QLineF > bezierControlLines(const QPolygonF&) const = 0;

private:
	QwtSplineInterpolating(const QwtSplineInterpolating&)            = delete;
	QwtSplineInterpolating& operator=(const QwtSplineInterpolating&) = delete;
};

/**
 * @brief Base class for spline interpolations with G1 (first order geometric) continuity
 *
 * Provides first order geometric continuity (G1) between adjoining curves.
 */
class QWT_EXPORT QwtSplineG1 : public QwtSplineInterpolating
{
public:
	QwtSplineG1();
	~QwtSplineG1() override;
};

/**
 * @brief Base class for spline interpolations with C1 (first order parametric) continuity
 *
 * All interpolations with C1 continuity are based on rules for finding
 * the first derivative at some control points.
 *
 * For non-parametric splines those points are the curve points, while
 * for parametric splines the calculation is done twice using a parameter value t.
 *
 * @sa QwtSplineParametrization
 */
class QWT_EXPORT QwtSplineC1 : public QwtSplineG1
{
public:
	QwtSplineC1();
	~QwtSplineC1() override;

	virtual QPainterPath painterPath(const QPolygonF&) const override;
	virtual QVector< QLineF > bezierControlLines(const QPolygonF&) const override;

	virtual QPolygonF equidistantPolygon(const QPolygonF&, double distance, bool withNodes) const override;

	// these methods are the non parametric part
	virtual QVector< QwtSplinePolynomial > polynomials(const QPolygonF&) const;
	virtual QVector< double > slopes(const QPolygonF&) const = 0;

	virtual double slopeAtBeginning(const QPolygonF&, double slopeNext) const;
	virtual double slopeAtEnd(const QPolygonF&, double slopeBefore) const;
};

/**
 * @brief Base class for spline interpolations with C2 (second order parametric) continuity
 *
 * All interpolations with C2 continuity are based on rules for finding
 * the second derivative at some control points.
 *
 * For non-parametric splines those points are the curve points, while
 * for parametric splines the calculation is done twice using a parameter value t.
 *
 * @sa QwtSplineParametrization
 */
class QWT_EXPORT QwtSplineC2 : public QwtSplineC1
{
public:
	/*!
	   Boundary condition that requires C2 continuity

	   @sa QwtSpline::boundaryCondition, QwtSpline::BoundaryCondition
	 */
	enum BoundaryConditionC2
	{
		/*!
		   The second derivate at the endpoint is related to the second derivatives
		   at the 2 neighbours: cv[0] := 2.0 * cv[1] - cv[2].

		   @note boundaryValue() is ignored
		 */
		CubicRunout = LinearRunout + 1,

		/*!
		   The 3rd derivate at the endpoint matches the 3rd derivate at its neighbours.
		   Or in other words: the first/last curve segment extents the polynomial of its
		   neighboured polynomial

		   @note boundaryValue() is ignored
		 */
		NotAKnot
	};

	QwtSplineC2();
	~QwtSplineC2() override;

	virtual QPainterPath painterPath(const QPolygonF&) const override;
	virtual QVector< QLineF > bezierControlLines(const QPolygonF&) const override;

	virtual QPolygonF equidistantPolygon(const QPolygonF&, double distance, bool withNodes) const override;

	// calculating the parametric equations
	virtual QVector< QwtSplinePolynomial > polynomials(const QPolygonF&) const override;
	virtual QVector< double > slopes(const QPolygonF&) const override;
	virtual QVector< double > curvatures(const QPolygonF&) const = 0;
};

#endif

/*** End of inlined file: qwt_spline.h ***/

/**
 * @brief A spline with G1 continuity
 *
 * QwtSplinePleasing is some sort of cardinal spline, with
 * non C1 continuous extra rules for narrow angles. It has a locality of 2.
 *
 * @note The algorithm is the one offered by a popular office package.
 */
class QWT_EXPORT QwtSplinePleasing : public QwtSplineG1
{
public:
	// Constructor
	QwtSplinePleasing();
	// Destructor
	~QwtSplinePleasing() override;

	// Get locality (number of points used for calculation)
	virtual uint locality() const override;

	// Get painter path from polygon
	virtual QPainterPath painterPath(const QPolygonF&) const override;
	// Get Bezier control lines
	virtual QVector< QLineF > bezierControlLines(const QPolygonF&) const override;
};

#endif

/*** End of inlined file: qwt_spline_pleasing.h ***/


/*** Start of inlined file: qwt_spline_basis.h ***/
#ifndef QWT_SPLINE_BASIS_H
#define QWT_SPLINE_BASIS_H


/**
 * @brief An approximation using a basis spline
 *
 * QwtSplineBasis approximates a set of points by a polynomials with C2 continuity
 * ( = first and second derivatives are equal ) at the end points.
 *
 * The end points of the spline do not match the original points.
 */
class QWT_EXPORT QwtSplineBasis : public QwtSpline
{
public:
	//! Constructor
	QwtSplineBasis();
	//! Destructor
	~QwtSplineBasis() override;

	//! Get painter path from polygon
	virtual QPainterPath painterPath(const QPolygonF&) const override;
	//! Get locality (always 2)
	virtual uint locality() const override;
};

#endif

/*** End of inlined file: qwt_spline_basis.h ***/


/*** Start of inlined file: qwt_spline_cubic.h ***/
#ifndef QWT_SPLINE_CUBIC_H
#define QWT_SPLINE_CUBIC_H


/**
 * @brief A cubic spline
 *
 * A cubic spline is a spline with C2 continuity at all control points.
 * It is a non local spline, where a modification of one control point
 * affects the whole spline.
 *
 * The implementation is based on the equation system of the
 * second derivatives M(x) of the control points P(x).
 *
 * QwtSplineCubic offers several algorithms for finding M(x), that
 * are selected by setBoundaryType().
 *
 * The default setting is a "natural spline" having M(x0) = M(xn) = 0.
 *
 * @sa QwtSpline::BoundaryType
 */
class QWT_EXPORT QwtSplineCubic : public QwtSplineC2
{
public:
	//! Constructor
	QwtSplineCubic();
	//! Destructor
	~QwtSplineCubic() override;

	//! Get locality (always 0 - non-local)
	virtual uint locality() const override;

	//! Get painter path from polygon
	virtual QPainterPath painterPath(const QPolygonF&) const override;
	//! Get Bezier control lines
	virtual QVector< QLineF > bezierControlLines(const QPolygonF& points) const override;

	//! Get polynomials from polygon
	virtual QVector< QwtSplinePolynomial > polynomials(const QPolygonF&) const override;
	//! Get slopes at control points
	virtual QVector< double > slopes(const QPolygonF&) const override;
	//! Get curvatures at control points
	virtual QVector< double > curvatures(const QPolygonF&) const override;

private:
	QWT_DECLARE_PRIVATE(QwtSplineCubic)
};

#endif

/*** End of inlined file: qwt_spline_cubic.h ***/


/*** Start of inlined file: qwt_spline_local.h ***/
#ifndef QWT_SPLINE_LOCAL_H
#define QWT_SPLINE_LOCAL_H


/**
 * @brief A spline with C1 continuity
 *
 * QwtSplineLocal offers several standard algorithms for interpolating
 * a curve with polynomials having C1 continuity at the control points.
 * All algorithms are local in a sense, that changing one control point
 * only few polynomials.
 */
class QWT_EXPORT QwtSplineLocal : public QwtSplineC1
{
public:
	/**
	 * @brief Spline interpolation type
	 *
	 * All type of spline interpolations are lightweight algorithms
	 * calculating the slopes at a point by looking 1 or 2 points back
	 * and ahead.
	 */
	enum Type
	{
		/**
		 * A cardinal spline
		 *
		 * The cardinal spline interpolation is a very cheap calculation with
		 * a locality of 1.
		 */
		Cardinal,

		/**
		 * Parabolic blending is a cheap calculation with a locality of 1. Sometimes
		 * it is also called Cubic Bessel interpolation.
		 */
		ParabolicBlending,

		/**
		 * The algorithm of H.Akima is a calculation with a locality of 2.
		 */
		Akima,

		/**
		 * Piecewise Cubic Hermite Interpolating Polynomial (PCHIP) is an algorithm
		 * that is popular because of being offered by MATLAB.
		 *
		 * It preserves the shape of the data and respects monotonicity. It has a
		 * locality of 1.
		 */
		PChip
	};

	//! Constructor with spline type
	explicit QwtSplineLocal(Type type);
	//! Destructor
	~QwtSplineLocal() override;

	//! Get spline type
	Type type() const;

	//! Get locality (number of points used for calculation)
	virtual uint locality() const override;

	//! Get painter path from polygon
	virtual QPainterPath painterPath(const QPolygonF&) const override;
	//! Get Bezier control lines
	virtual QVector< QLineF > bezierControlLines(const QPolygonF&) const override;

	//! Get polynomials from polygon
	virtual QVector< QwtSplinePolynomial > polynomials(const QPolygonF&) const override;
	//! Get slopes at control points
	virtual QVector< double > slopes(const QPolygonF&) const override;

private:
	const Type m_type;
};

#endif

/*** End of inlined file: qwt_spline_local.h ***/


/*** Start of inlined file: qwt_spline_curve_fitter.h ***/
#ifndef QWT_SPLINE_CURVE_FITTER_H
#define QWT_SPLINE_CURVE_FITTER_H

class QwtSpline;

/**
 * @brief A curve fitter using a spline interpolation
 *
 * The default setting for the spline is a cardinal spline with
 * uniform parametrization.
 *
 * @sa QwtSpline, QwtSplineLocal
 */
class QWT_EXPORT QwtSplineCurveFitter : public QwtCurveFitter
{
public:
	// Constructor
	QwtSplineCurveFitter();
	// Destructor
	~QwtSplineCurveFitter() override;

	// Set spline
	void setSpline(QwtSpline*);

	// Get spline (const version)
	const QwtSpline* spline() const;
	// Get spline (non-const version)
	QwtSpline* spline();

	// Fit curve to polygon
	virtual QPolygonF fitCurve(const QPolygonF&) const override;
	// Fit curve path to polygon
	virtual QPainterPath fitCurvePath(const QPolygonF&) const override;

private:
	QwtSpline* m_spline;
};

#endif

/*** End of inlined file: qwt_spline_curve_fitter.h ***/


/*** Start of inlined file: qwt_date_scale_draw.h ***/
#ifndef QWT_DATE_SCALE_DRAW_H
#define QWT_DATE_SCALE_DRAW_H



/**
 * @brief A class for drawing datetime scales
 * @details QwtDateScaleDraw displays values as datetime labels.
 *          The format of the labels depends on the alignment of
 *          the major tick labels.
 *
 *          The default format strings are:
 *          - Millisecond: "hh:mm:ss:zzz\nddd dd MMM yyyy"
 *          - Second: "hh:mm:ss\nddd dd MMM yyyy"
 *          - Minute: "hh:mm\nddd dd MMM yyyy"
 *          - Hour: "hh:mm\nddd dd MMM yyyy"
 *          - Day: "ddd dd MMM yyyy"
 *          - Week: "Www yyyy"
 *          - Month: "MMM yyyy"
 *          - Year: "yyyy"
 *
 *          The format strings can be modified using setDateFormat()
 *          or individually for each tick label by overloading dateFormatOfDate().
 *
 *          Usually QwtDateScaleDraw is used in combination with
 *          QwtDateScaleEngine, that calculates scales for datetime intervals.
 * @sa QwtDateScaleEngine, QwtPlot::setAxisScaleDraw()
 *
 */
class QWT_EXPORT QwtDateScaleDraw : public QwtScaleDraw
{
public:
	/// Constructor with time specification
	explicit QwtDateScaleDraw(Qt::TimeSpec timeSpec = Qt::LocalTime);

	/// Destructor
	~QwtDateScaleDraw() override;

	/// Set the default format string for a datetime interval type
	void setDateFormat(QwtDate::IntervalType, const QString&);

	/// Get the default format string for a datetime interval type
	QString dateFormat(QwtDate::IntervalType) const;

	/// Set the time specification used for the tick labels
	void setTimeSpec(Qt::TimeSpec);

	/// Get the time specification used for the tick labels
	Qt::TimeSpec timeSpec() const;

	/// Set the offset in seconds from Coordinated Universal Time
	void setUtcOffset(int seconds);

	/// Get the offset in seconds from Coordinated Universal Time
	int utcOffset() const;

	/// Set how to identify the first week of a year
	void setWeek0Type(QwtDate::Week0Type);

	/// Get how to identify the first week of a year
	QwtDate::Week0Type week0Type() const;

	/// Convert a value into its representing label
	virtual QwtText label(double) const override;

	/// Translate a double value into a QDateTime object
	QDateTime toDateTime(double) const;

protected:
	virtual QwtDate::IntervalType intervalType(const QwtScaleDiv&) const;

	virtual QString dateFormatOfDate(const QDateTime&, QwtDate::IntervalType) const;

private:
	QWT_DECLARE_PRIVATE(QwtDateScaleDraw)
};

#endif

/*** End of inlined file: qwt_date_scale_draw.h ***/


/*** Start of inlined file: qwt_date_scale_engine.h ***/
#ifndef QWT_DATE_SCALE_ENGINE_H
#define QWT_DATE_SCALE_ENGINE_H


/**
 * @brief A scale engine for date/time values
 * @details QwtDateScaleEngine builds scales from time intervals.
 *          Together with QwtDateScaleDraw it can be used for
 *          axes according to date/time values.
 *
 *          Years, months, weeks, days, hours and minutes are organized
 *          in steps with non constant intervals. QwtDateScaleEngine
 *          classifies intervals and aligns the boundaries and tick positions
 *          according to this classification.
 *
 *          QwtDateScaleEngine supports representations depending
 *          on Qt::TimeSpec specifications. The valid range for scales
 *          is limited by the range of QDateTime, that differs
 *          between Qt4 and Qt5.
 *
 *          Datetime values are expected as the number of milliseconds since
 *          1970-01-01T00:00:00 Universal Coordinated Time - also known
 *          as "The Epoch", that can be converted to QDateTime using
 *          QwtDate::toDateTime().
 * @sa QwtDate, QwtPlot::setAxisScaleEngine(), QwtAbstractScale::setScaleEngine()
 *
 */
class QWT_EXPORT QwtDateScaleEngine : public QwtLinearScaleEngine
{
public:
	/// Constructor with time specification
	explicit QwtDateScaleEngine(Qt::TimeSpec = Qt::LocalTime);

	/// Destructor
	~QwtDateScaleEngine() override;

	/// Set the time specification used by the engine
	void setTimeSpec(Qt::TimeSpec);

	/// Get the time specification used by the engine
	Qt::TimeSpec timeSpec() const;

	/// Set the offset in seconds from Coordinated Universal Time
	void setUtcOffset(int seconds);

	/// Get the offset in seconds from Coordinated Universal Time
	int utcOffset() const;

	/// Set how to identify the first week of a year
	void setWeek0Type(QwtDate::Week0Type);

	/// Get how to identify the first week of a year
	QwtDate::Week0Type week0Type() const;

	/// Set upper limit for the number of weeks
	void setMaxWeeks(int);

	/// Get upper limit for the number of weeks
	int maxWeeks() const;

	/// Align and divide an interval
	virtual void autoScale(int maxNumSteps, double& x1, double& x2, double& stepSize) const override;

	/// Calculate a scale division for a date/time interval
	virtual QwtScaleDiv
	divideScale(double x1, double x2, int maxMajorSteps, int maxMinorSteps, double stepSize = 0.0) const override;

	/// Classification of a date/time interval division
	virtual QwtDate::IntervalType intervalType(const QDateTime&, const QDateTime&, int maxSteps) const;

	/// Translate a double value into a QDateTime object
	QDateTime toDateTime(double) const;

protected:
	virtual QDateTime alignDate(const QDateTime&, double stepSize, QwtDate::IntervalType, bool up) const;

private:
	QwtScaleDiv
	buildScaleDiv(const QDateTime&, const QDateTime&, int maxMajorSteps, int maxMinorSteps, QwtDate::IntervalType) const;

private:
	QWT_DECLARE_PRIVATE(QwtDateScaleEngine)
};

#endif

/*** End of inlined file: qwt_date_scale_engine.h ***/


/*** Start of inlined file: qwt_round_scale_draw.h ***/
#ifndef QWT_ROUND_SCALE_DRAW_H
#define QWT_ROUND_SCALE_DRAW_H


#include <qpoint.h>

/**
 * @brief A class for drawing round scales
 * @details QwtRoundScaleDraw can be used to draw round scales.
 *          The circle segment can be adjusted by setAngleRange().
 *          The geometry of the scale can be specified with moveCenter() and setRadius().
 *
 *          After a scale division has been specified as a QwtScaleDiv object
 *          using QwtAbstractScaleDraw::setScaleDiv(const QwtScaleDiv &s),
 *          the scale can be drawn with the QwtAbstractScaleDraw::draw() member.
 */

class QWT_EXPORT QwtRoundScaleDraw : public QwtAbstractScaleDraw
{
public:
	/// Constructor
	QwtRoundScaleDraw();
	/// Destructor
	~QwtRoundScaleDraw() override;

	/// Set the radius
	void setRadius(double radius);
	/// @return the radius
	double radius() const;

	/// Move the center
	void moveCenter(double x, double y);
	/// Move the center
	void moveCenter(const QPointF&);
	/// @return the center
	QPointF center() const;

	/// Set the angle range
	void setAngleRange(double angle1, double angle2);

	virtual double extent(const QFont&) const override;

protected:
	virtual void drawTick(QPainter*, double value, double len) const override;

	virtual void drawBackbone(QPainter*) const override;

	virtual void drawLabel(QPainter*, double value) const override;

private:
	QWT_DECLARE_PRIVATE(QwtRoundScaleDraw)
};

/// Move the center of the scale draw, leaving the radius unchanged
inline void QwtRoundScaleDraw::moveCenter(double x, double y)
{
	moveCenter(QPointF(x, y));
}

#endif

/*** End of inlined file: qwt_round_scale_draw.h ***/


/*** Start of inlined file: qwt_text_scale_draw.h ***/
#ifndef QWT_TEXT_SCALE_DRAW_H
#define QWT_TEXT_SCALE_DRAW_H


class QString;
template< class Key, class T >
class QMap;

/**
 * @brief A scale draw that maps values to arbitrary text labels
 * @details QwtTextScaleDraw displays user-defined text labels at specific
 *          numeric tick positions. It keeps a map from double values to
 *          strings and returns the matching string for each major tick
 *          value, so a linear axis can show category text (e.g. "Mon",
 *          "Tue", "Wed") instead of numbers.
 *
 *          The numeric tick positions are controlled by the scale engine
 *          and the QwtScaleDiv like a plain QwtScaleDraw. Only the label
 *          text is replaced through the value-to-string map. Values that
 *          do not match any key produce an empty label.
 *
 *          Usually the scale draw is combined with an explicit QwtScaleDiv
 *          whose major ticks match the map keys.
 * @code
 *          QMap< double, QString > labels;
 *          labels.insert(0.0, "Mon");
 *          labels.insert(1.0, "Tue");
 *          labels.insert(2.0, "Wed");
 *          plot->setAxisScaleDraw(QwtPlot::xBottom, new QwtTextScaleDraw(labels));
 * @endcode
 * @sa QwtScaleDraw, QwtPlot::setAxisScaleDraw()
 */
class QWT_EXPORT QwtTextScaleDraw : public QwtScaleDraw
{
public:
	// Constructs an empty text scale draw (no labels are displayed)
	explicit QwtTextScaleDraw();

	// Constructs a text scale draw with a custom value-to-label map
	explicit QwtTextScaleDraw(const QMap< double, QString >& map);

	// Destructor
	~QwtTextScaleDraw() override;

	// Sets the map that maps numeric values to text labels
	void setLabelMap(const QMap< double, QString >& map);

	// Returns the map that maps numeric values to text labels
	QMap< double, QString > labelMap() const;

	// Returns the label for a given value by looking up the label map
	virtual QwtText label(double value) const override;

private:
	QWT_DECLARE_PRIVATE(QwtTextScaleDraw)
};

#endif

/*** End of inlined file: qwt_text_scale_draw.h ***/


/*** Start of inlined file: qwt_point_mapper.h ***/
#ifndef QWT_POINT_MAPPER_H
#define QWT_POINT_MAPPER_H


class QwtScaleMap;
template< typename T >
class QwtSeriesData;
class QPolygonF;
class QPointF;
class QRectF;
class QPolygon;
class QPen;
class QImage;

/**
 * @brief A helper class for translating a series of points
 *
 * @details QwtPointMapper is a collection of methods and optimizations
 *          for translating a series of points into paint device coordinates.
 *          It is used by QwtPlotCurve but might also be useful for
 *          similar plot items displaying a QwtSeriesData<QPointF>.
 *
 */
class QWT_EXPORT QwtPointMapper
{
public:
	/**
	 * @brief Flags affecting the transformation process
	 * @sa setFlag(), setFlags()
	 *
	 */
	enum TransformationFlag
	{
		//! Round points to the device pixel grid ( see devicePixelRatio() )
		RoundPoints = 0x01,

		//! Try to remove points, that are translated to the same position
		WeedOutPoints = 0x02,

		/**
		 * @brief An even more aggressive weeding algorithm
		 *
		 * @details An even more aggressive weeding algorithm, that can be used in toPolygon().
		 *          A consecutive chunk of points being mapped to the same x coordinate is reduced to 4 points:
		 *          - first point
		 *          - point with the minimum y coordinate
		 *          - point with the maximum y coordinate
		 *          - last point
		 *
		 *          In the worst case (first and last points are never one of the extremes)
		 *          the number of points will be 4 times the width.
		 *          As the algorithm is fast it can be used inside of a polyline render cycle.
		 *
		 */
		WeedOutIntermediatePoints = 0x04,

		/**
		 * @brief Pixel-column based downsampling
		 *
		 * @details Allocates a bin array indexed by device pixel column
		 *          ( see devicePixelRatio() ) and stores first/min/max/last Y
		 *          per column. Output is at most 4 points per column.
		 *          Requires a valid boundingRect() to determine the canvas width.
		 *          Overrides WeedOutIntermediatePoints when both are set.
		 */
		PixelColumnReduce = 0x08,

		/**
		 * @brief Largest-Triangle-Three-Buckets (LTTB) downsampling with extreme guard
		 *
		 * @details Divides the visible data into equal-count buckets and keeps
		 *          the sample of each bucket, that forms the largest triangle
		 *          with the previously selected point and the average of the
		 *          next bucket. The first and last sample are always kept.
		 *          Target bucket count is 4 * boundingRect() width in device
		 *          pixels ( see devicePixelRatio() ). Every bucket's y-minimum
		 *          and y-maximum are recorded as well; an extreme that deviates
		 *          by more than one device pixel from the base polyline of the
		 *          neighboring selected points is inserted in sample order.
		 *          Global visible extremes are prioritized. At most
		 *          max( 2, xPixels ) extra points are added, so the output is
		 *          bounded by 4 * xPixels + max( 2, xPixels ).
		 *          Overrides WeedOutIntermediatePoints when both are set.
		 */
		LTTBReduce = 0x20,

		/**
		 * @brief MinMax bucket downsampling
		 *
		 * @details Divides the visible data into equal-count buckets and keeps
		 *          the min-Y and max-Y point from each bucket. Target bucket count
		 *          is derived from boundingRect() width in device pixels
		 *          ( see devicePixelRatio() ).
		 *          Overrides WeedOutIntermediatePoints when both are set.
		 */
		MinMaxReduce = 0x10,

		/**
		 * @brief Adaptive column reduce downsampling
		 *
		 * @details Single pass O(n) reduction combining a density gate with an
		 *          ordered vertical tolerance selection, all pixel quantities
		 *          in device pixels ( see devicePixelRatio() ):
		 *
		 *          - When the visible samples are not denser than 2 points per
		 *            device pixel column the data is mapped 1:1 without any
		 *            reduction, so zooming in always restores full fidelity.
		 *          - Otherwise the samples are clustered by device pixel column.
		 *            Inside a cluster the first sample, every sample whose mapped
		 *            y differs by at least 1 device pixel from the last kept
		 *            sample and the last sample are kept - in their original
		 *            order and at their real sub pixel coordinates. In contrast
		 *            to the min/max envelope per column ( PixelColumnReduce )
		 *            ramps stay ramps instead of degenerating into a 1px
		 *            staircase of vertical strokes and horizontal steps.
		 *          - When this selection of a cluster would emit more than
		 *            K = 4 + ( cluster y span in device pixels ) points
		 *            ( high frequency noise inside one column ) the cluster
		 *            falls back to an ordered first/min/max/last quadruple,
		 *            so the output per column is bounded by K + 1 points.
		 *
		 *          The deviation from the original curve is bounded by 1 device
		 *          pixel vertically and one column horizontally, visible
		 *          features of at least 1 device pixel ( including in-column
		 *          extrema and spikes ) are kept in sample order. For smooth
		 *          data the output size is roughly the vertical pixel travel.
		 *          This is not a fixed multiple of the canvas width: multi-peak
		 *          or high frequency data can produce many more points, and
		 *          more rasterization time, than the default LTTBReduce. Use
		 *          AdaptiveColumnReduce for oversampled smooth spectra where
		 *          the best fidelity is worth that data-dependent cost, and
		 *          LTTBReduce / MinMaxReduce when the output budget must have a
		 *          hard upper bound.
		 *
		 *          Overrides all other reduction flags when set.
		 */
		AdaptiveColumnReduce = 0x40
	};

	Q_DECLARE_FLAGS(TransformationFlags, TransformationFlag)

	// Constructor
	QwtPointMapper();
	// Destructor
	~QwtPointMapper();

	// Set the transformation flags
	void setFlags(TransformationFlags);
	// Get the transformation flags
	TransformationFlags flags() const;

	// Set or clear a transformation flag
	void setFlag(TransformationFlag, bool on = true);
	// Test if a transformation flag is set
	bool testFlag(TransformationFlag) const;

	// Set the bounding rectangle for mapping
	void setBoundingRect(const QRectF&);
	// Get the bounding rectangle
	QRectF boundingRect() const;

	// Set the device pixel ratio of the target paint device
	void setDevicePixelRatio(qreal ratio);
	// Get the device pixel ratio of the target paint device
	qreal devicePixelRatio() const;

	// Translate a series of points into a QPolygonF
	QPolygonF
	toPolygonF(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QwtSeriesData< QPointF >* series, int from, int to) const;

	// Translate a series of points into a QPolygon
	QPolygon
	toPolygon(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QwtSeriesData< QPointF >* series, int from, int to) const;

	// Translate a series of points into a QPolygon (scattered points)
	QPolygon
	toPoints(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QwtSeriesData< QPointF >* series, int from, int to) const;

	// Translate a series of points into a QPolygonF (scattered points)
	QPolygonF
	toPointsF(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QwtSeriesData< QPointF >* series, int from, int to) const;

	// Translate a series into a QImage
	QImage toImage(const QwtScaleMap& xMap,
				   const QwtScaleMap& yMap,
				   const QwtSeriesData< QPointF >* series,
				   int from,
				   int to,
				   const QPen&,
				   bool antialiased,
				   uint numThreads) const;

private:
	QwtPointMapper(const QwtPointMapper&)            = delete;
	QwtPointMapper& operator=(const QwtPointMapper&) = delete;

	QWT_DECLARE_PRIVATE(QwtPointMapper)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPointMapper::TransformationFlags)

#endif

/*** End of inlined file: qwt_point_mapper.h ***/


/*** Start of inlined file: qwt_dial_needle.h ***/
#ifndef QWT_DIAL_NEEDLE_H
#define QWT_DIAL_NEEDLE_H

#include <qpalette.h>

class QPainter;

/**
 * @brief Base class for needles that can be used in a QwtDial
 * @details QwtDialNeedle is a pointer that indicates a value by pointing
 *          to a specific direction.
 * @sa QwtDial, QwtCompass
 */

class QWT_EXPORT QwtDialNeedle
{
public:
	/// Constructor
	QwtDialNeedle();
	/// Destructor
	virtual ~QwtDialNeedle();

	/// Set the palette for the needle
	virtual void setPalette(const QPalette&);
	/// Return the palette of the needle
	const QPalette& palette() const;

	/// Set flat style
	void setFlatStyle(bool);
	/// Return flat style
	bool flatStyle() const;

	/// Draw the needle
	virtual void
	draw(QPainter*, const QPointF& center, double length, double direction, QPalette::ColorGroup = QPalette::Active) const;

protected:
	/*!
	   @brief Draw the needle

	   The origin of the needle is at position (0.0, 0.0 )
	   pointing in direction 0.0 ( = east ).

	   The painter is already initialized with translation and
	   rotation.

	   @param painter Painter
	   @param length Length of the needle
	   @param colorGroup Color group, used for painting

	   @sa setPalette(), palette()
	 */
	virtual void drawNeedle(QPainter* painter, double length, QPalette::ColorGroup colorGroup) const = 0;

	virtual void drawKnob(QPainter*, double width, const QBrush&, bool sunken) const;

protected:
	QPalette m_palette;
	bool m_flatStyle;

private:
	QwtDialNeedle(const QwtDialNeedle&)            = delete;
	QwtDialNeedle& operator=(const QwtDialNeedle&) = delete;
};

/**
 * @brief A needle for dial widgets
 * @details The following colors are used:
 *          - QPalette::Mid: Pointer
 *          - QPalette::Base: Knob
 * @sa QwtDial, QwtCompass
 */

class QWT_EXPORT QwtDialSimpleNeedle : public QwtDialNeedle
{
public:
	/**
	 * @brief Style of the needle
	 */
	enum Style
	{
		// Arrow style
		Arrow,

		// A straight line from the center
		Ray
	};

	/// Constructor
	QwtDialSimpleNeedle(Style, bool hasKnob = true, const QColor& mid = Qt::gray, const QColor& base = Qt::darkGray);

	/// Set the width of the needle
	void setWidth(double width);
	/// Return the width of the needle
	double width() const;

protected:
	virtual void drawNeedle(QPainter*, double length, QPalette::ColorGroup) const override;

private:
	Style m_style;
	bool m_hasKnob;
	double m_width;
};

/**
 * @brief A magnet needle for compass widgets
 * @details A magnet needle points to two opposite directions indicating
 *          north and south.
 *          The following colors are used:
 *          - QPalette::Light: Used for pointing south
 *          - QPalette::Dark: Used for pointing north
 *          - QPalette::Base: Knob (ThinStyle only)
 * @sa QwtDial, QwtCompass
 */

class QWT_EXPORT QwtCompassMagnetNeedle : public QwtDialNeedle
{
public:
	/**
	 * @brief Style of the needle
	 */
	enum Style
	{
		// A needle with a triangular shape
		TriangleStyle,

		// A thin needle
		ThinStyle
	};

	/// Constructor
	QwtCompassMagnetNeedle(Style = TriangleStyle, const QColor& light = Qt::white, const QColor& dark = Qt::red);

protected:
	virtual void drawNeedle(QPainter*, double length, QPalette::ColorGroup) const override;

private:
	Style m_style;
};

/**
 * @brief An indicator for the wind direction
 * @details QwtCompassWindArrow shows the direction where the wind comes from.
 *          The following colors are used:
 *          - QPalette::Light: Used for Style1, or the light half of Style2
 *          - QPalette::Dark: Used for the dark half of Style2
 * @sa QwtDial, QwtCompass
 */

class QWT_EXPORT QwtCompassWindArrow : public QwtDialNeedle
{
public:
	/**
	 * @brief Style of the arrow
	 */
	enum Style
	{
		// A needle pointing to the center
		Style1,

		// A needle pointing to the center
		Style2
	};

	/// Constructor
	QwtCompassWindArrow(Style, const QColor& light = Qt::white, const QColor& dark = Qt::gray);

protected:
	virtual void drawNeedle(QPainter*, double length, QPalette::ColorGroup) const override;

private:
	Style m_style;
};

#endif

/*** End of inlined file: qwt_dial_needle.h ***/


/*** Start of inlined file: qwt_dial.h ***/
#ifndef QWT_DIAL_H
#define QWT_DIAL_H


#include <qframe.h>
#include <qpalette.h>

class QwtDialNeedle;
class QwtRoundScaleDraw;
class QwtAbstractScaleDraw;

/**
 * @brief QwtDial class provides a rounded range control
 * @details QwtDial is intended as base class for dial widgets like
 *          speedometers, compass widgets, clocks...
 *          A dial contains a scale and a needle indicating the current value
 *          of the dial. Depending on Mode one of them is fixed and the
 *          other is rotating. If not isReadOnly() the
 *          dial can be rotated by dragging the mouse or using keyboard inputs
 *          (see QwtAbstractSlider::keyPressEvent()). A dial might be wrapping, what means
 *          a rotation below/above one limit continues on the other limit (f.e compass).
 *          The scale might cover any arc of the dial, its values are related to
 *          the origin() of the dial.
 *          Often dials have to be updated very often according to values from external
 *          devices. For these high refresh rates QwtDial caches as much as possible.
 *          For derived classes it might be necessary to clear these caches manually
 *          according to attribute changes using invalidateCache().
 * @sa QwtCompass, QwtAnalogClock, QwtDialNeedle
 * @note The controls and dials examples shows different types of dials.
 * @note QDial is more similar to QwtKnob than to QwtDial
 */

class QWT_EXPORT QwtDial : public QwtAbstractSlider
{
	Q_OBJECT

	Q_ENUMS(Shadow Mode Direction)

	Q_PROPERTY(int lineWidth READ lineWidth WRITE setLineWidth)
	Q_PROPERTY(Shadow frameShadow READ frameShadow WRITE setFrameShadow)
	Q_PROPERTY(Mode mode READ mode WRITE setMode)
	Q_PROPERTY(double origin READ origin WRITE setOrigin)
	Q_PROPERTY(double minScaleArc READ minScaleArc WRITE setMinScaleArc)
	Q_PROPERTY(double maxScaleArc READ maxScaleArc WRITE setMaxScaleArc)

public:
	/**
	 * @brief Frame shadow
	 * @details Unfortunately it is not possible to use QFrame::Shadow
	 *          as a property of a widget that is not derived from QFrame.
	 *          The following enum is made for the designer only. It is safe
	 *          to use QFrame::Shadow instead.
	 */
	enum Shadow
	{
		/// QFrame::Plain
		Plain = QFrame::Plain,

		/// QFrame::Raised
		Raised = QFrame::Raised,

		/// QFrame::Sunken
		Sunken = QFrame::Sunken
	};

	/**
	 * @brief Mode controlling whether the needle or the scale is rotating
	 */
	enum Mode
	{
		/// The needle is rotating
		RotateNeedle,

		/// The needle is fixed, the scales are rotating
		RotateScale
	};

	/// Constructor
	explicit QwtDial(QWidget* parent = nullptr);
	/// Destructor
	~QwtDial() override;

	/// Set the frame shadow
	void setFrameShadow(Shadow);
	/// Return the frame shadow
	Shadow frameShadow() const;

	/// Set the line width
	void setLineWidth(int);
	/// Return the line width
	int lineWidth() const;

	/// Set the mode
	void setMode(Mode);
	/// Return the mode
	Mode mode() const;

	/// Set the scale arc range
	void setScaleArc(double minArc, double maxArc);

	/// Set the minimum scale arc
	void setMinScaleArc(double);
	/// Return the minimum scale arc
	double minScaleArc() const;

	/// Set the maximum scale arc
	void setMaxScaleArc(double);
	/// Return the maximum scale arc
	double maxScaleArc() const;

	/// Set the origin
	virtual void setOrigin(double);
	/// Return the origin
	double origin() const;

	/// Set the needle
	void setNeedle(QwtDialNeedle*);
	/// Return the needle (const version)
	const QwtDialNeedle* needle() const;
	/// Return the needle
	QwtDialNeedle* needle();

	/// Return the bounding rectangle
	QRect boundingRect() const;
	/// Return the inner rectangle
	QRect innerRect() const;

	/// Return the scale inner rectangle
	virtual QRect scaleInnerRect() const;

	/// Return the size hint
	virtual QSize sizeHint() const override;
	/// Return the minimum size hint
	virtual QSize minimumSizeHint() const override;

	/// Set the scale draw
	void setScaleDraw(QwtRoundScaleDraw*);

	/// Return the scale draw
	QwtRoundScaleDraw* scaleDraw();
	/// Return the scale draw (const version)
	const QwtRoundScaleDraw* scaleDraw() const;

protected:
	virtual void wheelEvent(QWheelEvent*) override;
	virtual void paintEvent(QPaintEvent*) override;
	virtual void changeEvent(QEvent*) override;

	virtual void drawFrame(QPainter*);
	virtual void drawContents(QPainter*) const;
	virtual void drawFocusIndicator(QPainter*) const;

	void invalidateCache();

	virtual void drawScale(QPainter*, const QPointF& center, double radius) const;

	virtual void drawScaleContents(QPainter* painter, const QPointF& center, double radius) const;

	virtual void drawNeedle(QPainter*, const QPointF&, double radius, double direction, QPalette::ColorGroup) const;

	virtual double scrolledTo(const QPoint&) const override;
	virtual bool isScrollPosition(const QPoint&) const override;

	virtual void sliderChange() override;
	virtual void scaleChange() override;

private:
	void setAngleRange(double angle, double span);
	void drawNeedle(QPainter*) const;

	QWT_DECLARE_PRIVATE(QwtDial)
};

#endif

/*** End of inlined file: qwt_dial.h ***/


/*** Start of inlined file: qwt_compass.h ***/
#ifndef QWT_COMPASS_H
#define QWT_COMPASS_H


class QwtCompassRose;
class QString;
template< class Key, class T >
class QMap;

/**
 *   @brief A special scale draw made for QwtCompass
 *   @details QwtCompassScaleDraw maps values to strings using a special map,
 *            that can be modified by the application.
 *            The default map consists of the labels N, NE, E, SE, S, SW, W, NW.
 *   @sa QwtCompass
 */
class QWT_EXPORT QwtCompassScaleDraw : public QwtRoundScaleDraw
{
public:
	// Constructs a compass scale draw with default label map (N, NE, E, SE, S, SW, W, NW)
	explicit QwtCompassScaleDraw();
	// Constructs a compass scale draw with a custom label map
	explicit QwtCompassScaleDraw(const QMap< double, QString >& map);

	// Destructor
	~QwtCompassScaleDraw() override;

	// Sets the map that maps values to labels
	void setLabelMap(const QMap< double, QString >& map);
	// Returns the map that maps values to labels
	QMap< double, QString > labelMap() const;

	// Returns the label for a given value by looking up the label map
	virtual QwtText label(double value) const override;

private:
	QWT_DECLARE_PRIVATE(QwtCompassScaleDraw)
};

/**
 *   @brief A Compass Widget
 *   @details QwtCompass is a widget to display and enter directions.
 *            It consists of a scale, an optional needle and rose.
 *   @image html dials1.png
 *   @note The examples/dials example shows how to use QwtCompass.
 */

class QWT_EXPORT QwtCompass : public QwtDial
{
	Q_OBJECT

public:
	// Constructs a compass widget with a scale, no needle and no rose
	explicit QwtCompass(QWidget* parent = nullptr);
	// Destructor
	~QwtCompass() override;

	// Sets a compass rose that will be drawn inside the compass
	void setRose(QwtCompassRose* rose);
	// Returns the compass rose (const version)
	const QwtCompassRose* rose() const;
	// Returns the compass rose
	QwtCompassRose* rose();

protected:
	virtual void drawRose(QPainter*, const QPointF& center, double radius, double north, QPalette::ColorGroup) const;

	virtual void drawScaleContents(QPainter*, const QPointF& center, double radius) const override;

	virtual void keyPressEvent(QKeyEvent*) override;

private:
	QWT_DECLARE_PRIVATE(QwtCompass)
};

#endif

/*** End of inlined file: qwt_compass.h ***/


/*** Start of inlined file: qwt_knob.h ***/
#ifndef QWT_KNOB_H
#define QWT_KNOB_H


class QwtRoundScaleDraw;

/**
 * @brief The Knob Widget
 * @details The QwtKnob widget imitates look and behavior of a volume knob on a radio.
 *          It looks similar to QDial - not to QwtDial.
 *          The value range of a knob might be divided into several turns.
 *          The layout of the knob depends on the knobWidth():
 *          - width > 0: The diameter of the knob is fixed and the knob is aligned
 *            according to the alignment() flags inside of the contentsRect().
 *          - width <= 0: The knob is extended to the minimum of width/height of
 *            the contentsRect() and aligned in the other direction according to alignment().
 *          Setting a fixed knobWidth() is helpful to align several knobs with different scale labels.
 * @image html knob.png
 */

class QWT_EXPORT QwtKnob : public QwtAbstractSlider
{
	Q_OBJECT

	Q_ENUMS(KnobStyle MarkerStyle)

	Q_PROPERTY(KnobStyle knobStyle READ knobStyle WRITE setKnobStyle)
	Q_PROPERTY(int knobWidth READ knobWidth WRITE setKnobWidth)
	Q_PROPERTY(Qt::Alignment alignment READ alignment WRITE setAlignment)
	Q_PROPERTY(double totalAngle READ totalAngle WRITE setTotalAngle)
	Q_PROPERTY(int numTurns READ numTurns WRITE setNumTurns)
	Q_PROPERTY(MarkerStyle markerStyle READ markerStyle WRITE setMarkerStyle)
	Q_PROPERTY(int markerSize READ markerSize WRITE setMarkerSize)
	Q_PROPERTY(int borderWidth READ borderWidth WRITE setBorderWidth)

public:
	/**
	 * @brief Style of the knob surface
	 * @details Depending on the KnobStyle the surface of the knob is
	 *          filled from the brushes of the widget palette().
	 * @sa setKnobStyle(), knobStyle()
	 */
	enum KnobStyle
	{
		/// Fill the knob with a brush from QPalette::Button
		Flat,

		/// Build a gradient from QPalette::Midlight and QPalette::Button
		Raised,

		/// Build a gradient from QPalette::Midlight, QPalette::Button and QPalette::Midlight
		Sunken,

		/// Build a radial gradient from QPalette::Button like QDial in various Qt styles
		Styled
	};

	/**
	 * @brief Marker type
	 * @details The marker indicates the current value on the knob.
	 *          The default setting is a Notch marker.
	 * @sa setMarkerStyle(), setMarkerSize()
	 */
	enum MarkerStyle
	{
		/// Don't paint any marker
		NoMarker = -1,

		/// Paint a single tick in QPalette::ButtonText color
		Tick,

		/// Paint a triangle in QPalette::ButtonText color
		Triangle,

		/// Paint a circle in QPalette::ButtonText color
		Dot,

		/// Draw a raised ellipse with a gradient from QPalette::Light and QPalette::Mid
		Nub,

		/// Draw a sunken ellipse with a gradient from QPalette::Light and QPalette::Mid
		Notch
	};

	/// Constructor
	explicit QwtKnob(QWidget* parent = nullptr);
	/// Destructor
	~QwtKnob() override;

	/// Set alignment of the knob inside contentsRect()
	void setAlignment(Qt::Alignment);
	/// Return alignment of the knob
	Qt::Alignment alignment() const;

	/// Set the knob's width (diameter)
	void setKnobWidth(int);
	/// Return the knob's width
	int knobWidth() const;

	/// Set the number of turns for the knob
	void setNumTurns(int);
	/// Return the number of turns
	int numTurns() const;

	/// Set the total angle which the knob can be turned
	void setTotalAngle(double angle);
	/// Return the total angle
	double totalAngle() const;

	/// Set the knob style
	void setKnobStyle(KnobStyle);
	/// Return the knob style
	KnobStyle knobStyle() const;

	/// Set the border width
	void setBorderWidth(int);
	/// Return the border width
	int borderWidth() const;

	/// Set the marker style
	void setMarkerStyle(MarkerStyle);
	/// Return the marker style
	MarkerStyle markerStyle() const;

	/// Set the marker size
	void setMarkerSize(int);
	/// Return the marker size
	int markerSize() const;

	/// Return size hint
	virtual QSize sizeHint() const override;
	/// Return minimum size hint
	virtual QSize minimumSizeHint() const override;

	/// Set the scale draw
	void setScaleDraw(QwtRoundScaleDraw*);

	/// Return the scale draw (const version)
	const QwtRoundScaleDraw* scaleDraw() const;
	/// Return the scale draw (non-const version)
	QwtRoundScaleDraw* scaleDraw();

	/// Return the bounding rectangle of the knob
	QRect knobRect() const;

protected:
	virtual void paintEvent(QPaintEvent*) override;
	virtual void changeEvent(QEvent*) override;

	virtual void drawKnob(QPainter*, const QRectF&) const;

	virtual void drawFocusIndicator(QPainter*) const;

	virtual void drawMarker(QPainter*, const QRectF&, double angle) const;

	virtual double scrolledTo(const QPoint&) const override;
	virtual bool isScrollPosition(const QPoint&) const override;

private:
	QWT_DECLARE_PRIVATE(QwtKnob)
};

#endif

/*** End of inlined file: qwt_knob.h ***/


/*** Start of inlined file: qwt_analog_clock.h ***/
#ifndef QWT_ANALOG_CLOCK_H
#define QWT_ANALOG_CLOCK_H


class QwtDialNeedle;

/**
 *   @brief An analog clock widget
 *   @details QwtAnalogClock is a widget that displays an analog clock with hour, minute,
 *            and second hands.
 *   @image html analogclock.png
 *   @par Example
 *   @code
 *   #include <qwt_analog_clock.h>
 *   QwtAnalogClock *clock = new QwtAnalogClock(...);
 *   clock->scaleDraw()->setPenWidth(3);
 *   clock->setLineWidth(6);
 *   clock->setFrameShadow(QwtDial::Sunken);
 *   clock->setTime();
 *   // update the clock every second
 *   QTimer *timer = new QTimer(clock);
 *   timer->connect(timer, SIGNAL(timeout()), clock, SLOT(setCurrentTime()));
 *   timer->start(1000);
 *   @endcode
 *   @note The examples/dials example shows how to use QwtAnalogClock.
 */

class QWT_EXPORT QwtAnalogClock : public QwtDial
{
	Q_OBJECT

public:
	/**
	 *   @brief Hand type enumeration
	 *   @details Defines the types of clock hands available.
	 *   @sa setHand(), hand()
	 */
	enum Hand
	{
		//! Needle displaying the seconds
		SecondHand,

		//! Needle displaying the minutes
		MinuteHand,

		//! Needle displaying the hours
		HourHand,

		//! Number of needles
		NHands
	};

	// Constructs an analog clock widget
	explicit QwtAnalogClock(QWidget* parent = nullptr);
	// Destructor
	~QwtAnalogClock() override;

	// Sets a specific clock hand needle
	void setHand(Hand, QwtDialNeedle*);

	// Returns a specific clock hand needle (const version)
	const QwtDialNeedle* hand(Hand) const;
	// Returns a specific clock hand needle
	QwtDialNeedle* hand(Hand);

public Q_SLOTS:
	/**
	 *   @brief Set the clock to display the current time
	 *   @details Updates the clock display to show the current system time.
	 */
	void setCurrentTime();

	/**
	 *   @brief Set the clock to display a specific time
	 *   @param[in] time Time to display
	 */
	void setTime(const QTime&);

protected:
	virtual void drawNeedle(QPainter*, const QPointF&, double radius, double direction, QPalette::ColorGroup) const override;

	virtual void drawHand(QPainter*, Hand, const QPointF&, double radius, double direction, QPalette::ColorGroup) const;

private:
	// use setHand instead
	void setNeedle(QwtDialNeedle*);

	QwtDialNeedle* m_hand[ NHands ];
};

#endif

/*** End of inlined file: qwt_analog_clock.h ***/


/*** Start of inlined file: qwt_magnifier.h ***/
#ifndef QWT_MAGNIFIER_H
#define QWT_MAGNIFIER_H

#include <qobject.h>

class QWidget;
class QMouseEvent;
class QWheelEvent;
class QKeyEvent;

/**
 * @brief QwtMagnifier provides zooming by magnifying in steps
 * @details Using QwtMagnifier a plot can be zoomed in/out in steps using
 *          keys, the mouse wheel or moving a mouse button in vertical direction.
 */
class QWT_EXPORT QwtMagnifier : public QObject
{
	Q_OBJECT

public:
	// Constructor
	explicit QwtMagnifier(QWidget*);
	// Destructor
	~QwtMagnifier() override;

	// Return the parent widget (non-const version)
	QWidget* parentWidget();
	// Return the parent widget (const version)
	const QWidget* parentWidget() const;

	// Enable or disable the magnifier
	void setEnabled(bool);
	// Return whether the magnifier is enabled
	bool isEnabled() const;

	// mouse

	// Set the mouse factor for zooming
	void setMouseFactor(double);
	// Return the mouse factor
	double mouseFactor() const;

	// Set the mouse button for zooming
	void setMouseButton(Qt::MouseButton, Qt::KeyboardModifiers = Qt::NoModifier);
	// Get the mouse button and modifiers
	void getMouseButton(Qt::MouseButton&, Qt::KeyboardModifiers&) const;

	// mouse wheel

	// Set the wheel factor for zooming
	void setWheelFactor(double);
	// Return the wheel factor
	double wheelFactor() const;

	// Set the wheel modifiers
	void setWheelModifiers(Qt::KeyboardModifiers);
	// Return the wheel modifiers
	Qt::KeyboardModifiers wheelModifiers() const;

	// keyboard

	// Set the key factor for zooming
	void setKeyFactor(double);
	// Return the key factor
	double keyFactor() const;

	// Set the zoom in key and modifiers
	void setZoomInKey(int key, Qt::KeyboardModifiers = Qt::NoModifier);
	// Get the zoom in key and modifiers
	void getZoomInKey(int& key, Qt::KeyboardModifiers&) const;

	// Set the zoom out key and modifiers
	void setZoomOutKey(int key, Qt::KeyboardModifiers = Qt::NoModifier);
	// Get the zoom out key and modifiers
	void getZoomOutKey(int& key, Qt::KeyboardModifiers&) const;

	// Event filter for mouse and keyboard events
	virtual bool eventFilter(QObject*, QEvent*) override;

protected:
	// Rescale the parent widget
	virtual void rescale(double factor) = 0;

	virtual void widgetMousePressEvent(QMouseEvent*);
	virtual void widgetMouseReleaseEvent(QMouseEvent*);
	virtual void widgetMouseMoveEvent(QMouseEvent*);
	/*!
	   Handle a wheel event for the observed widget.
	   \return true when the event was consumed ( rescaled ), so the caller
			   can accept it to stop propagation to parent widgets.
			   false when the event is not handled and should propagate.
	 */
	virtual bool widgetWheelEvent(QWheelEvent*);
	virtual void widgetKeyPressEvent(QKeyEvent*);
	virtual void widgetKeyReleaseEvent(QKeyEvent*);

private:
	QWT_DECLARE_PRIVATE(QwtMagnifier)
};

#endif

/*** End of inlined file: qwt_magnifier.h ***/


/*** Start of inlined file: qwt_picker_machine.h ***/
#ifndef QWT_PICKER_MACHINE
#define QWT_PICKER_MACHINE


class QwtEventPattern;
class QEvent;
template< typename T >
class QList;

/**
 * @brief A state machine for QwtPicker selections
 * @details QwtPickerMachine accepts key and mouse events and translates them
 *          into selection commands.
 * @sa QwtEventPattern::MousePatternCode, QwtEventPattern::KeyPatternCode
 */

class QWT_EXPORT QwtPickerMachine
{
public:
	/*!
	   Type of a selection.
	   @sa selectionType()
	 */
	enum SelectionType
	{
		//! The state machine not usable for any type of selection.
		NoSelection = -1,

		//! The state machine is for selecting a single point.
		PointSelection,

		//! The state machine is for selecting a rectangle (2 points).
		RectSelection,

		//! The state machine is for selecting a polygon (many points).
		PolygonSelection
	};

	//! Commands - the output of a state machine
	enum Command
	{
		Begin,
		Append,
		Move,
		Remove,
		End
	};

	// Constructor with selection type
	explicit QwtPickerMachine(SelectionType);
	// Destructor
	virtual ~QwtPickerMachine();

	// Transition function that processes events and returns commands
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) = 0;
	// Reset the state machine to initial state
	void reset();

	// Return the current state
	int state() const;
	// Set the current state
	void setState(int);

	// Return the selection type
	SelectionType selectionType() const;

private:
	const SelectionType m_selectionType;
	int m_state { 0 };
};

/**
 * @brief A state machine for indicating mouse movements
 * @details QwtPickerTrackerMachine supports displaying information
 *          corresponding to mouse movements, but is not intended for
 *          selecting anything. Begin/End are related to Enter/Leave events.
 */
class QWT_EXPORT QwtPickerTrackerMachine : public QwtPickerMachine
{
public:
	// Constructor
	QwtPickerTrackerMachine();

	// Transition function for tracking mouse movements
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) override;
};

/**
 * @brief A state machine for point selections
 * @details Pressing QwtEventPattern::MouseSelect1 or
 *          QwtEventPattern::KeySelect1 selects a point.
 * @sa QwtEventPattern::MousePatternCode, QwtEventPattern::KeyPatternCode
 */
class QWT_EXPORT QwtPickerClickPointMachine : public QwtPickerMachine
{
public:
	// Constructor
	QwtPickerClickPointMachine();

	// Transition function for click point selection
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) override;
};

/**
 * @brief A state machine for point selections
 * @details Pressing QwtEventPattern::MouseSelect1 or QwtEventPattern::KeySelect1
 *          starts the selection, releasing QwtEventPattern::MouseSelect1 or
 *          a second press of QwtEventPattern::KeySelect1 terminates it.
 */
class QWT_EXPORT QwtPickerDragPointMachine : public QwtPickerMachine
{
public:
	// Constructor
	QwtPickerDragPointMachine();

	// Transition function for drag point selection
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) override;
};

/**
 * @brief A state machine for rectangle selections
 * @details Pressing QwtEventPattern::MouseSelect1 starts the selection,
 *          releasing it selects the first point. Pressing it again selects
 *          the second point and terminates the selection.
 *          Pressing QwtEventPattern::KeySelect1 also starts the selection,
 *          a second press selects the first point. A third one selects
 *          the second point and terminates the selection.
 * @sa QwtEventPattern::MousePatternCode, QwtEventPattern::KeyPatternCode
 */

class QWT_EXPORT QwtPickerClickRectMachine : public QwtPickerMachine
{
public:
	// Constructor
	QwtPickerClickRectMachine();

	// Transition function for click rectangle selection
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) override;
};

/**
 * @brief A state machine for rectangle selections
 * @details Pressing QwtEventPattern::MouseSelect1 selects the first point,
 *          releasing it the second point.
 *          Pressing QwtEventPattern::KeySelect1 also selects the first point,
 *          a second press selects the second point and terminates the selection.
 * @sa QwtEventPattern::MousePatternCode, QwtEventPattern::KeyPatternCode
 */

class QWT_EXPORT QwtPickerDragRectMachine : public QwtPickerMachine
{
public:
	// Constructor
	QwtPickerDragRectMachine();

	// Transition function for drag rectangle selection
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) override;
};

/**
 * @brief A state machine for line selections
 * @details Pressing QwtEventPattern::MouseSelect1 selects the first point,
 *          releasing it the second point.
 *          Pressing QwtEventPattern::KeySelect1 also selects the first point,
 *          a second press selects the second point and terminates the selection.
 *          A common use case of QwtPickerDragLineMachine are pickers for
 *          distance measurements.
 * @sa QwtEventPattern::MousePatternCode, QwtEventPattern::KeyPatternCode
 */

class QWT_EXPORT QwtPickerDragLineMachine : public QwtPickerMachine
{
public:
	// Constructor
	QwtPickerDragLineMachine();

	// Transition function for drag line selection
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) override;
};

/**
 * @brief A state machine for polygon selections
 * @details Pressing QwtEventPattern::MouseSelect1 or QwtEventPattern::KeySelect1
 *          starts the selection and selects the first point, or appends a point.
 *          Pressing QwtEventPattern::MouseSelect2 or QwtEventPattern::KeySelect2
 *          appends the last point and terminates the selection.
 * @sa QwtEventPattern::MousePatternCode, QwtEventPattern::KeyPatternCode
 */

class QWT_EXPORT QwtPickerPolygonMachine : public QwtPickerMachine
{
public:
	// Constructor
	QwtPickerPolygonMachine();

	// Transition function for polygon selection
	virtual QList< Command > transition(const QwtEventPattern&, const QEvent*) override;
};

#endif

/*** End of inlined file: qwt_picker_machine.h ***/


/*** Start of inlined file: qwt_picker.h ***/
#ifndef QWT_PICKER
#define QWT_PICKER


#include <qobject.h>
#include <QPen>
#include <QFont>
#include <QPainterPath>
#include <QPoint>
#include <QPolygon>
#include <QSize>
#include <QRect>
#include <QRegion>
class QwtPickerMachine;
class QwtWidgetOverlay;
class QwtText;
class QWidget;
class QMouseEvent;
class QWheelEvent;
class QKeyEvent;
class QPainter;

/**
 * @brief QwtPicker provides selections on a widget
 * @details QwtPicker filters all enter, leave, mouse and keyboard events of a widget
 *          and translates them into an array of selected points.
 *
 *          The way how the points are collected depends on type of state machine
 *          that is connected to the picker. Qwt offers a couple of predefined
 *          state machines for selecting:
 *
 *          - Nothing: QwtPickerTrackerMachine
 *          - Single points: QwtPickerClickPointMachine, QwtPickerDragPointMachine
 *          - Rectangles: QwtPickerClickRectMachine, QwtPickerDragRectMachine
 *          - Polygons: QwtPickerPolygonMachine
 *
 *          While these state machines cover the most common ways to collect points
 *          it is also possible to implement individual machines as well.
 *
 *          QwtPicker translates the picked points into a selection using the
 *          adjustedPoints() method. adjustedPoints() is intended to be reimplemented
 *          to fix up the selection according to application specific requirements.
 *          (F.e. when an application accepts rectangles of a fixed aspect ratio only.)
 *
 *          Optionally QwtPicker support the process of collecting points by a
 *          rubber band and tracker displaying a text for the current mouse
 *          position.
 *
 *          The state machine triggers the following commands:
 *          - begin(): Activate/Initialize the selection.
 *          - append(): Add a new point.
 *          - move(): Change the position of the last point.
 *          - remove(): Remove the last point.
 *          - end(): Terminate the selection and call accept to validate the picked points.
 *
 *          The picker is active (isActive()), between begin() and end().
 *          In active state the rubber band is displayed, and the tracker is visible
 *          in case of trackerMode is ActiveOnly or AlwaysOn.
 *
 *          The cursor can be moved using the arrow keys. All selections can be aborted
 *          using the abort key. (QwtEventPattern::KeyPatternCode)
 *
 * @warning In case of QWidget::NoFocus the focus policy of the observed
 *          widget is set to QWidget::WheelFocus and mouse tracking
 *          will be manipulated while the picker is active,
 *          or if trackerMode() is AlwaysOn.
 *
 * @par Example
 * @code
 * #include <qwt_picker.h>
 * #include <qwt_picker_machine.h>
 *
 * QwtPicker *picker = new QwtPicker(widget);
 * picker->setStateMachine(new QwtPickerDragRectMachine);
 * picker->setTrackerMode(QwtPicker::ActiveOnly);
 * picker->setRubberBand(QwtPicker::RectRubberBand);
 * @endcode
 */
class QWT_EXPORT QwtPicker : public QObject, public QwtEventPattern
{
	Q_OBJECT

	Q_ENUMS(RubberBand DisplayMode ResizeMode)

	Q_PROPERTY(bool isEnabled READ isEnabled WRITE setEnabled)
	Q_PROPERTY(ResizeMode resizeMode READ resizeMode WRITE setResizeMode)

	Q_PROPERTY(DisplayMode trackerMode READ trackerMode WRITE setTrackerMode)
	Q_PROPERTY(QPen trackerPen READ trackerPen WRITE setTrackerPen)
	Q_PROPERTY(QFont trackerFont READ trackerFont WRITE setTrackerFont)

	Q_PROPERTY(RubberBand rubberBand READ rubberBand WRITE setRubberBand)
	Q_PROPERTY(QPen rubberBandPen READ rubberBandPen WRITE setRubberBandPen)
	QWT_DECLARE_PRIVATE(QwtPicker)
public:
	/**
	 * @brief Rubber band style
	 * @details The default value is QwtPicker::NoRubberBand.
	 * @sa setRubberBand(), rubberBand()
	 */
	enum RubberBand
	{
		//! No rubberband.
		NoRubberBand = 0,

		//! A horizontal line ( only for QwtPickerMachine::PointSelection )
		HLineRubberBand,

		//! A vertical line ( only for QwtPickerMachine::PointSelection )
		VLineRubberBand,

		//! A crosshair ( only for QwtPickerMachine::PointSelection )
		CrossRubberBand,

		//! A rectangle ( only for QwtPickerMachine::RectSelection )
		RectRubberBand,

		//! An ellipse ( only for QwtPickerMachine::RectSelection )
		EllipseRubberBand,

		//! A polygon ( only for QwtPickerMachine::PolygonSelection )
		PolygonRubberBand,

		/**
		 * @brief Values >= UserRubberBand can be used to define additional rubber bands
		 */
		UserRubberBand = 100
	};

	/**
	 * @brief Display mode
	 * @sa setTrackerMode(), trackerMode(), isActive()
	 */
	enum DisplayMode
	{
		//! Display never
		AlwaysOff,

		//! Display always
		AlwaysOn,

		//! Display only when the selection is active
		ActiveOnly
	};

	/**
	 * @brief Controls what to do with the selected points when the observed widget is resized
	 * @details The default value is QwtPicker::Stretch.
	 * @sa setResizeMode()
	 */
	enum ResizeMode
	{
		//! All points are scaled according to the new size,
		Stretch,

		//! All points remain unchanged.
		KeepSize
	};

	// Constructor
	explicit QwtPicker(QWidget* parent);
	// Constructor with rubber band and tracker mode
	explicit QwtPicker(RubberBand rubberBand, DisplayMode trackerMode, QWidget*);

	// Destructor
	~QwtPicker() override;

	// Set the state machine
	void setStateMachine(QwtPickerMachine*);
	// Return the state machine (const)
	const QwtPickerMachine* stateMachine() const;
	// Return the state machine
	QwtPickerMachine* stateMachine();

	// Set the rubber band style
	void setRubberBand(RubberBand);
	// Return the rubber band style
	RubberBand rubberBand() const;

	// Set the tracker display mode
	void setTrackerMode(DisplayMode);
	// Return the tracker display mode
	DisplayMode trackerMode() const;

	// Set the resize mode
	void setResizeMode(ResizeMode);
	// Return the resize mode
	ResizeMode resizeMode() const;

	// Set the rubber band pen
	void setRubberBandPen(const QPen&);
	// Return the rubber band pen
	QPen rubberBandPen() const;

	// Set the tracker pen
	void setTrackerPen(const QPen&);
	// Return the tracker pen
	QPen trackerPen() const;

	// Set the tracker font
	void setTrackerFont(const QFont&);
	// Return the tracker font
	QFont trackerFont() const;

	// Return true when enabled
	bool isEnabled() const;
	// Return true if the selection is active
	bool isActive() const;

	// Event filter for handling events
	virtual bool eventFilter(QObject*, QEvent*) override;

	// Return the parent widget
	QWidget* parentWidget();
	// Return the parent widget (const)
	const QWidget* parentWidget() const;

	// Return the pick area
	virtual QPainterPath pickArea() const;

	// Draw the rubber band
	virtual void drawRubberBand(QPainter*) const;
	// Draw the tracker
	virtual void drawTracker(QPainter*) const;

	// Return the tracker mask
	virtual QRegion trackerMask() const;
	// Return the rubber band mask
	virtual QRegion rubberBandMask() const;

	// Return the tracker text for a position
	virtual QwtText trackerText(const QPoint& pos) const;
	// Return the tracker rectangle
	virtual QRect trackerRect(const QFont&) const;
	// Set the tracker position manually (for displaying picker without mouse)
	virtual void setTrackerPosition(const QPoint& pos);
	// Return the tracker position
	QPoint trackerPosition() const;
	// Return the selected points
	QPolygon selection() const;
	// Update the display
	void update();
	// Set the picker active manually
	void setActive(bool on);
public Q_SLOTS:
	// Enable or disable the picker
	void setEnabled(bool);

Q_SIGNALS:
	/**
	 * @brief Signal indicating when the picker has been activated
	 * @details Together with setEnabled() it can be used to implement
	 *          selections with more than one picker.
	 * @param on True, when the picker has been activated
	 */
	void activated(bool on);

	/**
	 * @brief Signal emitting the selected points at the end of a selection
	 * @param polygon Selected points
	 */
	void selected(const QPolygon& polygon);

	/**
	 * @brief Signal emitted when a point has been appended to the selection
	 * @param pos Position of the appended point
	 * @sa append(), moved()
	 */
	void appended(const QPoint& pos);

	/**
	 * @brief Signal emitted whenever the last appended point of the selection has been moved
	 * @param pos Position of the moved last point of the selection
	 * @sa move(), appended()
	 */
	void moved(const QPoint& pos);

	/**
	 * @brief Signal emitted whenever the last appended point of the selection has been removed
	 * @param pos Position of the point that has been removed
	 * @sa remove(), appended()
	 */
	void removed(const QPoint& pos);

	/**
	 * @brief Signal emitted when the active selection has been changed
	 * @details This might happen when the observed widget is resized.
	 * @param selection Changed selection
	 * @sa stretchSelection()
	 */
	void changed(const QPolygon& selection);

protected:
	virtual QPolygon adjustedPoints(const QPolygon&) const;

	virtual void transition(const QEvent*);

	virtual void begin();
	virtual void append(const QPoint&);
	virtual void move(const QPoint&);
	virtual void remove();
	virtual bool end(bool ok = true);

	virtual bool accept(QPolygon&) const;
	virtual void reset();

	virtual void widgetMousePressEvent(QMouseEvent*);
	virtual void widgetMouseReleaseEvent(QMouseEvent*);
	virtual void widgetMouseDoubleClickEvent(QMouseEvent*);
	virtual void widgetMouseMoveEvent(QMouseEvent*);
	virtual void widgetWheelEvent(QWheelEvent*);
	virtual void widgetKeyPressEvent(QKeyEvent*);
	virtual void widgetKeyReleaseEvent(QKeyEvent*);
	virtual void widgetEnterEvent(QEvent*);
	virtual void widgetLeaveEvent(QEvent*);

	virtual void stretchSelection(const QSize& oldSize, const QSize& newSize);

	virtual void updateDisplay();

	const QwtWidgetOverlay* rubberBandOverlay() const;
	const QwtWidgetOverlay* trackerOverlay() const;

	const QPolygon& pickedPoints() const;

private:
	void init(QWidget*, RubberBand rubberBand, DisplayMode trackerMode);

	void setMouseTracking(bool);
};

#endif

/*** End of inlined file: qwt_picker.h ***/


/*** Start of inlined file: qwt_canvas_picker.h ***/
#ifndef QWTCANVASPICKER_H
#define QWTCANVASPICKER_H

// qt
class QWidget;
// qwt
class QwtPlot;

/**
 * @brief Base picker class specifically for canvas
 *
 * @details Provides convenient access methods for canvas and plot,
 * serving as a base class for other canvas-related tools.
 */
class QWT_EXPORT QwtCanvasPicker : public QwtPicker
{
	Q_OBJECT
public:
	// Constructor with canvas widget
	explicit QwtCanvasPicker(QWidget* canvas);
	// Destructor
	~QwtCanvasPicker() override;

	// Get the associated plot (non-const version)
	QwtPlot* plot();
	// Get the associated plot (const version)
	const QwtPlot* plot() const;

	// Get the canvas widget (non-const version)
	QWidget* canvas();
	// Get the canvas widget (const version)
	const QWidget* canvas() const;
};

#endif  // QWTCANVASPICKER_H

/*** End of inlined file: qwt_canvas_picker.h ***/


/*** Start of inlined file: qwt_cache_panner.h ***/
#ifndef QWT_CACHE_PANNER_H
#define QWT_CACHE_PANNER_H

#include <qwidget.h>

class QCursor;
class QPixmap;

/**
 * @brief QwtCachePanner provides panning of a widget
 * @details QwtCachePanner grabs the contents of a widget, that can be dragged
 *          in all directions. The offset between the start and the end position
 *          is emitted by the panned signal.
 *          QwtCachePanner grabs the content of the widget into a pixmap and moves
 *          the pixmap around, without initiating any repaint events for the widget.
 *          Areas, that are not part of content are not painted while panning.
 *          This makes panning fast enough for widgets, where repaints are too slow
 *          for mouse movements.
 *          For widgets, where repaints are very fast it might be better to
 *          implement panning manually by mapping mouse events into paint events.
 */
class QWT_EXPORT QwtCachePanner : public QWidget
{
	Q_OBJECT

public:
	// Constructor with parent widget
	explicit QwtCachePanner(QWidget* parent);
	// Destructor
	~QwtCachePanner() override;

	// Enable or disable the panner
	void setEnabled(bool);
	// Return whether the panner is enabled
	bool isEnabled() const;

	// Set the mouse button and modifiers for panning
	void setMouseButton(Qt::MouseButton, Qt::KeyboardModifiers = Qt::NoModifier);
	// Get the mouse button and modifiers used for panning
	void getMouseButton(Qt::MouseButton& button, Qt::KeyboardModifiers&) const;

	// Set the abort key and modifiers
	void setAbortKey(int key, Qt::KeyboardModifiers = Qt::NoModifier);
	// Get the abort key and modifiers
	void getAbortKey(int& key, Qt::KeyboardModifiers&) const;

	// Set the cursor active while panning
	void setCursor(const QCursor&);
	// Return the cursor active while panning
	const QCursor cursor() const;

	// Set orientations where panning is enabled
	void setOrientations(Qt::Orientations);
	// Return orientations where panning is enabled
	Qt::Orientations orientations() const;

	// Check if an orientation is enabled for panning
	bool isOrientationEnabled(Qt::Orientation) const;

	// Event filter for the parent widget
	virtual bool eventFilter(QObject*, QEvent*) override;

Q_SIGNALS:
	/**
	 * @brief Signal emitted when panning is done
	 * @param[in] dx Offset in horizontal direction
	 * @param[in] dy Offset in vertical direction
	 */
	void panned(int dx, int dy);

	/**
	 * @brief Signal emitted while the widget moved, but panning is not finished
	 * @param[in] dx Offset in horizontal direction
	 * @param[in] dy Offset in vertical direction
	 */
	void moved(int dx, int dy);

protected:
	virtual void widgetMousePressEvent(QMouseEvent*);
	virtual void widgetMouseReleaseEvent(QMouseEvent*);
	virtual void widgetMouseMoveEvent(QMouseEvent*);
	virtual void widgetKeyPressEvent(QKeyEvent*);
	virtual void widgetKeyReleaseEvent(QKeyEvent*);

	virtual void paintEvent(QPaintEvent*) override;

	virtual QBitmap contentsMask() const;
	virtual QPixmap grab() const;

private:
#ifndef QT_NO_CURSOR
	void showCursor(bool);
#endif

	QWT_DECLARE_PRIVATE(QwtCachePanner)
};

#endif

/*** End of inlined file: qwt_cache_panner.h ***/


/*** Start of inlined file: qwt_plot_renderer.h ***/
#ifndef QWT_PLOT_RENDERER_H
#define QWT_PLOT_RENDERER_H


#include <qobject.h>
#include <qsize.h>

class QwtPlot;
class QwtScaleMap;
class QRectF;
class QPainter;
class QPaintDevice;

#ifndef QT_NO_PRINTER
class QPrinter;
#endif

#ifndef QWT_NO_SVG
#ifdef QT_SVG_LIB
class QSvgGenerator;
#endif
#endif

/**
 * @brief Renderer for exporting a plot to a document, a printer
 *        or anything else, that is supported by QPainter/QPaintDevice
 */
class QWT_EXPORT QwtPlotRenderer : public QObject
{
	Q_OBJECT

public:
	/**
	 * @brief Discard flags
	 * @details Flags to control which components of the plot are rendered
	 */
	enum DiscardFlag
	{
		/// Render all components of the plot
		DiscardNone = 0x00,

		/// Don't render the background of the plot
		DiscardBackground = 0x01,

		/// Don't render the title of the plot
		DiscardTitle = 0x02,

		/// Don't render the legend of the plot
		DiscardLegend = 0x04,

		/// Don't render the background of the canvas
		DiscardCanvasBackground = 0x08,

		/// Don't render the footer of the plot
		DiscardFooter = 0x10,

		///< Don't render the frame of the canvas
		///< @note This flag has no effect when using style sheets, where the frame is part of the background
		DiscardCanvasFrame = 0x20

	};

	Q_DECLARE_FLAGS(DiscardFlags, DiscardFlag)

	/**
	 * @brief Layout flags
	 * @details Flags to control the layout of the rendered plot
	 * @sa setLayoutFlag(), testLayoutFlag()
	 */
	enum LayoutFlag
	{
		/// Use the default layout as on screen
		DefaultLayout = 0x00,

		///< Instead of the scales a box is painted around the plot canvas, where the scale ticks are aligned to.
		FrameWithScales = 0x01
	};

	Q_DECLARE_FLAGS(LayoutFlags, LayoutFlag)

	// Constructor
	explicit QwtPlotRenderer(QObject* = nullptr);
	// Destructor
	~QwtPlotRenderer() override;

	// Set a discard flag
	void setDiscardFlag(DiscardFlag flag, bool on = true);
	// Test a discard flag
	bool testDiscardFlag(DiscardFlag flag) const;

	// Set discard flags
	void setDiscardFlags(DiscardFlags flags);
	// Get discard flags
	DiscardFlags discardFlags() const;

	// Set a layout flag
	void setLayoutFlag(LayoutFlag flag, bool on = true);
	// Test a layout flag
	bool testLayoutFlag(LayoutFlag flag) const;

	// Set layout flags
	void setLayoutFlags(LayoutFlags flags);
	// Get layout flags
	LayoutFlags layoutFlags() const;

	// Render the plot to a document
	void renderDocument(QwtPlot*, const QString& fileName, const QSizeF& sizeMM, int resolution = 85);

	// Render the plot to a document with specified format
	void renderDocument(QwtPlot*, const QString& fileName, const QString& format, const QSizeF& sizeMM, int resolution = 85);

#ifndef QWT_NO_SVG
#ifdef QT_SVG_LIB
	// Render the plot to an SVG generator
	void renderTo(QwtPlot*, QSvgGenerator&) const;
#endif
#endif

#ifndef QT_NO_PRINTER
	// Render the plot to a printer
	void renderTo(QwtPlot*, QPrinter&) const;
#endif

	// Render the plot to a paint device
	void renderTo(QwtPlot*, QPaintDevice&) const;

	// Render the plot
	virtual void render(QwtPlot*, QPainter*, const QRectF& plotRect) const;

	// Render the title
	virtual void renderTitle(const QwtPlot*, QPainter*, const QRectF& titleRect) const;

	// Render the footer
	virtual void renderFooter(const QwtPlot*, QPainter*, const QRectF& footerRect) const;

	// Render a scale
	virtual void
	renderScale(const QwtPlot*, QPainter*, QwtAxisId, int startDist, int endDist, int baseDist, const QRectF& scaleRect) const;

	// Render the caption of an outside axis title (QwtScaleWidget::TitleOutside)
	virtual void renderScaleCaption(const QwtPlot*, QPainter*, QwtAxisId, const QRectF& captionRect) const;

	// Render the canvas
	virtual void renderCanvas(const QwtPlot*, QPainter*, const QRectF& canvasRect, const QwtScaleMap* maps) const;

	// Render the legend
	virtual void renderLegend(const QwtPlot*, QPainter*, const QRectF& legendRect) const;

	// Export the plot to a document
	bool exportTo(QwtPlot*, const QString& documentName, const QSizeF& sizeMM = QSizeF(300, 200), int resolution = 85);

private:
	// Build canvas maps
	void buildCanvasMaps(const QwtPlot*, const QRectF&, QwtScaleMap maps[]) const;

	// Update canvas margins
	bool updateCanvasMargins(QwtPlot*, const QRectF&, const QwtScaleMap maps[]) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotRenderer)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotRenderer::DiscardFlags)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotRenderer::LayoutFlags)

#endif

/*** End of inlined file: qwt_plot_renderer.h ***/


/*** Start of inlined file: qwt_polar_renderer.h ***/
#ifndef QWT_POLAR_RENDERER_H
#define QWT_POLAR_RENDERER_H

#include <qobject.h>
#include <qsize.h>

class QwtPolarPlot;
class QRectF;
class QPainter;
class QPaintDevice;

#ifndef QT_NO_PRINTER
class QPrinter;
#endif

#ifndef QWT_NO_SVG
#ifdef QT_SVG_LIB
class QSvgGenerator;
#endif
#endif

/**
 * @brief Renderer for exporting a polar plot to a document, a printer
 *        or anything else, that is supported by QPainter/QPaintDevice
 */
class QWT_EXPORT QwtPolarRenderer : public QObject
{
	Q_OBJECT

public:
	/// Constructor
	explicit QwtPolarRenderer(QObject* parent = nullptr);
	/// Destructor
	~QwtPolarRenderer() override;

	/// Render a polar plot to a document
	void renderDocument(QwtPolarPlot*, const QString& format, const QSizeF& sizeMM, int resolution = 85);

	/// Render a polar plot to a document with title
	void renderDocument(QwtPolarPlot*, const QString& title, const QString& format, const QSizeF& sizeMM, int resolution = 85);

#ifndef QWT_NO_SVG
#ifdef QT_SVG_LIB
	/// Render a polar plot to a SVG generator
	void renderTo(QwtPolarPlot*, QSvgGenerator&) const;
#endif
#endif

#ifndef QT_NO_PRINTER
	/// Render a polar plot to a printer
	void renderTo(QwtPolarPlot*, QPrinter&) const;
#endif

	/// Render a polar plot to a paint device
	void renderTo(QwtPolarPlot*, QPaintDevice&) const;

	/// Render a polar plot to a painter
	virtual void render(QwtPolarPlot*, QPainter*, const QRectF& rect) const;

	/// Export a polar plot to a document
	bool exportTo(QwtPolarPlot*, const QString& documentName, const QSizeF& sizeMM = QSizeF(200, 200), int resolution = 85);

	/// Render the title
	virtual void renderTitle(QPainter*, const QRectF&) const;

	/// Render the legend
	virtual void renderLegend(const QwtPolarPlot*, QPainter*, const QRectF&) const;

private:
	QWT_DECLARE_PRIVATE(QwtPolarRenderer)
};

#endif

/*** End of inlined file: qwt_polar_renderer.h ***/

// plot items

/*** Start of inlined file: qwt_plot_abstract_canvas.h ***/
#ifndef QWT_PLOT_ABSTRACT_CANVAS_H
#define QWT_PLOT_ABSTRACT_CANVAS_H

#include <qframe.h>

class QwtPlot;

/**
 * @brief Base class for all type of plot canvases
 */
class QWT_EXPORT QwtPlotAbstractCanvas
{
public:
	/**
	 * @brief Focus indicator
	 * @details The default setting is NoFocusIndicator
	 * @sa setFocusIndicator(), focusIndicator(), drawFocusIndicator()
	 */

	enum FocusIndicator
	{
		/**
		 * Don't paint a focus indicator
		 */
		NoFocusIndicator,

		/**
		 * The focus is related to the complete canvas.
		 * Paint the focus indicator using drawFocusIndicator()
		 */
		CanvasFocusIndicator,

		/**
		 * The focus is related to an item (curve, point, ...) on
		 * the canvas. It is up to the application to display a
		 * focus indication using e.g. highlighting.
		 */
		ItemFocusIndicator
	};

	// Constructor
	explicit QwtPlotAbstractCanvas(QWidget* canvasWidget);
	// Destructor
	~QwtPlotAbstractCanvas();

	// Get the parent plot widget
	QwtPlot* plot();
	// Get the parent plot widget
	const QwtPlot* plot() const;

	// Set the focus indicator
	void setFocusIndicator(FocusIndicator);
	// Get the focus indicator
	FocusIndicator focusIndicator() const;

	// Set the border radius
	void setBorderRadius(double);
	// Get the border radius
	double borderRadius() const;

protected:
	QWidget* canvasWidget();
	const QWidget* canvasWidget() const;

	virtual void drawFocusIndicator(QPainter*);
	virtual void drawBorder(QPainter*);
	virtual void drawBackground(QPainter*);

	void fillBackground(QPainter*);
	void drawCanvas(QPainter*);
	void drawStyled(QPainter*, bool);
	void drawUnstyled(QPainter*);

	QPainterPath canvasBorderPath(const QRect& rect) const;
	void updateStyleSheetInfo();

private:
	QwtPlotAbstractCanvas(const QwtPlotAbstractCanvas&)            = delete;
	QwtPlotAbstractCanvas& operator=(const QwtPlotAbstractCanvas&) = delete;

	QWT_DECLARE_PRIVATE(QwtPlotAbstractCanvas)
};

/**
 * @brief Base class of QwtPlotOpenGLCanvas and QwtPlotGLCanvas
 */
class QWT_EXPORT QwtPlotAbstractGLCanvas : public QwtPlotAbstractCanvas
{
public:
	/**
	 * @brief Paint attributes
	 * @details The default setting enables BackingStore and Opaque.
	 * @sa setPaintAttribute(), testPaintAttribute()
	 */
	enum PaintAttribute
	{
		/**
		 * @brief Paint double buffered reusing the content of the pixmap buffer when possible
		 * @details Using a backing store might improve the performance significantly,
		 *          when working with widget overlays (like rubber bands).
		 *          Disabling the cache might improve the performance for incremental paints
		 *          (using QwtPlotDirectPainter).
		 * @sa backingStore(), invalidateBackingStore()
		 */
		BackingStore = 1,

		/**
		 * @brief When ImmediatePaint is set replot() calls repaint() instead of update()
		 * @sa replot(), QWidget::repaint(), QWidget::update()
		 */
		ImmediatePaint = 8,
	};

	//! Paint attributes
	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	// Constructor
	explicit QwtPlotAbstractGLCanvas(QWidget* canvasWidget);
	// Destructor
	~QwtPlotAbstractGLCanvas();

	// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set the frame style
	void setFrameStyle(int style);
	// Get the frame style
	int frameStyle() const;

	// Set the frame shadow
	void setFrameShadow(QFrame::Shadow);
	// Get the frame shadow
	QFrame::Shadow frameShadow() const;

	// Set the frame shape
	void setFrameShape(QFrame::Shape);
	// Get the frame shape
	QFrame::Shape frameShape() const;

	// Set the line width
	void setLineWidth(int);
	// Get the line width
	int lineWidth() const;

	// Set the mid line width
	void setMidLineWidth(int);
	// Get the mid line width
	int midLineWidth() const;

	// Get the frame width
	int frameWidth() const;
	// Get the frame rect
	QRect frameRect() const;

	//! Invalidate the internal backing store
	virtual void invalidateBackingStore() = 0;

protected:
	void replot();
	void draw(QPainter*);

private:
	virtual void clearBackingStore() = 0;

	QWT_DECLARE_PRIVATE(QwtPlotAbstractGLCanvas)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotAbstractGLCanvas::PaintAttributes)

#endif

/*** End of inlined file: qwt_plot_abstract_canvas.h ***/



/*** Start of inlined file: qwt_plot_canvas.h ***/
#ifndef QWT_PLOT_CANVAS_H
#define QWT_PLOT_CANVAS_H


#include <qframe.h>
#include <qpainterpath.h>

class QwtPlot;
class QPixmap;
class QPainterPath;

/**
 * @brief Canvas of a QwtPlot
 * @details Canvas is the widget where all plot items are displayed
 * @sa QwtPlot::setCanvas(), QwtPlotGLCanvas, QwtPlotOpenGLCanvas
 */
class QWT_EXPORT QwtPlotCanvas : public QFrame, public QwtPlotAbstractCanvas
{
	Q_OBJECT

	Q_PROPERTY(double borderRadius READ borderRadius WRITE setBorderRadius)

public:
	/**
	 * @brief Paint attributes
	 * @details The default setting enables BackingStore and Opaque.
	 * @sa setPaintAttribute(), testPaintAttribute()
	 */
	enum PaintAttribute
	{
		/**
		 * @brief BackingStore
		 * @details Paint double buffered reusing the content of the pixmap buffer when possible.
		 *          Using a backing store might improve the performance significantly,
		 *          when working with widget overlays (like rubber bands).
		 *          Disabling the cache might improve the performance for incremental paints
		 *          (using QwtPlotDirectPainter).
		 * @sa backingStore(), invalidateBackingStore()
		 */
		BackingStore = 1,

		/**
		 * @brief Opaque
		 * @details Try to fill the complete contents rectangle of the plot canvas.
		 *          When using styled backgrounds Qt assumes that the canvas doesn't fill its area
		 *          completely (e.g. because of rounded borders) and fills the area below the canvas.
		 *          When this is done with gradients it might result in a serious performance bottleneck
		 *          — depending on the size.
		 *          When the Opaque attribute is enabled the canvas tries to identify the gaps
		 *          with some heuristics and to fill those only.
		 * @warning Will not work for semitransparent backgrounds.
		 */
		Opaque = 2,

		/**
		 * @brief HackStyledBackground
		 * @details Try to improve painting of styled backgrounds.
		 *          QwtPlotCanvas supports the box model attributes for customizing the layout
		 *          with style sheets. Unfortunately the design of Qt style sheets has no concept
		 *          how to handle backgrounds with rounded corners — beside of padding.
		 *          When HackStyledBackground is enabled the plot canvas tries to separate
		 *          the background from the background border by reverse engineering to paint
		 *          the background before and the border after the plot items.
		 *          In this order the border gets perfectly antialiased and you can avoid
		 *          some pixel artifacts in the corners.
		 */
		HackStyledBackground = 4,

		/**
		 * @brief ImmediatePaint
		 * @details When ImmediatePaint is set replot() calls repaint() instead of update().
		 * @sa replot(), QWidget::repaint(), QWidget::update()
		 */
		ImmediatePaint = 8
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	// Constructor
	explicit QwtPlotCanvas(QwtPlot* = nullptr);
	// Destructor
	~QwtPlotCanvas() override;

	// Set paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	// Test paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Get backing store
	const QPixmap* backingStore() const;
	// Invalidate backing store
	Q_INVOKABLE void invalidateBackingStore();

	// Handle events
	virtual bool event(QEvent*) override;

	// Get border path
	Q_INVOKABLE QPainterPath borderPath(const QRect&) const;

public Q_SLOTS:
	// Replot the canvas
	void replot();

protected:
	/// Paint event handler
	virtual void paintEvent(QPaintEvent*) override;
	/// Resize event handler
	virtual void resizeEvent(QResizeEvent*) override;

	/// Draw border
	virtual void drawBorder(QPainter*) override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotCanvas)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotCanvas::PaintAttributes)

#endif

/*** End of inlined file: qwt_plot_canvas.h ***/


/*** Start of inlined file: qwt_plot_transparent_canvas.h ***/
#ifndef QWT_PLOT_TRANSPARENT_CANVAS_H
#define QWT_PLOT_TRANSPARENT_CANVAS_H


#include <qframe.h>

/**
 * @brief A transparent canvas for QwtPlot
 * @details QwtPlotTransparentCanvas provides a transparent canvas for QwtPlot
 *          that allows the background to show through.
 */
class QWT_EXPORT QwtPlotTransparentCanvas : public QFrame, public QwtPlotAbstractCanvas
{
	Q_OBJECT
public:
	/**
	 * @brief Constructor
	 */
	explicit QwtPlotTransparentCanvas(QwtPlot* plot = nullptr);
	/**
	 * @brief Destructor
	 */
	~QwtPlotTransparentCanvas() override;
public Q_SLOTS:
	/**
	 * @brief Replot the canvas
	 */
	virtual void replot();

protected:
	/**
	 * @brief Paint event handler
	 */
	virtual void paintEvent(QPaintEvent* event) override;
	/**
	 * @brief Draw the border
	 */
	virtual void drawBorder(QPainter* painter) override;
	/**
	 * @brief Get the border path
	 */
	virtual QPainterPath borderPath(const QRect& rect) const;
};

#endif  // QWT_PLOT_TRANSPARENT_CANVAS_H

/*** End of inlined file: qwt_plot_transparent_canvas.h ***/


/*** Start of inlined file: qwt_plot_opengl_canvas.h ***/
#ifndef QWT_PLOT_OPENGL_CANVAS_H
#define QWT_PLOT_OPENGL_CANVAS_H


#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QtOpenGLWidgets/QOpenGLWidget>
#else
#include <QOpenGLWidget>
#endif
#include <QSurfaceFormat>
#include <QPainterPath>

class QwtPlot;

/**
 * @brief An alternative canvas for a QwtPlot derived from QOpenGLWidget
 * @details Even if QwtPlotOpenGLCanvas is not derived from QFrame it imitates
 *          its API. When using style sheets it supports the box model - beside
 *          backgrounds with rounded borders.
 *
 * @sa QwtPlot::setCanvas(), QwtPlotCanvas, QwtPlotCanvas::OpenGLBuffer
 *
 * @note Another way for getting hardware accelerated graphics is using
 *       an OpenGL offscreen buffer ( QwtPlotCanvas::OpenGLBuffer ) with QwtPlotCanvas.
 *       Performance is worse, than rendering straight to a QOpenGLWidget, but is usually
 *       better integrated into a desktop application.
 */
class QWT_EXPORT QwtPlotOpenGLCanvas : public QOpenGLWidget, public QwtPlotAbstractGLCanvas
{
	Q_OBJECT

	Q_PROPERTY(QFrame::Shadow frameShadow READ frameShadow WRITE setFrameShadow)
	Q_PROPERTY(QFrame::Shape frameShape READ frameShape WRITE setFrameShape)
	Q_PROPERTY(int lineWidth READ lineWidth WRITE setLineWidth)
	Q_PROPERTY(int midLineWidth READ midLineWidth WRITE setMidLineWidth)
	Q_PROPERTY(int frameWidth READ frameWidth)
	Q_PROPERTY(QRect frameRect READ frameRect DESIGNABLE false)

	Q_PROPERTY(double borderRadius READ borderRadius WRITE setBorderRadius)

public:
	/**
	 * @brief Constructor
	 * @details The surface format, including its sample count, is inherited
	 *          from QSurfaceFormat::defaultFormat().
	 */
	explicit QwtPlotOpenGLCanvas(QwtPlot* = nullptr);
	/**
	 * @brief Constructor with surface format
	 */
	explicit QwtPlotOpenGLCanvas(const QSurfaceFormat&, QwtPlot* = nullptr);
	/**
	 * @brief Constructor with a number of samples
	 * @details The sample count is applied on top of the current surface format.
	 *          Values below -1 are normalized to -1; 0 disables multisampling.
	 */
	explicit QwtPlotOpenGLCanvas(int samples, QwtPlot* = nullptr);
	/**
	 * @brief Destructor
	 */
	~QwtPlotOpenGLCanvas() override;

	/**
	 * @brief Invalidate the backing store
	 */
	Q_INVOKABLE virtual void invalidateBackingStore() override;
	/**
	 * @brief Get the border path
	 */
	Q_INVOKABLE QPainterPath borderPath(const QRect&) const;

	/**
	 * @brief Handle events
	 */
	virtual bool event(QEvent*) override;

public Q_SLOTS:
	/**
	 * @brief Replot the canvas
	 */
	void replot();

protected:
	/**
	 * @brief Handle paint events
	 */
	virtual void paintEvent(QPaintEvent*) override;

	/**
	 * @brief Initialize OpenGL
	 */
	virtual void initializeGL() override;
	/**
	 * @brief Paint OpenGL
	 */
	virtual void paintGL() override;
	/**
	 * @brief Resize OpenGL
	 */
	virtual void resizeGL(int width, int height) override;

private:
	/**
	 * @brief Initialize the canvas
	 */
	void init(const QSurfaceFormat&);
	/**
	 * @brief Clear the backing store
	 */
	virtual void clearBackingStore() override;

	QWT_DECLARE_PRIVATE(QwtPlotOpenGLCanvas)
};

#endif

/*** End of inlined file: qwt_plot_opengl_canvas.h ***/

// QwtPlotGLCanvas depends on the Qt5-only QGLWidget (<qgl.h>), excluded on Qt6
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)

/*** Start of inlined file: qwt_plot_glcanvas.h ***/
#ifndef QWT_PLOT_GLCANVAS_H
#define QWT_PLOT_GLCANVAS_H


#include <qgl.h>
#include <qpainterpath.h>

class QwtPlot;

/**
 * @brief An alternative canvas for a QwtPlot derived from QGLWidget
 * @details QwtPlotGLCanvas implements the very basics to act as canvas
 *          inside of a QwtPlot widget. It might be extended to a full
 *          featured alternative to QwtPlotCanvas in a future version of Qwt.
 *
 *          Even if QwtPlotGLCanvas is not derived from QFrame it imitates
 *          its API. When using style sheets it supports the box model - beside
 *          backgrounds with rounded borders.
 *
 *          Since Qt 5.4 QOpenGLWidget is available, that is used by QwtPlotOpenGLCanvas.
 *
 * @sa QwtPlot::setCanvas(), QwtPlotCanvas, QwtPlotOpenGLCanvas
 *
 * @note With Qt4 you might want to use the QPaintEngine::OpenGL paint engine
 *       ( see QGL::setPreferredPaintEngine() ). On a Linux test system
 *       QPaintEngine::OpenGL2 shows very basic problems like translated
 *       geometries.
 *
 * @note Another way for getting hardware accelerated graphics is using
 *       an OpenGL offscreen buffer ( QwtPlotCanvas::OpenGLBuffer ) with QwtPlotCanvas.
 *       Performance is worse, than rendering straight to a QGLWidget, but is usually
 *       better integrated into a desktop application.
 */
class QWT_EXPORT QwtPlotGLCanvas : public QGLWidget, public QwtPlotAbstractGLCanvas
{
	Q_OBJECT

	Q_PROPERTY(QFrame::Shadow frameShadow READ frameShadow WRITE setFrameShadow)
	Q_PROPERTY(QFrame::Shape frameShape READ frameShape WRITE setFrameShape)
	Q_PROPERTY(int lineWidth READ lineWidth WRITE setLineWidth)
	Q_PROPERTY(int midLineWidth READ midLineWidth WRITE setMidLineWidth)
	Q_PROPERTY(int frameWidth READ frameWidth)
	Q_PROPERTY(QRect frameRect READ frameRect DESIGNABLE false)

	Q_PROPERTY(double borderRadius READ borderRadius WRITE setBorderRadius)

public:
	/**
	 * @brief Constructor
	 */
	explicit QwtPlotGLCanvas(QwtPlot* = nullptr);
	/**
	 * @brief Constructor with QGLFormat
	 */
	explicit QwtPlotGLCanvas(const QGLFormat&, QwtPlot* = nullptr);
	/**
	 * @brief Destructor
	 */
	~QwtPlotGLCanvas() override;

	/**
	 * @brief Invalidate the backing store
	 */
	Q_INVOKABLE virtual void invalidateBackingStore() override;
	/**
	 * @brief Get the border path
	 */
	Q_INVOKABLE QPainterPath borderPath(const QRect&) const;

	/**
	 * @brief Handle events
	 */
	virtual bool event(QEvent*) override;

public Q_SLOTS:
	/**
	 * @brief Replot the canvas
	 */
	void replot();

protected:
	/**
	 * @brief Paint event handler
	 */
	virtual void paintEvent(QPaintEvent*) override;

	/**
	 * @brief Initialize OpenGL
	 */
	virtual void initializeGL() override;
	/**
	 * @brief Paint OpenGL scene
	 */
	virtual void paintGL() override;
	/**
	 * @brief Resize OpenGL view
	 */
	virtual void resizeGL(int width, int height) override;

private:
	/**
	 * @brief Initialize the canvas
	 */
	void init();
	/**
	 * @brief Clear the backing store
	 */
	virtual void clearBackingStore() override;

	QWT_DECLARE_PRIVATE(QwtPlotGLCanvas)
};

#endif

/*** End of inlined file: qwt_plot_glcanvas.h ***/


#endif


/*** Start of inlined file: qwt_plot_legenditem.h ***/
#ifndef QWT_PLOT_LEGEND_ITEM_H
#define QWT_PLOT_LEGEND_ITEM_H


class QFont;

/**
 * @brief A class which draws a legend inside the plot canvas
 * @details QwtPlotLegendItem can be used to draw a legend inside the plot canvas.
 *          It can be used together with a QwtLegend or instead of it
 *          to have more space for the plot canvas.
 *
 *          In opposite to QwtLegend the legend item is not interactive.
 *          To identify mouse clicks on a legend item an event filter
 *          needs to be installed catching mouse events on the plot canvas.
 *          The geometries of the legend items are available using
 *          legendGeometries().
 *
 *          The legend item is aligned to plot canvas according to
 *          its alignment() flags. It might have a background for the
 *          complete legend ( usually semi transparent ) or for
 *          each legend item.
 *
 * @note An external QwtLegend with a transparent background
 *       on top the plot canvas might be another option
 *       with a similar effect.
 *
 */

class QWT_EXPORT QwtPlotLegendItem : public QwtPlotItem
{
public:
	/**
	 * @brief Background mode
	 * @details Depending on the mode the complete legend or each item
	 *          might have an background.
	 *
	 *          The default setting is LegendBackground.
	 *
	 * @sa setBackgroundMode(), setBackgroundBrush(), drawBackground()
	 *
	 */
	enum BackgroundMode
	{
		/// The legend has a background
		LegendBackground,

		/// Each item has a background
		ItemBackground
	};

	/// Constructor
	explicit QwtPlotLegendItem();
	/// Destructor
	~QwtPlotLegendItem() override;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Set the alignment in canvas
	void setAlignmentInCanvas(Qt::Alignment);
	/// Get the alignment in canvas
	Qt::Alignment alignmentInCanvas() const;

	/// Set the offset in canvas
	void setOffsetInCanvas(Qt::Orientations, int numPixels);
	/// Get the offset in canvas
	int offsetInCanvas(Qt::Orientation) const;

	/// Set the maximum number of columns
	void setMaxColumns(uint);
	/// Get the maximum number of columns
	uint maxColumns() const;

	/// Set the margin
	void setMargin(int);
	/// Get the margin
	int margin() const;

	/// Set the spacing
	void setSpacing(int);
	/// Get the spacing
	int spacing() const;

	/// Set the item margin
	void setItemMargin(int);
	/// Get the item margin
	int itemMargin() const;

	/// Set the item spacing
	void setItemSpacing(int);
	/// Get the item spacing
	int itemSpacing() const;

	/// Set the font
	void setFont(const QFont&);
	/// Get the font
	QFont font() const;

	/// Set the border radius
	void setBorderRadius(double);
	/// Get the border radius
	double borderRadius() const;

	/// Set the border pen
	void setBorderPen(const QPen&);
	/// Get the border pen
	QPen borderPen() const;

	/// Set the background brush
	void setBackgroundBrush(const QBrush&);
	/// Get the background brush
	QBrush backgroundBrush() const;

	/// Set the background mode
	void setBackgroundMode(BackgroundMode);
	/// Get the background mode
	BackgroundMode backgroundMode() const;

	/// Set the text pen
	void setTextPen(const QPen&);
	/// Get the text pen
	QPen textPen() const;

	/// Draw the legend item
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	/// Clear the legend
	void clearLegend();

	/// Update the legend
	virtual void updateLegend(const QwtPlotItem*, const QList< QwtLegendData >&) override;

	/// Get the geometry
	virtual QRect geometry(const QRectF& canvasRect) const;

	/// Get the minimum size
	virtual QSize minimumSize(const QwtLegendData&) const;
	/// Get the height for width
	virtual int heightForWidth(const QwtLegendData&, int width) const;

	/// Get the plot items
	QList< const QwtPlotItem* > plotItems() const;
	/// Get the legend geometries
	QList< QRect > legendGeometries(const QwtPlotItem*) const;

protected:
	/// Draw the legend data
	virtual void drawLegendData(QPainter*, const QwtPlotItem*, const QwtLegendData&, const QRectF&) const;

	/// Draw the background
	virtual void drawBackground(QPainter*, const QRectF& rect) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotLegendItem)
};

#endif

/*** End of inlined file: qwt_plot_legenditem.h ***/


/*** Start of inlined file: qwt_plot_seriesitem.h ***/
#ifndef QWT_PLOT_SERIES_ITEM_H
#define QWT_PLOT_SERIES_ITEM_H



#include <qstring.h>

class QwtScaleDiv;

/**
 * @brief Base class for plot items representing a series of samples
 * @details QwtPlotSeriesItem is the base class for plot items that represent a series of samples,
 *          such as curves, bars, and other data visualization elements.
 */
class QWT_EXPORT QwtPlotSeriesItem : public QwtPlotItem, public virtual QwtAbstractSeriesStore
{
public:
	// Constructor
	explicit QwtPlotSeriesItem(const QString& title = QString());
	// Constructor with title
	explicit QwtPlotSeriesItem(const QwtText& title);

	// Destructor
	~QwtPlotSeriesItem() override;

	// Set the orientation
	void setOrientation(Qt::Orientation);
	// Get the orientation
	Qt::Orientation orientation() const;

	// Draw the series item
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	/**
	 * @brief Draw a subset of the samples
	 * @param painter Painter
	 * @param xMap Maps x-values into pixel coordinates.
	 * @param yMap Maps y-values into pixel coordinates.
	 * @param canvasRect Contents rectangle of the canvas
	 * @param from Index of the first point to be painted
	 * @param to Index of the last point to be painted. If to < 0 the
	 *           curve will be painted to its last point.
	 */
	virtual void drawSeries(QPainter* painter,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const = 0;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Update the scale divisions
	virtual void updateScaleDiv(const QwtScaleDiv&, const QwtScaleDiv&) override;

protected:
	virtual void dataChanged() override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotSeriesItem)
};

#endif

/*** End of inlined file: qwt_plot_seriesitem.h ***/


/*** Start of inlined file: qwt_plot_abstract_barchart.h ***/
#ifndef QWT_PLOT_ABSTRACT_BAR_CHART_H
#define QWT_PLOT_ABSTRACT_BAR_CHART_H


/**
 * @brief Abstract base class for bar chart items
 * @details In opposite to almost all other plot items bar charts can't be
 *          displayed inside of their bounding rectangle and need a special
 *          API how to calculate the width of the bars and how they affect
 *          the layout of the attached plot.
 */
class QWT_EXPORT QwtPlotAbstractBarChart : public QwtPlotSeriesItem
{
public:
	/*!
		@brief Mode how to calculate the bar width

		setLayoutPolicy(), setLayoutHint(), barWidthHint()
	 */
	enum LayoutPolicy
	{
		/*!
		   The sample width is calculated by dividing the bounding rectangle
		   by the number of samples. The layoutHint() is used as a minimum width
		   in paint device coordinates.

		   @sa boundingRectangle()
		 */
		AutoAdjustSamples,

		/*!
		   layoutHint() defines an interval in axis coordinates
		 */
		ScaleSamplesToAxes,

		/*!
		   The bar width is calculated by multiplying layoutHint()
		   with the height or width of the canvas.

		   @sa boundingRectangle()
		 */
		ScaleSampleToCanvas,

		/*!
		   layoutHint() defines a fixed width in paint device coordinates.
		 */
		FixedSampleSize
	};

	// Constructor with title
	explicit QwtPlotAbstractBarChart(const QwtText& title);
	// Destructor
	~QwtPlotAbstractBarChart() override;

	// Set the layout policy for bar width calculation
	void setLayoutPolicy(LayoutPolicy);
	// Get the layout policy
	LayoutPolicy layoutPolicy() const;

	// Set the layout hint for bar width calculation
	void setLayoutHint(double);
	// Get the layout hint
	double layoutHint() const;

	// Set the spacing between bars
	void setSpacing(int);
	// Get the spacing between bars
	int spacing() const;

	// Set the margin around the bars
	void setMargin(int);
	// Get the margin around the bars
	int margin() const;

	// Set the baseline value for the bars
	void setBaseline(double);
	// Get the baseline value
	double baseline() const;

	// Calculate canvas margin hint for layout
	virtual void getCanvasMarginHint(const QwtScaleMap& xMap,
									 const QwtScaleMap& yMap,
									 const QRectF& canvasRect,
									 double& left,
									 double& top,
									 double& right,
									 double& bottom) const override;

protected:
	double sampleWidth(const QwtScaleMap& map, double canvasSize, double boundingSize, double value) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotAbstractBarChart)
};

#endif

/*** End of inlined file: qwt_plot_abstract_barchart.h ***/


/*** Start of inlined file: qwt_plot_barchart.h ***/
#ifndef QWT_PLOT_BAR_CHART_H
#define QWT_PLOT_BAR_CHART_H


class QwtColumnRect;
template< typename T >
class QwtSeriesData;

/**
 * @brief QwtPlotBarChart displays a series of values as bars
 * @details Each bar might be customized individually by implementing
 *          a specialSymbol(). Otherwise it is rendered using a default symbol.
 *
 *          Depending on its orientation() the bars are displayed horizontally
 *          or vertically. The bars cover the interval between the baseline()
 *          and the value.
 *
 *          By activating the LegendBarTitles mode each sample will have
 *          its own entry on the legend.
 *
 *          The most common use case of a bar chart is to display a
 *          list of y coordinates, where the x coordinate is simply the index
 *          in the list. But for other situations ( f.e. when values are related
 *          to dates ) it is also possible to set x coordinates explicitly.
 *
 * @sa QwtPlotMultiBarChart, QwtPlotHistogram, QwtPlotCurve::Sticks,
 *     QwtPlotSeriesItem::orientation(), QwtPlotAbstractBarChart::baseline()
 */
class QWT_EXPORT QwtPlotBarChart : public QwtPlotAbstractBarChart, public QwtSeriesStore< QPointF >
{
public:
	/**
	 * @brief Legend modes
	 * @details The default setting is QwtPlotBarChart::LegendChartTitle.
	 * @sa setLegendMode(), legendMode()
	 */
	enum LegendMode
	{
		/**
		 * One entry on the legend showing the default symbol
		 * and the title() of the chart
		 * @sa QwtPlotItem::title()
		 */
		LegendChartTitle,

		/**
		 * One entry for each value showing the individual symbol
		 * of the corresponding bar and the bar title.
		 * @sa specialSymbol(), barTitle()
		 */
		LegendBarTitles
	};

	// Constructor
	explicit QwtPlotBarChart(const QString& title = QString());
	// Constructor with QwtText title
	explicit QwtPlotBarChart(const QwtText& title);

	// Destructor
	~QwtPlotBarChart() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Attach the bar chart to a plot (applies color cycle if pen/brush not user-set)
	void attach(QwtPlot* plot) override;

	// Set samples from QVector<QPointF>
	void setSamples(const QVector< QPointF >&);
	// Set samples from QVector<double>
	void setSamples(const QVector< double >&);
	// Set samples from QwtSeriesData
	void setSamples(QwtSeriesData< QPointF >*);

	// Set symbol
	void setSymbol(QwtColumnSymbol*);
	// Get symbol
	const QwtColumnSymbol* symbol() const;

	// Set pen
	void setPen(const QPen& p);
	// Get pen
	QPen pen() const;

	// Set brush
	void setBrush(const QBrush& b);
	// Get brush
	QBrush brush() const;

	// Set frame style
	void setFrameStyle(QwtColumnSymbol::FrameStyle f);
	// Get frame style
	QwtColumnSymbol::FrameStyle frameStyle() const;

	// Set legend mode
	void setLegendMode(LegendMode);
	// Get legend mode
	LegendMode legendMode() const;

	// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Get special symbol for a sample
	virtual QwtColumnSymbol* specialSymbol(int sampleIndex, const QPointF&) const;

	// Get bar title for a sample
	virtual QwtText barTitle(int sampleIndex) const;

protected:
	/// Draw a sample
	virtual void drawSample(QPainter* painter,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							const QwtInterval& boundingInterval,
							int index,
							const QPointF& sample) const;

	/// Draw a bar
	virtual void drawBar(QPainter*, int sampleIndex, const QPointF& sample, const QwtColumnRect&) const;

	/// Get column rectangle
	QwtColumnRect columnRect(const QwtScaleMap& xMap,
							 const QwtScaleMap& yMap,
							 const QRectF& canvasRect,
							 const QwtInterval& boundingInterval,
							 const QPointF& sample) const;

	/// Get legend data
	QList< QwtLegendData > legendData() const override;
	/// Get legend icon
	QwtGraphic legendIcon(int index, const QSizeF&) const override;

private:
	/// Initialize the bar chart
	void init();

	QWT_DECLARE_PRIVATE(QwtPlotBarChart)
};

#endif

/*** End of inlined file: qwt_plot_barchart.h ***/


/*** Start of inlined file: qwt_plot_curve.h ***/
#ifndef QWT_PLOT_CURVE_H
#define QWT_PLOT_CURVE_H


#include <qstring.h>

class QwtScaleMap;
class QwtSymbol;
class QwtCurveFitter;
template< typename T >
class QwtSeriesData;
class QwtText;
class QPainter;
class QPolygonF;
class QPen;

/**
 * @brief A plot item, that represents a series of points
 * @details A curve is the representation of a series of points in the x-y
 * plane. It supports different display styles, interpolation ( f.e. spline )
 *          and symbols.
 *
 * @par Usage
 * <dl><dt>a) Assign curve properties</dt>
 * <dd>When a curve is created, it is configured to draw black solid lines
 * with in QwtPlotCurve::Lines style and no symbols.
 * You can change this by calling
 * setPen(), setStyle() and setSymbol().</dd>
 * <dt>b) Connect/Assign data.</dt>
 * <dd>QwtPlotCurve gets its points using a QwtSeriesData object offering
 * a bridge to the real storage of the points ( like QAbstractItemModel ).
 * There are several convenience classes derived from QwtSeriesData, that also
 * store the points inside ( like QStandardItemModel ). QwtPlotCurve also offers
 * a couple of variations of setSamples(), that build QwtSeriesData objects from
 * arrays internally.</dd>
 * <dt>c) Attach the curve to a plot</dt>
 * <dd>See QwtPlotItem::attach()
 * </dd></dl>
 *
 * @par Example:
 * see examples/bode
 *
 * @sa QwtPointSeriesData, QwtSymbol, QwtScaleMap
 */
class QWT_EXPORT QwtPlotCurve : public QwtPlotSeriesItem, public QwtSeriesStore< QPointF >
{
public:
	/**
	 * @brief Curve styles
	 * @sa setStyle(), style()
	 */
	enum CurveStyle
	{
		/**
		 * Don't draw a curve. Note: This doesn't affect the symbols.
		 */
		NoCurve = -1,

		/**
		 * Connect the points with straight lines. The lines might
		 * be interpolated depending on the 'Fitted' attribute. Curve
		 * fitting can be configured using setCurveFitter().
		 */
		Lines,

		/**
		 * Draw vertical or horizontal sticks ( depending on the
		 * orientation() ) from a baseline which is defined by setBaseline().
		 */
		Sticks,

		/**
		 * Connect the points with a step function. The step function
		 * is drawn from the left to the right or vice versa,
		 * depending on the QwtPlotCurve::Inverted attribute.
		 */
		Steps,

		/**
		 * Draw dots at the locations of the data points. Note:
		 * This is different from a dotted line (see setPen()), and faster
		 * as a curve in QwtPlotCurve::NoStyle style and a symbol
		 * painting a point.
		 */
		Dots,

		/**
		 * Styles >= QwtPlotCurve::UserCurve are reserved for derived
		 * classes of QwtPlotCurve that overload drawCurve() with
		 * additional application specific curve types.
		 */
		UserCurve = 100
	};

	/**
	 * @brief Attribute for drawing the curve
	 * @sa setCurveAttribute(), testCurveAttribute(), curveFitter()
	 */
	enum CurveAttribute
	{
		/**
		 * For QwtPlotCurve::Steps only.
		 * Draws a step function from the right to the left.
		 */
		Inverted = 0x01,

		/**
		 * Only in combination with QwtPlotCurve::Lines
		 * A QwtCurveFitter tries to
		 * interpolate/smooth the curve, before it is painted.
		 *
		 * @note Curve fitting requires temporary memory
		 * for calculating coefficients and additional points.
		 * If painting in QwtPlotCurve::Fitted mode is slow it might be better
		 * to fit the points, before they are passed to QwtPlotCurve.
		 */
		Fitted = 0x02,

		/**
		 * For Lines and Steps style only.
		 * Samples with NaN/Inf coordinates mark gaps: instead of
		 * connecting the neighboring finite samples with a bridging
		 * line, every run of consecutive finite samples is rendered
		 * as an independent polyline and gaps stay blank.
		 *
		 * Without this attribute gaps are bridged, what is the
		 * default behavior of all paint attribute filtering modes.
		 *
		 * Each run is smoothed, fitted, clipped and filled on its own,
		 * so neither the smoothing kernel nor the fill area crosses a
		 * gap. Downsampling budgets also apply per run - short runs
		 * fall back to simpler filtering algorithms.
		 *
		 * The Dots and Sticks styles are not affected, as they draw
		 * per sample and skip NaN/Inf samples anyway.
		 *
		 * @note The finite sample runs are cached and recomputed
		 *       whenever the series data is set ( setSamples()/setData() ).
		 *
		 * Example:
		 * @code
		 * QwtPlotCurve* curve = new QwtPlotCurve();
		 * curve->setSamples( x, y );            // y contains qQNaN() gaps
		 * curve->setCurveAttribute( QwtPlotCurve::BreakAtNan, true );
		 * curve->attach( plot );
		 * @endcode
		 */
		BreakAtNan = 0x04
	};

	Q_DECLARE_FLAGS(CurveAttributes, CurveAttribute)

	/**
	 * @brief Attributes how to represent the curve on the legend
	 * @sa setLegendAttribute(), testLegendAttribute(),
	 *     QwtPlotItem::legendData(), legendIcon()
	 */

	enum LegendAttribute
	{
		/**
		 * QwtPlotCurve tries to find a color representing the curve
		 * and paints a rectangle with it.
		 */
		LegendNoAttribute = 0x00,

		/**
		 * If the style() is not QwtPlotCurve::NoCurve a line
		 * is painted with the curve pen().
		 */
		LegendShowLine = 0x01,

		/**
		 * If the curve has a valid symbol it is painted.
		 */
		LegendShowSymbol = 0x02,

		/**
		 * If the curve has a brush a rectangle filled with the
		 * curve brush() is painted.
		 */
		LegendShowBrush = 0x04
	};

	Q_DECLARE_FLAGS(LegendAttributes, LegendAttribute)

	/**
	 * @brief Attributes to modify the drawing algorithm
	 * @details The default setting enables ClipPolygons | FilterPointsLTTB
	 * @sa setPaintAttribute(), testPaintAttribute()
	 */
	enum PaintAttribute
	{
		/**
		 * Clip polygons before painting them. In situations, where points
		 * are far outside the visible area (f.e when zooming deep) this
		 * might be a substantial improvement for the painting performance
		 */
		ClipPolygons = 0x01,

		/**
		 * Tries to reduce the data that has to be painted, by sorting out
		 * duplicates, or paintings outside the visible area. Might have a
		 * notable impact on curves with many close points.
		 * Only a couple of very basic filtering algorithms are implemented.
		 */
		FilterPoints = 0x02,

		/**
		 * Minimize memory usage that is temporarily needed for the
		 * translated points, before they get painted.
		 * This might slow down the performance of painting
		 */
		MinimizeMemory = 0x04,

		/**
		 * Render the points to a temporary image and paint the image.
		 * This is a very special optimization for Dots style, when
		 * having a huge amount of points.
		 * With a reasonable number of points QPainter::drawPoints()
		 * will be faster.
		 */
		ImageBuffer = 0x08,

		/**
		 * More aggressive point filtering trying to filter out
		 * intermediate points, accepting minor visual differences.
		 *
		 * Has only an effect, when drawing the curve to a paint device
		 * in integer coordinates ( f.e. all widgets on screen ) using the fact,
		 * that consecutive points are often mapped to the same x or y coordinate.
		 * Each chunk of samples mapped to the same coordinate can be reduced to
		 * 4 points ( first, min, max last ).
		 *
		 * In the worst case the polygon to be rendered will be 4 times the width
		 * of the plot canvas.
		 *
		 * The algorithm is very fast and effective for huge datasets, and can be
		 * used inside a replot cycle.
		 *
		 * @deprecated Superseded by FilterPointsAdaptive: reducing each chunk to
		 *             integer first/min/max/last quadruples produces 1px
		 *             staircase artifacts for oversampled smooth curves.
		 *             Kept for compatibility for at least one version cycle.
		 *
		 * @note Implemented for QwtPlotCurve::Lines only
		 * @note As this algo replaces many small lines by a long one
		 *      a nasty bug of the raster paint engine ( Qt 4.8, Qt 5.1 - 5.3 )
		 *      becomes more dominant. For these versions the bug can be
		 *      worked around by enabling the QwtPainter::polylineSplitting() mode.
		 */
		FilterPointsAggressive = 0x10,

		/**
		 * Pixel-column based downsampling for extreme performance.
		 *
		 * Allocates a bin array indexed by pixel column and stores
		 * first/min/max/last Y per column. Each column produces at most 4 points.
		 * Combined with binary-search visible range for monotonic X data.
		 *
		 * Columns holding more than one point are emitted as a cluster in the
		 * layout of the adaptive sampling of QCustomPlot: min and max at fixed
		 * sub pixel positions ( +0.25 / +0.75 ), so that the vertical stroke of
		 * a column stays inside its pixel, plus the real first/last point only
		 * where the neighbor column is empty or holds a single point.
		 *
		 * Output size: ~4 * canvasWidth points regardless of input size.
		 * This is the fastest algorithm for datasets exceeding 100k points.
		 *
		 * @deprecated Superseded by FilterPointsAdaptive: the min/max envelope
		 *             per pixel column discards the sample order and shape,
		 *             producing ( milder ) staircase artifacts of the same family
		 *             as FilterPointsAggressive for oversampled smooth curves.
		 *             Kept for compatibility for at least one version cycle.
		 *
		 * @note Implemented for QwtPlotCurve::Lines only
		 * @note Overrides FilterPointsAggressive when both are set
		 */
		FilterPointsPixel = 0x20,

		/**
		 * Largest-Triangle-Three-Buckets (LTTB) downsampling with extreme guard.
		 *
		 * Divides the visible data range into N equal-count buckets and keeps
		 * the sample of each bucket, that forms the largest triangle with the
		 * previously selected point and the average of the next bucket.
		 * The first and last sample are always kept.
		 * N is auto-calculated as 4 * canvasWidth.
		 *
		 * Classic LTTB does not guarantee that local extremes survive. The
		 * implementation therefore records the y-minimum and y-maximum of
		 * every bucket during the first pass and inserts an extreme in sample
		 * order when it deviates by more than one device pixel from the base
		 * polyline of its neighboring selected points. Global visible extremes
		 * are always prioritized. At most one extra point per device pixel
		 * column is added, so the output size is bounded by
		 * 4 * xPixels + max( 2, xPixels ) - at most about 5 * width points.
		 *
		 * Output size: ~N points + a bounded number of guarded extremes.
		 * O(n) time complexity (two passes over the samples + O(N) guard).
		 * Preserves the visual shape of the curve ( f.e. narrow peaks )
		 * much better than the MinMax bucket algorithm, at the cost of
		 * being somewhat slower than the SIMD accelerated MinMax buckets.
		 * Unlike FilterPointsAdaptive its output budget is fixed and does not
		 * depend on the vertical travel of the curve, which makes it the
		 * predictable default for dense scientific data.
		 *
		 * @note Implemented for QwtPlotCurve::Lines only
		 * @note Overrides FilterPointsAggressive when both are set
		 */
		FilterPointsLTTB = 0x40,

		/**
		 * MinMax bucket downsampling.
		 *
		 * Divides the visible data range into N equal-count buckets
		 * and keeps the min-Y and max-Y point from each bucket.
		 * N is auto-calculated as 2 * canvasWidth.
		 *
		 * Output size: ~2 * N points. O(n) time complexity.
		 * Preserves the extremes of each bucket, but may collapse
		 * narrow peaks into vertical strokes.
		 *
		 * This is the algorithm that was behind FilterPointsLTTB
		 * up to v7.4.2.
		 *
		 * @note Implemented for QwtPlotCurve::Lines only
		 * @note Overrides FilterPointsAggressive when both are set
		 */
		FilterPointsMinMaxLTTB = 0x80,

		/**
		 * Adaptive column reduce downsampling.
		 *
		 * Single pass O(n) algorithm designed for the display quality of
		 * oversampled curves ( f.e. smooth spectra with many samples per peak ),
		 * all pixel quantities in device pixels:
		 *
		 * - Density gate: when the visible samples are not denser than 2 points
		 *   per device pixel column the curve is painted 1:1 without any
		 *   reduction - zooming in always restores full fidelity.
		 * - Otherwise the samples are clustered by device pixel column. Inside a
		 *   cluster the first sample, every sample whose mapped y differs by at
		 *   least 1 device pixel from the last kept sample and the last sample
		 *   are kept - in their original order and at their real sub pixel
		 *   coordinates. Ramps stay ramps: no 1px staircase artifacts like with
		 *   the min/max envelope per column ( FilterPointsPixel,
		 *   FilterPointsAggressive ).
		 * - High frequency noise inside one column falls back to an ordered
		 *   first/min/max/last quadruple, bounding the output to at most K + 1
		 *   points per column ( K = 4 + column span in device pixels ).
		 *
		 * The deviation from the original curve is bounded by 1 device pixel
		 * vertically and one column horizontally. For smooth data the output
		 * size is roughly the vertical pixel travel - typically larger than
		 * FilterPointsLTTB ( the price of the shape preservation ), but far
		 * below the unreduced point count. The output budget is not a fixed
		 * multiple of the canvas width: multi-peak or high frequency data can
		 * emit many more points and take longer to rasterize than the default
		 * LTTB. Use it for oversampled smooth spectra and whenever the highest
		 * fidelity is worth that data-dependent cost; use FilterPointsLTTB or
		 * FilterPointsMinMaxLTTB when a hard output / frame-time bound matters.
		 *
		 * @note Implemented for QwtPlotCurve::Lines only
		 * @note Overrides all other FilterPoints reductions when both are set
		 */
		FilterPointsAdaptive = 0x100,
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/**
	 * @brief Algorithm for smoothing the rendered polyline
	 * @details The smoothing is applied to the polyline that has been
	 *          downsampled and translated to paint coordinates. It targets
	 *          the pixel level noise of curves with many samples
	 *          ( f.e. spectra with random jitter ), while the sample data
	 *          itself is not modified.
	 *
	 *          In contrast to the Fitted attribute, that interpolates
	 *          through all points, the smoothing algorithms are low pass
	 *          filters. Significant features ( peaks, dips ) are restored
	 *          to their original position and height afterwards, so that
	 *          the smoothing does not distort the curve, see
	 *          setSmoothPreserveThreshold().
	 *
	 *          @note Implemented for QwtPlotCurve::Lines only
	 * @sa setSmoothAlgorithm(), setSmoothWindow(), setSmoothPolynomialOrder(),
	 *     setSmoothPreserveThreshold()
	 */
	enum SmoothAlgorithm
	{
		//! No smoothing ( default )
		NoSmoothing = 0,

		//! Gaussian weighted moving window: strong noise suppression
		GaussianSmoothing,

		/*!
		   Savitzky-Golay local polynomial regression: keeps the height
		   and shape of narrow peaks better than GaussianSmoothing
		 */
		SavitzkyGolaySmoothing
	};

	// Constructor
	explicit QwtPlotCurve(const QString& title = QString());

	// Constructor with QwtText title
	explicit QwtPlotCurve(const QwtText& title);

	// Destructor
	~QwtPlotCurve() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Attach the curve to a plot (applies color cycle if pen not user-set)
	void attach(QwtPlot* plot) override;

	// Set paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);

	// Test paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set legend attribute
	void setLegendAttribute(LegendAttribute, bool on = true);

	// Test legend attribute
	bool testLegendAttribute(LegendAttribute) const;

	// Set legend attributes
	void setLegendAttributes(LegendAttributes);

	// Get legend attributes
	LegendAttributes legendAttributes() const;

	// Set raw samples from double arrays
	void setRawSamples(const double* xData, const double* yData, int size);

	// Set raw samples from float arrays
	void setRawSamples(const float* xData, const float* yData, int size);

	// Set raw samples from double array (y-axis only)
	void setRawSamples(const double* yData, int size);

	// Set raw samples from float array (y-axis only)
	void setRawSamples(const float* yData, int size);

	// Set samples from double arrays
	void setSamples(const double* xData, const double* yData, int size);

	// Set samples from float arrays
	void setSamples(const float* xData, const float* yData, int size);

	// Set samples from double array (y-axis only)
	void setSamples(const double* yData, int size);

	// Set samples from float array (y-axis only)
	void setSamples(const float* yData, int size);

	// Set samples from QVector<double> (y-axis only)
	void setSamples(const QVector< double >& yData);

	// Set samples from QVector<float> (y-axis only)
	void setSamples(const QVector< float >& yData);

	// Set samples from QVector<double> arrays
	void setSamples(const QVector< double >& xData, const QVector< double >& yData);

	// Set samples from QVector<float> arrays
	void setSamples(const QVector< float >& xData, const QVector< float >& yData);

	// Set samples from rvalue QVector<double> arrays
	void setSamples(QVector< double >&& xData, QVector< double >&& yData);

	// Set samples from rvalue QVector<float> arrays
	void setSamples(QVector< float >&& xData, QVector< float >&& yData);

	// Set samples from rvalue QVector<QPointF>
	void setSamples(QVector< QPointF >&&);

	// Set samples from QVector<QPointF>
	void setSamples(const QVector< QPointF >&);

	// Set samples from QwtSeriesData
	void setSamples(QwtSeriesData< QPointF >*);

	// Find the closest point to a position
	virtual int closestPoint(const QPointF& pos, double* dist = nullptr) const;

	// Find the first sample beyond a coordinate in a monotonic curve
	virtual int adjacentPoint(Qt::Orientation orientation, qreal value) const;

	// Interpolate the dependent coordinate at a coordinate in a monotonic curve
	qreal interpolatedValueAt(Qt::Orientation orientation, double value) const;

	// Get minimum x value
	double minXValue() const;

	// Get maximum x value
	double maxXValue() const;

	// Get minimum y value
	double minYValue() const;

	// Get maximum y value
	double maxYValue() const;

	// Set curve attribute
	void setCurveAttribute(CurveAttribute, bool on = true);

	// Test curve attribute
	bool testCurveAttribute(CurveAttribute) const;

	// Set pen
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);

	// Set pen
	void setPen(const QPen&);

	// Get pen
	const QPen& pen() const;

	// Set brush
	void setBrush(const QBrush&);

	// Get brush
	const QBrush& brush() const;

	// Set baseline
	void setBaseline(double);

	// Get baseline
	double baseline() const;

	// Set curve style
	void setStyle(CurveStyle style);

	// Get curve style
	CurveStyle style() const;

	// Set symbol
	void setSymbol(QwtSymbol*);

	// Get symbol
	const QwtSymbol* symbol() const;

	// Set curve fitter
	void setCurveFitter(QwtCurveFitter*);

	// Get curve fitter
	QwtCurveFitter* curveFitter() const;

	// Set the render smoothing algorithm
	void setSmoothAlgorithm(SmoothAlgorithm);

	// Get the render smoothing algorithm
	SmoothAlgorithm smoothAlgorithm() const;

	// Set the smoothing window ( number of polyline points, odd values >= 3 )
	void setSmoothWindow(int numPoints);

	// Get the smoothing window
	int smoothWindow() const;

	// Set the polynomial order for SavitzkyGolaySmoothing
	void setSmoothPolynomialOrder(int order);

	// Get the polynomial order for SavitzkyGolaySmoothing
	int smoothPolynomialOrder() const;

	// Set the feature preservation threshold of the render smoothing
	void setSmoothPreserveThreshold(double threshold);

	// Get the feature preservation threshold of the render smoothing
	double smoothPreserveThreshold() const;

	// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	//! Invalidate data dependent caches when the series has been changed
	virtual void dataChanged() override;

	//! Initialize the curve
	void init();

	//! Draw the curve
	virtual void drawCurve(QPainter*,
						   int style,
						   const QwtScaleMap& xMap,
						   const QwtScaleMap& yMap,
						   const QRectF& canvasRect,
						   int from,
						   int to) const;

	//! Draw symbols
	virtual void drawSymbols(QPainter*,
							 const QwtSymbol&,
							 const QwtScaleMap& xMap,
							 const QwtScaleMap& yMap,
							 const QRectF& canvasRect,
							 int from,
							 int to) const;

	//! Draw lines
	virtual void
	drawLines(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

	//! Draw sticks
	virtual void
	drawSticks(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

	//! Draw dots
	virtual void
	drawDots(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

	//! Draw steps
	virtual void
	drawSteps(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

	//! Fill the curve
	virtual void fillCurve(QPainter*, const QwtScaleMap&, const QwtScaleMap&, const QRectF& canvasRect, QPolygonF&) const;

	//! Close the polyline
	void closePolyline(QPainter*, const QwtScaleMap&, const QwtScaleMap&, QPolygonF&) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotCurve)
};

//! boundingRect().left()
inline double QwtPlotCurve::minXValue() const
{
	return boundingRect().left();
}

//! boundingRect().right()
inline double QwtPlotCurve::maxXValue() const
{
	return boundingRect().right();
}

//! boundingRect().top()
inline double QwtPlotCurve::minYValue() const
{
	return boundingRect().top();
}

//! boundingRect().bottom()
inline double QwtPlotCurve::maxYValue() const
{
	return boundingRect().bottom();
}

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotCurve::PaintAttributes)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotCurve::LegendAttributes)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotCurve::CurveAttributes)

#endif

/*** End of inlined file: qwt_plot_curve.h ***/


/*** Start of inlined file: qwt_plot_graphicitem.h ***/
#ifndef QWT_PLOT_GRAPHIC_ITEM_H
#define QWT_PLOT_GRAPHIC_ITEM_H


#include <qstring.h>

/**
 * @brief A plot item, which displays a recorded sequence of QPainter commands
 * @details QwtPlotGraphicItem renders a sequence of recorded painter commands
 *          into a specific plot area. Recording of painter commands can be
 *          done manually by QPainter or e.g. QSvgRenderer.
 *
 * @sa QwtPlotShapeItem, QwtPlotSvgItem
 *
 */

class QWT_EXPORT QwtPlotGraphicItem : public QwtPlotItem
{
public:
	/**
	 * @brief Constructor
	 *
	 */
	explicit QwtPlotGraphicItem(const QString& title = QString());

	/**
	 * @brief Constructor with QwtText title
	 *
	 */
	explicit QwtPlotGraphicItem(const QwtText& title);

	/**
	 * @brief Destructor
	 *
	 */
	~QwtPlotGraphicItem() override;

	/**
	 * @brief Set graphic with its bounding rectangle
	 *
	 */
	void setGraphic(const QRectF& rect, const QwtGraphic&);

	/**
	 * @brief Get graphic
	 *
	 */
	QwtGraphic graphic() const;

	/**
	 * @brief Get the bounding rectangle
	 *
	 */
	virtual QRectF boundingRect() const override;

	/**
	 * @brief Draw the graphic
	 *
	 */
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	/**
	 * @brief Get the runtime type information
	 *
	 */
	virtual int rtti() const override;

private:
	/**
	 * @brief Initialize the item
	 */
	void init();

	QWT_DECLARE_PRIVATE(QwtPlotGraphicItem)
};

#endif

/*** End of inlined file: qwt_plot_graphicitem.h ***/


/*** Start of inlined file: qwt_plot_grid.h ***/
#ifndef QWT_PLOT_GRID_H
#define QWT_PLOT_GRID_H


class QPainter;
class QPen;
class QwtScaleMap;
class QwtScaleDiv;

/**
 * @brief A class which draws a coordinate grid
 * @details The QwtPlotGrid class can be used to draw a coordinate grid.
 *          A coordinate grid consists of major and minor vertical
 *          and horizontal grid lines. The locations of the grid lines
 *          are determined by the X and Y scale divisions which can
 *          be assigned with setXDiv() and setYDiv().
 *          The draw() member draws the grid within a bounding
 *          rectangle.
 *
 */

class QWT_EXPORT QwtPlotGrid : public QwtPlotItem
{
public:
	// Constructor
	explicit QwtPlotGrid();

	// Destructor
	~QwtPlotGrid() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Enable/disable x-axis grid
	void enableX(bool);

	// Check if x-axis grid is enabled
	bool xEnabled() const;

	// Enable/disable y-axis grid
	void enableY(bool);

	// Check if y-axis grid is enabled
	bool yEnabled() const;

	// Enable/disable minor x-axis grid
	void enableXMin(bool);

	// Check if minor x-axis grid is enabled
	bool xMinEnabled() const;

	// Enable/disable minor y-axis grid
	void enableYMin(bool);

	// Check if minor y-axis grid is enabled
	bool yMinEnabled() const;

	// Set x-axis scale division
	void setXDiv(const QwtScaleDiv&);

	// Get x-axis scale division
	const QwtScaleDiv& xScaleDiv() const;

	// Set y-axis scale division
	void setYDiv(const QwtScaleDiv&);

	// Get y-axis scale division
	const QwtScaleDiv& yScaleDiv() const;

	// Set pen for both major and minor grid lines
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);

	// Set pen for both major and minor grid lines
	void setPen(const QPen&);

	// Set pen for major grid lines
	void setMajorPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);

	// Set pen for major grid lines
	void setMajorPen(const QPen&);

	// Get pen for major grid lines
	const QPen& majorPen() const;

	// Set pen for minor grid lines
	void setMinorPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);

	// Set pen for minor grid lines
	void setMinorPen(const QPen&);

	// Get pen for minor grid lines
	const QPen& minorPen() const;

	// Draw the grid
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	// Update scale divisions
	virtual void updateScaleDiv(const QwtScaleDiv& xScaleDiv, const QwtScaleDiv& yScaleDiv) override;

private:
	/**
	 * @brief Draw grid lines
	 */
	void drawLines(QPainter*, const QRectF&, Qt::Orientation, const QwtScaleMap&, const QList< double >&) const;

	QWT_DECLARE_PRIVATE(QwtPlotGrid)
};

#endif

/*** End of inlined file: qwt_plot_grid.h ***/


/*** Start of inlined file: qwt_plot_directpainter.h ***/
#ifndef QWT_PLOT_DIRECT_PAINTER_H
#define QWT_PLOT_DIRECT_PAINTER_H

#include <qobject.h>

class QRegion;
class QwtPlotSeriesItem;

/**
 * @brief Painter object trying to paint incrementally
 * @details Often applications want to display samples while they are
 *          collected. When there are too many samples complete replots
 *          will be expensive to be processed in a collection cycle.
 *
 *          QwtPlotDirectPainter offers an API to paint
 *          subsets ( f.e all additions points ) without erasing/repainting
 *          the plot canvas.
 *
 *          On certain environments it might be important to calculate a proper
 *          clip region before painting. F.e. for Qt Embedded only the clipped part
 *          of the backing store will be copied to a ( maybe unaccelerated )
 *          frame buffer.
 *
 * @warning Incremental painting will only help when no replot is triggered
 *          by another operation ( like changing scales ) and nothing needs
 *          to be erased.
 */
class QWT_EXPORT QwtPlotDirectPainter : public QObject
{
public:
	/**
	 * @brief Paint attributes
	 * @sa setAttribute(), testAttribute(), drawSeries()
	 */
	enum Attribute
	{
		///< Initializing a QPainter is an expensive operation.
		///< When AtomicPainter is set each call of drawSeries() opens/closes
		///< a temporary QPainter. Otherwise QwtPlotDirectPainter tries to
		///< use the same QPainter as long as possible.
		AtomicPainter = 0x01,

		///< When FullRepaint is set the plot canvas is explicitly repainted
		///< after the samples have been rendered.
		FullRepaint = 0x02,

		///< When QwtPlotCanvas::BackingStore is enabled the painter
		///< has to paint to the backing store and the widget. In certain
		///< situations/environments it might be faster to paint to
		///< the backing store only and then copy the backing store to the canvas.
		///< This flag can also be useful for settings, where Qt fills the
		///< the clip region with the widget background.
		CopyBackingStore = 0x04
	};

	Q_DECLARE_FLAGS(Attributes, Attribute)

	// Constructor
	explicit QwtPlotDirectPainter(QObject* parent = nullptr);

	// Destructor
	~QwtPlotDirectPainter() override;

	// Set attribute
	void setAttribute(Attribute, bool on);

	// Test attribute
	bool testAttribute(Attribute) const;

	// Set clipping
	void setClipping(bool);

	// Check if clipping is enabled
	bool hasClipping() const;

	// Set clip region
	void setClipRegion(const QRegion&);

	// Get clip region
	QRegion clipRegion() const;

	// Draw series
	void drawSeries(QwtPlotSeriesItem*, int from, int to);

	// Reset the painter
	void reset();

	// Event filter
	virtual bool eventFilter(QObject*, QEvent*) override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotDirectPainter)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotDirectPainter::Attributes)

#endif

/*** End of inlined file: qwt_plot_directpainter.h ***/


/*** Start of inlined file: qwt_plot_histogram.h ***/
#ifndef QWT_PLOT_HISTOGRAM_H
#define QWT_PLOT_HISTOGRAM_H


class QwtColumnSymbol;
class QwtColumnRect;
class QColor;
class QPolygonF;

#if QT_VERSION < 0x060000
template< typename T >
class QVector;
#endif

/**
 * @brief QwtPlotHistogram represents a series of samples, where an interval
 *        is associated with a value ( \f$y = f([x1,x2])\f$ )
 * @details The representation depends on the style() and an optional symbol()
 *          that is displayed for each interval.
 *
 * @note The term "histogram" is used in a different way in the areas of
 *       digital image processing and statistics. Wikipedia introduces the
 *       terms "image histogram" and "color histogram" to avoid confusions.
 *       While "image histograms" can be displayed by a QwtPlotCurve there
 *       is no applicable plot item for a "color histogram" yet.
 *
 * @sa QwtPlotBarChart, QwtPlotMultiBarChart
 *
 */

class QWT_EXPORT QwtPlotHistogram : public QwtPlotSeriesItem, public QwtSeriesStore< QwtIntervalSample >
{
public:
	/**
	 * @brief Histogram styles
	 * @details The default style is QwtPlotHistogram::Columns.
	 * @sa setStyle(), style(), setSymbol(), symbol(), setBaseline()
	 *
	 */
	enum HistogramStyle
	{
		/**
		 * Draw an outline around the area, that is build by all intervals
		 * using the pen() and fill it with the brush(). The outline style
		 * requires, that the intervals are in increasing order and
		 * not overlapping.
		 *
		 */
		Outline,

		/**
		 * Draw a column for each interval. When a symbol() has been set
		 * the symbol is used otherwise the column is displayed as
		 * plain rectangle using pen() and brush().
		 *
		 */
		Columns,

		/**
		 * Draw a simple line using the pen() for each interval.
		 *
		 */
		Lines,

		/**
		 * Styles >= UserStyle are reserved for derived
		 * classes that overload drawSeries() with
		 * additional application specific ways to display a histogram.
		 *
		 */
		UserStyle = 100
	};

	// Constructor
	explicit QwtPlotHistogram(const QString& title = QString());

	// Constructor with QwtText title
	explicit QwtPlotHistogram(const QwtText& title);

	// Destructor
	~QwtPlotHistogram() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Attach the histogram to a plot (applies color cycle if pen/brush not user-set)
	void attach(QwtPlot* plot) override;

	// Set pen
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);

	// Set pen
	void setPen(const QPen&);

	// Get pen
	const QPen& pen() const;

	// Set brush
	void setBrush(const QBrush&);

	// Get brush
	const QBrush& brush() const;

	// Set samples from a vector
	void setSamples(const QVector< QwtIntervalSample >&);

	// Set samples from a series data
	void setSamples(QwtSeriesData< QwtIntervalSample >*);

	// Set baseline
	void setBaseline(double);

	// Get baseline
	double baseline() const;

	// Set histogram style
	void setStyle(HistogramStyle style);

	// Get histogram style
	HistogramStyle style() const;

	// Set symbol
	void setSymbol(const QwtColumnSymbol*);

	// Get symbol
	const QwtColumnSymbol* symbol() const;

	// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	/**
	 * @brief Get the column rectangle
	 */
	virtual QwtColumnRect columnRect(const QwtIntervalSample&, const QwtScaleMap&, const QwtScaleMap&) const;

	/**
	 * @brief Draw a column
	 */
	virtual void drawColumn(QPainter*, const QwtColumnRect&, const QwtIntervalSample&) const;

	/**
	 * @brief Draw columns
	 */
	void drawColumns(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, int from, int to) const;

	/**
	 * @brief Draw outline
	 */
	void drawOutline(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, int from, int to) const;

	/**
	 * @brief Draw lines
	 */
	void drawLines(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, int from, int to) const;

private:
	/**
	 * @brief Initialize the histogram
	 */
	void init();

	/**
	 * @brief Flush polygon
	 */
	void flushPolygon(QPainter*, double baseLine, QPolygonF&) const;

	QWT_DECLARE_PRIVATE(QwtPlotHistogram)
};

#endif

/*** End of inlined file: qwt_plot_histogram.h ***/


/*** Start of inlined file: qwt_plot_intervalcurve.h ***/
#ifndef QWT_PLOT_INTERVAL_CURVE_H
#define QWT_PLOT_INTERVAL_CURVE_H


class QwtIntervalSymbol;
template< typename T >
class QwtSeriesData;

/**
 * @brief QwtPlotIntervalCurve represents a series of samples, where each value
 *        is associated with an interval ( \f$[y1,y2] = f(x)\f$ )
 * @details The representation depends on the style() and an optional symbol()
 *          that is displayed for each interval. QwtPlotIntervalCurve might be used
 *          to display error bars or the area between 2 curves.
 *
 */
class QWT_EXPORT QwtPlotIntervalCurve : public QwtPlotSeriesItem, public QwtSeriesStore< QwtIntervalSample >
{
public:
	/**
	 * @brief Curve styles
	 * @details The default setting is QwtPlotIntervalCurve::Tube.
	 * @sa setStyle(), style()
	 *
	 */
	enum CurveStyle
	{
		/**
		 * Don't draw a curve. Note: This doesn't affect the symbols.
		 *
		 */
		NoCurve,

		/**
		 * Build 2 curves from the upper and lower limits of the intervals
		 * and draw them with the pen(). The area between the curves is
		 * filled with the brush().
		 *
		 */
		Tube,

		/**
		 * Styles >= QwtPlotIntervalCurve::UserCurve are reserved for derived
		 * classes that overload drawSeries() with
		 * additional application specific curve types.
		 *
		 */
		UserCurve = 100
	};

	/**
	 * @brief Attributes to modify the drawing algorithm
	 * @sa setPaintAttribute(), testPaintAttribute()
	 *
	 */
	enum PaintAttribute
	{
		/**
		 * Clip polygons before painting them. In situations, where points
		 * are far outside the visible area (f.e when zooming deep) this
		 * might be a substantial improvement for the painting performance.
		 *
		 */
		ClipPolygons = 0x01,

		/// Check if a symbol is on the plot canvas before painting it
		ClipSymbol = 0x02,

		/**
		 * @brief Draw the tube as pixel-aligned fill and border lines
		 * @details Opt-in alternative to the polygon based Tube rendering for large
		 *          data sets. Instead of building a polygon with 2 * sampleCount
		 *          points, samples are aggregated into buckets of one paint device
		 *          pixel along the value axis (x for Qt::Vertical, y for
		 *          Qt::Horizontal). Each covered device pixel emits at most one fill
		 *          line spanning the bucket envelope; border lines consist of the
		 *          per-bucket boundary envelopes plus connectors between adjacent
		 *          buckets. Empty device pixel positions between samples (columns for
		 *          Qt::Vertical, rows for Qt::Horizontal) are filled by linear
		 *          interpolation of the lower and upper boundaries.
		 *
		 *          The line renderer is used only when all of the following hold.
		 *          Any failed condition falls back to the complete regular polygon
		 *          path, so the result is never partially drawn:
		 *          - the attribute is explicitly enabled,
		 *          - QwtPainter::roundingAlignment(painter) is true,
		 *          - painter->deviceTransform() is a uniform positive scale plus
		 *            translation that matches the device pixel ratio (no
		 *            rotation, shear or view/window scaling),
		 *          - brush() is Qt::SolidPattern or Qt::NoBrush,
		 *          - at least two samples are selected by from..to, all finite,
		 *            with monotonic value coordinates and mapped coordinates inside
		 *            the supported numeric range.
		 *
		 *          Bucketing and rounding happen in device pixels obtained from
		 *          painter->deviceTransform(); the resulting lines are transformed
		 *          back to logical coordinates and emitted through the QwtPainter
		 *          line helpers. The fill uses brush().color() including its alpha
		 *          and temporarily disables antialiasing. The border uses pen() with
		 *          its current width, color, style and the painter's current
		 *          antialiasing setting. Fill lines are clipped to the canvas device
		 *          pixel range; border lines are clipped to the canvas expanded by
		 *          the effective pen width.
		 *
		 *          Visual differences to the polygon path are expected at joins,
		 *          at pixel rounding of interval boundaries and for semi-transparent
		 *          fills: overlapping or dense samples are coalesced into one line
		 *          per device pixel, so a fill pixel is never blended twice, while
		 *          fill and border joins are emitted as separate line segments.
		 *          For flat-capped border pens wider than one pixel the emitted
		 *          segments locally use square caps so joints stay closed (the
		 *          caller's pen object is not modified). Non-solid border pens
		 *          restart their dash pattern per segment.
		 *
		 *          Output bound: let P be the number of device pixels covered by the
		 *          canvas along the value axis. At most P fill lines and 4 * P + 2
		 *          border lines are emitted, i.e. at most 5 * P + 2 <= 5 * (P + 1)
		 *          lines in total, independent of the number of samples.
		 *
		 * @sa setPaintAttribute(), testPaintAttribute()
		 */
		TubeAsLines = 0x10
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	// Constructor
	explicit QwtPlotIntervalCurve(const QString& title = QString());

	// Constructor with QwtText title
	explicit QwtPlotIntervalCurve(const QwtText& title);

	// Destructor
	~QwtPlotIntervalCurve() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Attach the interval curve to a plot (applies color cycle if pen not user-set)
	void attach(QwtPlot* plot) override;

	// Set paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);

	// Test paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set samples from a vector
	void setSamples(const QVector< QwtIntervalSample >&);

	// Set samples from a series data
	void setSamples(QwtSeriesData< QwtIntervalSample >*);

	// Set pen with color, width and style
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);

	// Set pen
	void setPen(const QPen&);

	// Get pen
	const QPen& pen() const;

	// Set brush
	void setBrush(const QBrush&);

	// Get brush
	const QBrush& brush() const;

	// Set curve style
	void setStyle(CurveStyle style);

	// Get curve style
	CurveStyle style() const;

	// Set symbol
	void setSymbol(const QwtIntervalSymbol*);

	// Get symbol
	const QwtIntervalSymbol* symbol() const;

	// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	/**
	 * @brief Initialize the curve
	 */
	void init();

	/**
	 * @brief Draw the tube
	 */
	virtual void
	drawTube(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

	/**
	 * @brief Draw the symbols
	 */
	virtual void drawSymbols(QPainter*,
							 const QwtIntervalSymbol&,
							 const QwtScaleMap& xMap,
							 const QwtScaleMap& yMap,
							 const QRectF& canvasRect,
							 int from,
							 int to) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotIntervalCurve)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotIntervalCurve::PaintAttributes)

#endif

/*** End of inlined file: qwt_plot_intervalcurve.h ***/


/*** Start of inlined file: qwt_plot_magnifier.h ***/
#ifndef QWT_PLOT_MAGNIFIER_H
#define QWT_PLOT_MAGNIFIER_H


class QwtPlot;

/**
 * @brief QwtPlotMagnifier provides zooming, by magnifying in steps
 * @details Using QwtPlotMagnifier a plot can be zoomed in/out in steps using
 *          keys, the mouse wheel or moving a mouse button in vertical direction.
 *
 *          Together with QwtPlotZoomer and QwtPlotPanner it is possible to implement
 *          individual and powerful navigation of the plot canvas.
 *
 * @sa QwtPlotZoomer, QwtPlotPanner, QwtPlot
 */
class QWT_EXPORT QwtPlotMagnifier : public QwtMagnifier
{
	Q_OBJECT

public:
	// Constructor
	explicit QwtPlotMagnifier(QWidget*);

	// Destructor
	~QwtPlotMagnifier() override;

	// Enable or disable an axis for magnification
	void setAxisEnabled(QwtAxisId, bool on);

	// Check if an axis is enabled for magnification
	bool isAxisEnabled(QwtAxisId) const;

	// Return the observed plot canvas
	QWidget* canvas();

	// Return the observed plot canvas (const version)
	const QWidget* canvas() const;

	// Return the plot widget containing the observed canvas
	QwtPlot* plot();

	// Return the plot widget containing the observed canvas (const version)
	const QwtPlot* plot() const;

public Q_SLOTS:
	// Rescale the plot axes by the given factor
	virtual void rescale(double factor) override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotMagnifier)
};

#endif

/*** End of inlined file: qwt_plot_magnifier.h ***/


/*** Start of inlined file: qwt_plot_marker.h ***/
#ifndef QWT_PLOT_MARKER_H
#define QWT_PLOT_MARKER_H


class QString;
class QRectF;
class QwtText;
class QwtSymbol;

/**
 * @brief A class for drawing markers
 * @details A marker can be a horizontal line, a vertical line,
 *          a symbol, a label or any combination of them, which can
 *          be drawn around a center point inside a bounding rectangle.
 *
 *          The setSymbol() member assigns a symbol to the marker.
 *          The symbol is drawn at the specified point.
 *
 *          With setLabel(), a label can be assigned to the marker.
 *          The setLabelAlignment() member specifies where the label is
 *          drawn. All the Align*-constants in Qt::AlignmentFlags (see Qt documentation)
 *          are valid. The interpretation of the alignment depends on the marker's
 *          line style. The alignment refers to the center point of
 *          the marker, which means, for example, that the label would be printed
 *          left above the center point if the alignment was set to
 *          Qt::AlignLeft | Qt::AlignTop.
 *
 * @note QwtPlotTextLabel is intended to align a text label
 *       according to the geometry of canvas
 *       ( unrelated to plot coordinates )
 *
 */

class QWT_EXPORT QwtPlotMarker : public QwtPlotItem
{
public:
	/**
	 * @brief Line styles
	 * @sa setLineStyle(), lineStyle()
	 *
	 */
	enum LineStyle
	{
		/// No line
		NoLine,

		/// A horizontal line
		HLine,

		/// A vertical line
		VLine,

		/// A crosshair
		Cross
	};

	/// Constructor
	explicit QwtPlotMarker();
	/// Constructor with title
	explicit QwtPlotMarker(const QString& title);
	/// Constructor with QwtText title
	explicit QwtPlotMarker(const QwtText& title);

	/// Destructor
	~QwtPlotMarker() override;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Get the x-value
	double xValue() const;
	/// Get the y-value
	double yValue() const;
	/// Get the value as a point
	QPointF value() const;

	/// Set the x-value
	void setXValue(double);
	/// Set the y-value
	void setYValue(double);
	/// Set the value
	void setValue(double, double);
	/// Set the value from a point
	void setValue(const QPointF&);

	/// Set the line style
	void setLineStyle(LineStyle);
	/// Get the line style
	LineStyle lineStyle() const;

	/// Set the line pen
	void setLinePen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	/// Set the line pen
	void setLinePen(const QPen&);
	/// Get the line pen
	const QPen& linePen() const;

	/// Set the symbol
	void setSymbol(const QwtSymbol*);
	/// Get the symbol
	const QwtSymbol* symbol() const;

	/// Set the label
	void setLabel(const QwtText&);
	/// Get the label
	QwtText label() const;

	/// Set the label alignment
	void setLabelAlignment(Qt::Alignment);
	/// Get the label alignment
	Qt::Alignment labelAlignment() const;

	/// Set the label orientation
	void setLabelOrientation(Qt::Orientation);
	/// Get the label orientation
	Qt::Orientation labelOrientation() const;

	/// Set the spacing
	void setSpacing(int);
	/// Get the spacing
	int spacing() const;

	/// Draw the marker
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF&) const override;

	/// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	/// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	/// Draw the lines
	virtual void drawLines(QPainter*, const QRectF&, const QPointF&) const;

	/// Draw the symbol
	virtual void drawSymbol(QPainter*, const QRectF&, const QPointF&) const;

	/// Draw the label
	virtual void drawLabel(QPainter*, const QRectF&, const QPointF&) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotMarker)
};

#endif

/*** End of inlined file: qwt_plot_marker.h ***/


/*** Start of inlined file: qwt_plot_arrowmarker.h ***/
#ifndef QWT_PLOT_ARROWMARKER_H
#define QWT_PLOT_ARROWMARKER_H


class QString;
class QRectF;
class QwtText;
class QPainterPath;
class QPen;
class QBrush;

/**
 * @brief A class for drawing arrow markers on plots
 * @details QwtPlotArrowMarker is a specialized plot item for drawing arrows
 *          with customizable start and end points, arrow styles, lengths,
 *          and colors. The arrow is drawn in canvas pixel coordinates,
 *          maintaining its size during zoom operations while following
 *          canvas panning.
 *
 *          Key features:
 *          - Support for explicit start and end point specification
 *          - Arrow positioning via start point, length, and rotation angle
 *          - Customizable arrow head and tail styles
 *          - Canvas pixel-based drawing (size preserved during zoom)
 *          - Flexible styling system with predefined and custom shapes
 *
 *
 */

class QWT_EXPORT QwtPlotArrowMarker : public QwtPlotItem
{
public:
	/**
	 * @brief Arrow endpoint style types
	 * @sa setHeadStyle(), setTailStyle(), headStyle(), tailStyle()
	 *
	 */
	enum EndpointStyle
	{
		/**
		 * @brief  No endpoint (invisible)
		 *
		 */
		NoEndpoint = 0,

		/**
		 * @brief Arrow head style
		 *
		 */
		ArrowHead,

		/**
		 * @brief Circle endpoint
		 *
		 */
		Circle,

		/**
		 * @brief Square endpoint
		 *
		 */
		Square,

		/**
		 * @brief Diamond endpoint
		 *
		 */
		Diamond,

		/**
		 * @brief Triangle endpoint
		 *
		 */
		Triangle,

		/**
		 * @brief Custom QPainterPath endpoint
		 *
		 */
		CustomPath
	};

	/**
	 * @brief Arrow positioning mode
	 * @sa setPositionMode(), positionMode()
	 *
	 */
	enum PositionMode
	{
		/**
		 * @brief  Use explicit start and end points
		 *
		 * In this mode, the arrow's start and end points are specified in plot coordinates.
		 * The arrow's size will change proportionally to the plot's zoom level.
		 *
		 */
		ExplicitPoints,

		/**
		 * @brief  start point, length, and angle
		 *
		 * in this mode, the arrow length will be fixed regardless of the zoom level
		 *
		 */
		StartLengthAngle
	};

	// Constructor
	explicit QwtPlotArrowMarker();

	// Constructor with title
	explicit QwtPlotArrowMarker(const QString& title);

	// Constructor with QwtText title
	explicit QwtPlotArrowMarker(const QwtText& title);

	// Destructor
	~QwtPlotArrowMarker() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Position and geometry methods

	// Get the start point
	QPointF startPoint() const;

	// Get the end point
	QPointF endPoint() const;

	// Set the start point
	void setStartPoint(const QPointF& point);

	// Set the end point
	void setEndPoint(const QPointF& point);

	// Set both start and end points
	void setPoints(const QPointF& start, const QPointF& end);

	// Get the arrow length in pixels
	double length() const;

	// Set the arrow length in pixels
	void setLength(double length);

	// Get the rotation angle in degrees
	double angle() const;

	// Set the rotation angle in degrees
	void setAngle(double angle);

	// Get the positioning mode
	PositionMode positionMode() const;

	// Set the positioning mode
	void setPositionMode(PositionMode mode);

	// Style and appearance methods

	// Get the arrow line pen
	const QPen& linePen() const;

	// Set the arrow line pen
	void setLinePen(const QPen& pen);

	// Convenience method to set line color and width
	void setLinePen(const QColor& color, qreal width = 1.0, Qt::PenStyle style = Qt::SolidLine);

	// Get the head style
	EndpointStyle headStyle() const;

	// Set the head style
	void setHeadStyle(EndpointStyle style);

	// Get the tail style
	EndpointStyle tailStyle() const;

	// Set the tail style
	void setTailStyle(EndpointStyle style);

	// Get the head size in pixels
	QSizeF headSize() const;

	// Set the head size in pixels
	void setHeadSize(const QSizeF& size);

	// Convenience method to set head size with equal width and height
	void setHeadSize(qreal size);

	// Get the tail size in pixels
	QSizeF tailSize() const;

	// Set the tail size in pixels
	void setTailSize(const QSizeF& size);

	// Convenience method to set tail size with equal width and height
	void setTailSize(qreal size);

	// Get the head brush
	const QBrush& headBrush() const;

	// Set the head brush
	void setHeadBrush(const QBrush& brush);

	// Get the tail brush
	const QBrush& tailBrush() const;

	// Set the tail brush
	void setTailBrush(const QBrush& brush);

	// Get the head pen
	const QPen& headPen() const;

	// Set the head pen
	void setHeadPen(const QPen& pen);

	// Get the tail pen
	const QPen& tailPen() const;

	// Set the tail pen
	void setTailPen(const QPen& pen);

	// Set a custom path for head endpoint
	void setHeadCustomPath(const QPainterPath& path);

	// Get the custom head path
	QPainterPath headCustomPath() const;

	// Set a custom path for tail endpoint
	void setTailCustomPath(const QPainterPath& path);

	// Get the custom tail path
	QPainterPath tailCustomPath() const;

	// Drawing methods

	// Draw the arrow marker
	virtual void
	draw(QPainter* painter, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF& size) const override;

protected:
	/// Draw the arrow line
	virtual void drawArrowLine(QPainter* painter, const QPointF& canvasStart, const QPointF& canvasEnd) const;
	/// Draw a cached endpoint path
	virtual void drawCachedEndpoint(QPainter* painter,
									const QPointF& position,
									const QPainterPath& cachedPath,
									const QSizeF& size,
									const QPen& pen,
									const QBrush& brush,
									double rotation = 0.0) const;

	/// Convert plot coordinates to canvas coordinates
	virtual QPointF toCanvasPoint(const QPointF& plotPoint, const QwtScaleMap& xMap, const QwtScaleMap& yMap) const;

	/// Calculate end point based on start point, length, and angle
	virtual QPointF calculateEndPoint() const;

private:
	// Disable copy constructor and assignment operator
	QwtPlotArrowMarker(const QwtPlotArrowMarker&);
	QwtPlotArrowMarker& operator=(const QwtPlotArrowMarker&);

	QWT_DECLARE_PRIVATE(QwtPlotArrowMarker)
};

#endif  // QWT_PLOT_ARROWMARKER_H
/*** End of inlined file: qwt_plot_arrowmarker.h ***/


/*** Start of inlined file: qwt_plot_multi_barchart.h ***/
#ifndef QWT_PLOT_MULTI_BAR_CHART_H
#define QWT_PLOT_MULTI_BAR_CHART_H


class QwtColumnRect;
class QwtColumnSymbol;
template< typename T >
class QwtSeriesData;

/**
 * @brief QwtPlotMultiBarChart displays a series of samples that consist each of a set of values
 * @details Each value is displayed as a bar, the bars of each set can be organized
 *          side by side or accumulated.
 *
 *          Each bar of a set is rendered by a QwtColumnSymbol, that is set by setSymbol().
 *          The bars of different sets use the same symbols. Exceptions are possible
 *          by overloading specialSymbol() or overloading drawBar().
 *
 *          Depending on its orientation() the bars are displayed horizontally
 *          or vertically. The bars cover the interval between the baseline()
 *          and the value.
 *
 *          In opposite to most other plot items, QwtPlotMultiBarChart returns more
 *          than one entry for the legend - one for each symbol.
 *
 * @sa QwtPlotBarChart, QwtPlotHistogram
 * @sa QwtPlotSeriesItem::orientation(), QwtPlotAbstractBarChart::baseline()
 *
 */
class QWT_EXPORT QwtPlotMultiBarChart : public QwtPlotAbstractBarChart, public QwtSeriesStore< QwtSetSample >
{
public:
	/**
	 * @brief Chart styles
	 * @details The default setting is QwtPlotMultiBarChart::Grouped.
	 * @sa setStyle(), style()
	 *
	 */
	enum ChartStyle
	{
		/// The bars of a set are displayed side by side
		Grouped,

		/**
		 * The bars are displayed on top of each other accumulating
		 * to a single bar. All values of a set need to have the same
		 * sign.
		 *
		 */
		Stacked
	};

	/// Constructor
	explicit QwtPlotMultiBarChart(const QString& title = QString());
	/// Constructor with title
	explicit QwtPlotMultiBarChart(const QwtText& title);

	/// Destructor
	~QwtPlotMultiBarChart() override;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Attach to a plot (applies color cycle to symbols if none user-set)
	void attach(QwtPlot* plot) override;

	/// Set the bar titles
	void setBarTitles(const QList< QwtText >&);
	/// Get the bar titles
	QList< QwtText > barTitles() const;

	/// Set samples from a vector of QwtSetSample
	void setSamples(const QVector< QwtSetSample >&);
	/// Set samples from a vector of vectors
	void setSamples(const QVector< QVector< double > >&);
	/// Set samples from a series data
	void setSamples(QwtSeriesData< QwtSetSample >*);

	/// Set the chart style
	void setStyle(ChartStyle style);
	/// Get the chart style
	ChartStyle style() const;

	/// Set the symbol for a specific value index
	void setSymbol(int valueIndex, QwtColumnSymbol*);
	/// Get the symbol for a specific value index
	const QwtColumnSymbol* symbol(int valueIndex) const;

	/// Reset the symbol map
	void resetSymbolMap();

	/// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	/// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	/// Get the legend data
	virtual QList< QwtLegendData > legendData() const override;

	/// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	/// Get the symbol for a specific value index
	QwtColumnSymbol* symbol(int valueIndex);

	/// Get a special symbol for a specific sample and value index
	virtual QwtColumnSymbol* specialSymbol(int sampleIndex, int valueIndex) const;

	/// Draw a sample
	virtual void drawSample(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							const QwtInterval& boundingInterval,
							int index,
							const QwtSetSample&) const;

	/// Draw a bar
	virtual void drawBar(QPainter*, int sampleIndex, int valueIndex, const QwtColumnRect&) const;

	/// Draw stacked bars
	void drawStackedBars(QPainter*,
						 const QwtScaleMap& xMap,
						 const QwtScaleMap& yMap,
						 const QRectF& canvasRect,
						 int index,
						 double sampleWidth,
						 const QwtSetSample&) const;

	/// Draw grouped bars
	void drawGroupedBars(QPainter*,
						 const QwtScaleMap& xMap,
						 const QwtScaleMap& yMap,
						 const QRectF& canvasRect,
						 int index,
						 double sampleWidth,
						 const QwtSetSample&) const;

private:
	/// Initialize the multi-bar chart
	void init();

	QWT_DECLARE_PRIVATE(QwtPlotMultiBarChart)
};

#endif

/*** End of inlined file: qwt_plot_multi_barchart.h ***/


/*** Start of inlined file: qwt_plot_cache_panner.h ***/
#ifndef QWT_PLOT_CACHE_PANNER_H
#define QWT_PLOT_CACHE_PANNER_H


class QwtPlot;

/**
 * @brief QwtPlotCachePanner provides panning of a plot canvas
 * @details QwtPlotCachePanner is a panner for a plot canvas, that
 *          adjusts the scales of the axes after dropping
 *          the canvas on its new position.
 *
 *          Together with QwtPlotZoomer and QwtPlotMagnifier powerful ways
 *          of navigating on a QwtPlot widget can be implemented easily.
 *
 * @note The axes are not updated, while dragging the canvas
 * @sa QwtPlotZoomer, QwtPlotMagnifier
 */
class QWT_EXPORT QwtPlotCachePanner : public QwtCachePanner
{
	Q_OBJECT

public:
	//! Constructor
	explicit QwtPlotCachePanner(QWidget*);
	//! Destructor
	~QwtPlotCachePanner() override;

	//! Get the canvas widget
	QWidget* canvas();
	//! Get the canvas widget (const version)
	const QWidget* canvas() const;

	//! Get the plot widget
	QwtPlot* plot();
	//! Get the plot widget (const version)
	const QwtPlot* plot() const;

	//! Enable or disable an axis for panning
	void setAxisEnabled(QwtAxisId axisId, bool on);
	//! Check if an axis is enabled for panning
	bool isAxisEnabled(QwtAxisId) const;

public Q_SLOTS:
	//! Move the canvas by the specified offset
	virtual void moveCanvas(int dx, int dy);

protected:
	/// Get the contents mask
	virtual QBitmap contentsMask() const override;
	/// Grab the canvas
	virtual QPixmap grab() const override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotCachePanner)
};

#endif

/*** End of inlined file: qwt_plot_cache_panner.h ***/


/*** Start of inlined file: qwt_plot_picker.h ***/
#ifndef QWT_PLOT_PICKER_H
#define QWT_PLOT_PICKER_H


class QwtPlot;
class QPointF;
class QRectF;

#if QT_VERSION < 0x060000
template< typename T >
class QVector;
#endif

/**
 * @brief QwtPlotPicker provides selections on a plot canvas
 * @details QwtPlotPicker is a QwtPicker tailored for selections on
 *          a plot canvas. It is set to a x-Axis and y-Axis and
 *          translates all pixel coordinates into this coordinate system.
 */
class QWT_EXPORT QwtPlotPicker : public QwtPicker
{
	Q_OBJECT

public:
	//! Constructor
	explicit QwtPlotPicker(QWidget* canvas);

	//! Destructor
	~QwtPlotPicker() override;

	//! Constructor with axes
	explicit QwtPlotPicker(QwtAxisId xAxisId, QwtAxisId yAxisId, QWidget*);

	//! Constructor with axes, rubber band and tracker mode
	explicit QwtPlotPicker(QwtAxisId xAxisId, QwtAxisId yAxisId, RubberBand rubberBand, DisplayMode trackerMode, QWidget*);

	//! Set the x and y axes
	virtual void setAxes(QwtAxisId xAxisId, QwtAxisId yAxisId);

	//! Get the x axis
	QwtAxisId xAxis() const;

	//! Get the y axis
	QwtAxisId yAxis() const;

	//! Get the plot widget
	QwtPlot* plot();

	//! Get the plot widget (const version)
	const QwtPlot* plot() const;

	//! Get the canvas widget
	QWidget* canvas();

	//! Get the canvas widget (const version)
	const QWidget* canvas() const;

Q_SIGNALS:

	/**
	 * @brief Signal emitted in case of QwtPickerMachine::PointSelection
	 * @param pos Selected point
	 */
	void selected(const QPointF& pos);

	/**
	 * @brief Signal emitted in case of QwtPickerMachine::RectSelection
	 * @param rect Selected rectangle
	 */
	void selected(const QRectF& rect);

	/**
	 * @brief Signal emitting the selected points at the end of a selection
	 * @param pa Selected points
	 */
	void selected(const QVector< QPointF >& pa);

	/**
	 * @brief Signal emitted when a point has been appended to the selection
	 * @param pos Position of the appended point
	 * @sa append(), moved()
	 */
	void appended(const QPointF& pos);

	/**
	 * @brief Signal emitted whenever the last appended point of the selection has been moved
	 * @param pos Position of the moved last point of the selection
	 * @sa move(), appended()
	 */
	void moved(const QPointF& pos);

protected:
	//! Get the scale rectangle
	QRectF scaleRect() const;

	//! Inverse transform a rectangle
	QRectF invTransform(const QRect&) const;

	//! Transform a rectangle
	QRect transform(const QRectF&) const;

	//! Inverse transform a point
	QPointF invTransform(const QPoint&) const;

	//! Transform a point
	QPoint transform(const QPointF&) const;

	//! Get the tracker text for a point
	virtual QwtText trackerText(const QPoint&) const override;

	//! Get the tracker text for a point (floating point)
	virtual QwtText trackerTextF(const QPointF&) const;

	//! Move the selection
	virtual void move(const QPoint&) override;

	//! Append a point to the selection
	virtual void append(const QPoint&) override;

	//! End the selection
	virtual bool end(bool ok = true) override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotPicker)
};

#endif

/*** End of inlined file: qwt_plot_picker.h ***/


/*** Start of inlined file: qwt_plot_series_data_picker.h ***/
#ifndef QWT_PLOT_SERIES_DATA_PICKER_H
#define QWT_PLOT_SERIES_DATA_PICKER_H
#include <QColor>
#include <QList>
#include <QPointF>
#include <QVariant>
#include <QVector>

class QwtPlot;
class QwtPlotItem;

/**
 * @brief A plot data picker class for displaying current y-values or nearest points
 * @details QwtPlotSeriesDataPicker is a plot data picker class that displays current y-values
 *          or the nearest points to the mouse cursor position.
 */
class QWT_EXPORT QwtPlotSeriesDataPicker : public QwtCanvasPicker
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtPlotSeriesDataPicker)
public:
	/**
	 * @brief Pick modes
	 */
	enum PickSeriesMode
	{
		PickYValue,       ///< Pick y-value (default)
		PickNearestPoint  ///< Pick the nearest point to the mouse cursor position (this mode may be time-consuming, use with caution when there are many curve points)
	};

	/**
	 * @brief Text placement options
	 */
	enum TextPlacement
	{
		TextPlaceAuto,            ///< Auto placement (top for pick y, follow mouse for pick nearest)
		TextFollowOnTop,          ///< On top of the plot area (default)
		TextFollowOnBottom,       ///< On bottom of the plot area
		TextFollowMouse,          ///< Follow mouse pointer
		TextOnCanvasTopRight,     ///< Text on canvas top right
		TextOnCanvasTopLeft,      ///< Text on canvas top left
		TextOnCanvasBottomRight,  ///< Text on canvas bottom right
		TextOnCanvasBottomLeft,   ///< Text on canvas bottom left
		TextOnCanvasTopAuto,      ///< Text on canvas top, left or right auto-detected based on mouse position
		TextOnCanvasBottomAuto    ///< Text on canvas bottom, left or right auto-detected based on mouse position
	};

	/**
	 * @brief Interpolation modes
	 */
	enum InterpolationMode
	{
		NoInterpolation,     ///< No interpolation, use nearest data point
		LinearInterpolation  ///< Linear interpolation between adjacent data points
	};

	/**
	 * @brief Feature point structure
	 */
	struct FeaturePoint
	{
		QwtPlotItem* item { nullptr };  ///< Corresponding item
		QPointF feature { 0, 0 };       ///< Feature point position (for screen drawing)
		QVariant sampleData;            ///< Full sample data (QwtOHLCSample, QwtIntervalSample, etc.)
		size_t index { 0 };             ///< Index in the item
	};

	/**
	 * @brief One line of the tracker text
	 * @details The tracker text is a list of rows. A series row is rendered as
	 *          "swatch name: value", a header row (shared X value, axis title) is
	 *          rendered as a bold line without swatch and without value.
	 */
	struct TextRow
	{
		QString text;               ///< Series name, or the whole text of a header row
		QString value;              ///< Value text, empty when the row has none
		QColor symbolColor;         ///< Color of the swatch, an invalid color draws none
		bool isHeader { false };    ///< Header rows are a single bold-ish text without swatch
		bool boldText { false };    ///< Draw the header text in bold
		bool boldValue { true };    ///< Draw the value in bold
	};

	/**
	 * @brief Geometry of the (possibly multi column) tracker text
	 * @sa calculateTextColumnLayout()
	 */
	struct TextColumnLayout
	{
		int columns { 1 };          ///< Number of columns used
		int rowsPerColumn { 0 };    ///< Number of rows of a full column
		int visibleRows { 0 };      ///< Number of rows that can be displayed
		int hiddenRows { 0 };       ///< Number of rows that do not fit and are left out
		qreal width { 0.0 };        ///< Width of all columns including the spacing
		qreal height { 0.0 };       ///< Height of the tallest column
		QVector< qreal > columnWidths;  ///< Width of every column
	};

public:
	/// Constructor
	explicit QwtPlotSeriesDataPicker(QWidget* canvas);
	/// Destructor
	~QwtPlotSeriesDataPicker() override;

	/// Set pick mode
	void setPickMode(PickSeriesMode mode);
	/// Get pick mode
	PickSeriesMode pickMode() const;

	/// Set text placement
	void setTextArea(TextPlacement t);
	/// Get text placement
	TextPlacement textArea() const;

	/// Set interpolation mode
	void setInterpolationMode(InterpolationMode mode);
	/// Get interpolation mode
	InterpolationMode interpolationMode() const;
	/// Check if interpolation is enabled
	bool isInterpolation() const;

	/// Set nearest search window size
	void setNearestSearchWindowSize(int windowSize);
	/// Get nearest search window size
	int nearestSearchWindowSize() const;

	/// Enable/disable feature point drawing
	void setEnableDrawFeaturePoint(bool on = true);
	/// Check if feature point drawing is enabled
	bool isEnableDrawFeaturePoint() const;

	/// Set feature point size
	void setDrawFeaturePointSize(int px);
	/// Get feature point size
	int drawFeaturePointSize() const;

	// Returns the list of feature points currently picked by the tracker
	QList< FeaturePoint > featurePoints() const;

	/// Set text background brush
	void setTextBackgroundBrush(const QBrush& br);
	/// Get text background brush
	QBrush textBackgroundBrush() const;

	/// Set text alignment
	void setTextAlignment(Qt::Alignment al);
	/// Get text alignment
	Qt::Alignment textAlignment() const;

	/// Whether to show X value
	void setEnableShowXValue(bool on);
	bool isEnableShowXValue() const;

	/// Set the tracker rectangle offset in TextFollowMouse mode
	void setTextTrackerOffset(const QPoint& offset);
	QPoint textTrackerOffset() const;

	/// Enable/disable the automatic multi column layout of the tracker text
	void setTextColumnLayoutEnabled(bool on = true);
	bool isTextColumnLayoutEnabled() const;

	/// Maximum number of columns, 0 (or a negative value) means "as many as fit"
	void setMaxTextColumns(int maxColumns);
	int maxTextColumns() const;

	/// Spacing between two columns of the tracker text, in pixels
	void setTextColumnSpacing(int px);
	int textColumnSpacing() const;

	/// Number of columns the tracker text currently uses, 1 for the plain layout
	int textColumnCount() const;

	/// Geometry of the tracker text with the current feature points, font and pick area
	TextColumnLayout textColumnLayout() const;

	/// Compute the column layout of rows with the given widths inside a given area
	static TextColumnLayout calculateTextColumnLayout(const QVector< qreal >& rowWidths,
													  qreal rowHeight,
													  qreal columnSpacing,
													  const QSizeF& available,
													  int maxColumns,
													  qreal overflowRowWidth = 0.0);

	/// Top rectangle text
	QwtText trackerText(const QPoint& pos) const override;

	/// Keep rectangle at top
	QRect trackerRect(const QFont& f) const override;

	/// Draw rubber band
	virtual void drawRubberBand(QPainter* painter) const override;

	/// Manually set position
	virtual void setTrackerPosition(const QPoint& pos) override;

protected:
	/// Get all pickable Y values at the specified screen position; returns the number picked
	virtual int pickYValue(const QwtPlot* p, const QPoint& pos, bool interpolate = false);
	/// Get the nearest pickable point at the specified screen position (window-based fast indexing)
	virtual int pickNearestPoint(const QwtPlot* plot, const QPoint& pos, int windowSize = -5);

	virtual void widgetMousePressEvent(QMouseEvent* event) override;
	virtual void widgetMouseDoubleClickEvent(QMouseEvent* event) override;
Q_SIGNALS:
	/**
	 * @brief Emitted when the user left-clicks on the plot canvas
	 * @param picker Pointer to the picker that was clicked
	 * @param pos Screen position of the click event
	 * @note A double-click will trigger clicked() before doubleClicked().
	 *       Connect only one of these signals if you need to distinguish
	 *       single-click from double-click.
	 */
	void clicked(QwtPlotSeriesDataPicker* picker, const QPoint& pos);

	/**
	 * @brief Emitted when the user double-left-clicks on the plot canvas
	 * @param picker Pointer to the picker that was double-clicked
	 * @param pos Screen position of the double-click event
	 * @note A double-click also triggers clicked() before this signal.
	 */
	void doubleClicked(QwtPlotSeriesDataPicker* picker, const QPoint& pos);

private Q_SLOTS:
	// Slot for item detachment, used to update records
	void onPlotItemDetached(QwtPlotItem* item, bool on);
	void onParasitePlotAttached(QwtPlot* parasiteplot, bool on);

protected:
	// Generate text content for an item
	virtual QString valueString(const QList< FeaturePoint >& fps) const;
	// Build the rows (headers and series lines) the tracker text is made of
	virtual QList< TextRow > textRows(const QList< FeaturePoint >& fps) const;
	// Draw a feature point
	virtual void
	drawFeaturePoint(QPainter* painter, const QwtPlot* plot, const QwtPlotItem* item, const QPointF& itemPoint) const;
	// Mouse move
	virtual void move(const QPoint& pos) override;
	// Draw the tracker text (plain text or multi column layout)
	virtual void drawTracker(QPainter* painter) const override;
	// Format value according to axis type; for date axes the value is a large float but users need to see a format like 2024-10-01
	QString formatAxisValue(double value, int axisId, QwtPlot* plot) const;

private:
	// Geometry of the tracker text for a given font
	struct TrackerTextLayout;
	// Measure the rows and compute the column layout for a given font
	TrackerTextLayout layoutTrackerText(const QFont& font) const;
	// Draw the tracker text of a multi column layout
	void drawTrackerText(QPainter* painter, const QRect& rect, const TrackerTextLayout& layout) const;
	// Draw feature points (captured points)
	void drawAllFeaturePoints(QPainter* painter) const;
	// Update feature points
	void updateFeaturePoint(const QPoint& pos);
	//
	QRect ensureRectInBounds(const QRect& rect, const QRect& bounds) const;
};

#endif  // QWT_PLOT_SERIES_DATA_PICKER_H

/*** End of inlined file: qwt_plot_series_data_picker.h ***/


/*** Start of inlined file: qwt_plot_series_data_picker_group.h ***/
#ifndef QWT_PLOT_SERIES_DATA_PICKER_GROUP_H
#define QWT_PLOT_SERIES_DATA_PICKER_GROUP_H
#include <QObject>
class QwtPlotSeriesDataPicker;
/**
 * @brief Group manager for synchronizing multiple QwtPlotSeriesDataPicker instances across plot widgets
 *
 * This class enables coordinated interaction among multiple plot pickers, currently implementing
 * synchronized X-axis proportional positioning. When a user moves the mouse over one plot within
 * a subplot arrangement, the active picker displays its Y-value while all other pickers in the same
 * group automatically position themselves at equivalent X-axis proportional locations on their
 * respective plots, creating a unified cross-plot data inspection experience.
 *
 * Key features:
 * - Automatic synchronization of picker positions based on X-axis proportion
 * - Dynamic membership management (add/remove pickers at runtime)
 * - Automatic cleanup when pickers are destroyed
 * - Activation state synchronization across the group
 *
 * @note Currently supports only X-axis proportional synchronization; Y-axis values are displayed
 *       independently per plot based on local data at the synchronized X position.
 */
class QWT_EXPORT QwtPlotSeriesDataPickerGroup : public QObject
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtPlotSeriesDataPickerGroup)
public:
	/// Constructor
	QwtPlotSeriesDataPickerGroup(QObject* par = nullptr);
	/// Destructor
	~QwtPlotSeriesDataPickerGroup() override;
	/// Add a picker to the group
	void addPicker(QwtPlotSeriesDataPicker* pick);
	/// Remove a picker from the group
	void removePicker(QwtPlotSeriesDataPicker* pick);
	/// Get all pickers in the group
	QList< QwtPlotSeriesDataPicker* > pickers() const;
	/// Set enabled state
	void setEnabled(bool on);
	/// Check if enabled
	bool isEnabled() const;

Q_SIGNALS:
	/**
	 * @brief Emitted when a picker in the group is clicked
	 * @param picker The picker that was clicked
	 * @param pos The click position in picker's canvas coordinates
	 */
	void clicked(QwtPlotSeriesDataPicker* picker, const QPoint& pos);

	/**
	 * @brief Emitted when a picker in the group is double-clicked
	 * @param picker The picker that was double-clicked
	 * @param pos The double-click position in picker's canvas coordinates
	 */
	void doubleClicked(QwtPlotSeriesDataPicker* picker, const QPoint& pos);

public Q_SLOTS:
	void onPickerMove(const QPoint& pos);
	void onPickerActivated(bool on);
	void onPickerDestroy(QObject* obj);
	void onPickerClicked(QwtPlotSeriesDataPicker* picker, const QPoint& pos);
	void onPickerDoubleClicked(QwtPlotSeriesDataPicker* picker, const QPoint& pos);
};

#endif  // QWT_PLOT_SERIES_DATA_PICKER_GROUP_H

/*** End of inlined file: qwt_plot_series_data_picker_group.h ***/


/*** Start of inlined file: qwt_plot_rasteritem.h ***/
#ifndef QWT_PLOT_RASTERITEM_H
#define QWT_PLOT_RASTERITEM_H


#include <qstring.h>

class QwtInterval;

/**
 * @brief A class, which displays raster data
 * @details Raster data is a grid of pixel values, that can be represented
 *          as a QImage. It is used for many types of information like
 *          spectrograms, cartograms, geographical maps ...
 *
 *          Often a plot has several types of raster data organized in layers.
 *          (e.g a geographical map, with weather statistics ).
 *          Using setAlpha() raster items can be stacked easily.
 *
 *          QwtPlotRasterItem is only implemented for images of the following formats:
 *          QImage::Format_Indexed8, QImage::Format_ARGB32.
 *
 * @sa QwtPlotSpectrogram
 *
 */

class QWT_EXPORT QwtPlotRasterItem : public QwtPlotItem
{
public:
	/**
	 * @brief Cache policy
	 * @details The default policy is NoCache
	 *
	 */
	enum CachePolicy
	{
		/**
		 * renderImage() is called each time the item has to be repainted
		 *
		 */
		NoCache,

		/**
		 * renderImage() is called, whenever the image cache is not valid,
		 * or the scales, or the size of the canvas has changed.
		 *
		 * This type of cache is useful for improving the performance
		 * of hide/show operations or manipulations of the alpha value.
		 * All other situations are handled by the canvas backing store.
		 *
		 */
		PaintCache
	};

	/**
	 * @brief Paint attributes
	 * @details Attributes to modify the drawing algorithm.
	 * @sa setPaintAttribute(), testPaintAttribute()
	 *
	 */
	enum PaintAttribute
	{
		/**
		 * When the image is rendered according to the data pixels
		 * ( QwtRasterData::pixelHint() ) it can be expanded to paint
		 * device resolution before it is passed to QPainter.
		 * The expansion algorithm rounds the pixel borders in the same
		 * way as the axis ticks, what is usually better than the
		 * scaling algorithm implemented in Qt.
		 * Disabling this flag might make sense, to reduce the size of a
		 * document/file. If this is possible for a document format
		 * depends on the implementation of the specific QPaintEngine.
		 *
		 */
		PaintInDeviceResolution = 1
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	// Constructor
	explicit QwtPlotRasterItem(const QString& title = QString());
	// Constructor with title
	explicit QwtPlotRasterItem(const QwtText& title);
	// Destructor
	~QwtPlotRasterItem() override;

	// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set the alpha value
	void setAlpha(int alpha);
	// Get the alpha value
	int alpha() const;

	// Set the cache policy
	void setCachePolicy(CachePolicy);
	// Get the cache policy
	CachePolicy cachePolicy() const;

	// Invalidate the cache
	void invalidateCache();

	// Draw the raster item
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	// Get the pixel hint
	virtual QRectF pixelHint(const QRectF&) const;

	// Get the interval for a specific axis
	virtual QwtInterval interval(Qt::Axis) const;
	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

protected:
	// Render an image
	virtual QImage
	renderImage(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& area, const QSize& imageSize) const = 0;

	/// Get the image map
	virtual QwtScaleMap
	imageMap(Qt::Orientation, const QwtScaleMap& map, const QRectF& area, const QSize& imageSize, double pixelSize) const;

private:
	explicit QwtPlotRasterItem(const QwtPlotRasterItem&);
	QwtPlotRasterItem& operator=(const QwtPlotRasterItem&);

	/// Initialize the raster item
	void init();

	/// Compose the image
	QImage compose(const QwtScaleMap&,
				   const QwtScaleMap&,
				   const QRectF& imageArea,
				   const QRectF& paintRect,
				   const QSize& imageSize,
				   bool doCache) const;

	QWT_DECLARE_PRIVATE(QwtPlotRasterItem)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotRasterItem::PaintAttributes)

#endif

/*** End of inlined file: qwt_plot_rasteritem.h ***/


/*** Start of inlined file: qwt_plot_scaleitem.h ***/
#ifndef QWT_PLOT_SCALE_ITEM_H
#define QWT_PLOT_SCALE_ITEM_H


class QPalette;

/**
 * @brief A class which draws a scale inside the plot canvas
 * @details QwtPlotScaleItem can be used to draw an axis inside the plot canvas.
 *          It might be synchronized to one of the axis of the plot, but can also display its own ticks and labels.
 *
 *          It is allowed to synchronize the scale item with a disabled axis. In plots with vertical and horizontal
 * scale items, it might be necessary to remove ticks at the intersections, by overloading updateScaleDiv().
 *
 *          The scale might be at a specific position (e.g 0.0) or it might be aligned to a canvas border.
 *
 * @par Example
 * The following example shows how to replace the left axis, by a scale item at the x position 0.0.
 * @code
 *   QwtPlotScaleItem *scaleItem = new QwtPlotScaleItem( QwtScaleDraw::RightScale, 0.0 );
 *   scaleItem->setFont( plot->axisWidget( QwtAxis::YLeft )->font() );
 *   scaleItem->attach(plot);
 *
 *   plot->setAxisVisible( QwtAxis::YLeft, false );
 * @endcode
 *
 */
class QWT_EXPORT QwtPlotScaleItem : public QwtPlotItem
{
public:
	// Constructor
	explicit QwtPlotScaleItem(QwtScaleDraw::Alignment = QwtScaleDraw::BottomScale, const double pos = 0.0);

	// Destructor
	~QwtPlotScaleItem() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Set the scale division
	void setScaleDiv(const QwtScaleDiv&);
	// Get the scale division
	const QwtScaleDiv& scaleDiv() const;

	// Enable/disable scale division from axis
	void setScaleDivFromAxis(bool on);
	// Check if scale division is from axis
	bool isScaleDivFromAxis() const;

	// Set the palette
	void setPalette(const QPalette&);
	// Get the palette
	QPalette palette() const;

	// Set the font
	void setFont(const QFont&);
	// Get the font
	QFont font() const;

	// Set the scale draw
	void setScaleDraw(QwtScaleDraw*);

	// Get the scale draw (const version)
	const QwtScaleDraw* scaleDraw() const;
	// Get the scale draw
	QwtScaleDraw* scaleDraw();

	// Set the position
	void setPosition(double pos);
	// Get the position
	double position() const;

	// Set the border distance
	void setBorderDistance(int);
	// Get the border distance
	int borderDistance() const;

	// Set the alignment
	void setAlignment(QwtScaleDraw::Alignment);

	// Draw the scale item
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	// Update the scale division
	virtual void updateScaleDiv(const QwtScaleDiv&, const QwtScaleDiv&) override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotScaleItem)
};

#endif

/*** End of inlined file: qwt_plot_scaleitem.h ***/


/*** Start of inlined file: qwt_plot_shapeitem.h ***/
#ifndef QWT_PLOT_SHAPE_ITEM_H
#define QWT_PLOT_SHAPE_ITEM_H


#include <qstring.h>

class QPainterPath;
class QPolygonF;

/**
 * @brief A plot item, which displays any graphical shape that can be defined by a QPainterPath
 * @details QwtPlotShapeItem displays a shape composed from intersecting and uniting
 *          regions, rectangles, ellipses or irregular areas defined by lines, and curves.
 *          The shape is displayed with a pen and brush.
 *
 *          QwtPlotShapeItem offers a couple of optimizations like clipping or weeding.
 *          These algorithms need to convert the painter path into polygons that might be
 *          less performant for paths built from curves and ellipses.
 *
 *          More complex shapes, that can't be expressed by a QPainterPath can be displayed
 *          using QwtPlotGraphicItem.
 *
 * @sa QwtPlotZone, QwtPlotGraphicItem
 *
 */
class QWT_EXPORT QwtPlotShapeItem : public QwtPlotItem
{
public:
	/**
	 * @brief Paint attributes
	 * @details Attributes to modify the drawing algorithm.
	 *          The default disables all attributes
	 * @sa setPaintAttribute(), testPaintAttribute()
	 *
	 */
	enum PaintAttribute
	{
		/**
		 * Clip polygons before painting them. In situations, where points
		 * are far outside the visible area (f.e when zooming deep) this
		 * might be a substantial improvement for the painting performance
		 *
		 * But polygon clipping will convert the painter path into
		 * polygons what might introduce a negative impact on the
		 * performance of paths composed from curves or ellipses.
		 *
		 */
		ClipPolygons = 0x01,
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/**
	 * @brief Legend modes
	 * @details Mode how to display the item on the legend
	 *
	 */
	enum LegendMode
	{
		/// Display a scaled down version of the shape
		LegendShape,

		/// Display a filled rectangle
		LegendColor
	};

	// Constructor
	explicit QwtPlotShapeItem(const QString& title = QString());
	// Constructor with title
	explicit QwtPlotShapeItem(const QwtText& title);

	// Destructor
	~QwtPlotShapeItem() override;

	// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set the legend mode
	void setLegendMode(LegendMode);
	// Get the legend mode
	LegendMode legendMode() const;

	// Set the shape as a rectangle
	void setRect(const QRectF&);
	// Set the shape as a polygon
	void setPolygon(const QPolygonF&);

	// Set the shape
	void setShape(const QPainterPath&);
	// Get the shape
	QPainterPath shape() const;

	// Set the pen
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	// Set the pen
	void setPen(const QPen&);
	// Get the pen
	QPen pen() const;

	// Set the brush
	void setBrush(const QBrush&);
	// Get the brush
	QBrush brush() const;

	// Set the render tolerance
	void setRenderTolerance(double);
	// Get the render tolerance
	double renderTolerance() const;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Draw the shape item
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

	// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

	// Get the runtime type information
	virtual int rtti() const override;

private:
	/**
	 * @brief Initialize the shape item
	 */
	void init();

	QWT_DECLARE_PRIVATE(QwtPlotShapeItem)
};

#endif

/*** End of inlined file: qwt_plot_shapeitem.h ***/


/*** Start of inlined file: qwt_plot_spectrocurve.h ***/
#ifndef QWT_PLOT_CURVE_3D_H
#define QWT_PLOT_CURVE_3D_H


class QwtColorMap;

/**
 * @brief Curve that displays 3D points as dots, where the z coordinate is mapped to a color
 * @details QwtPlotSpectroCurve displays 3D points as dots, with the z coordinate mapped to a color
 *          using a color map.
 *
 */
class QWT_EXPORT QwtPlotSpectroCurve : public QwtPlotSeriesItem, public QwtSeriesStore< QwtPoint3D >
{
public:
	/**
	 * @brief Paint attributes
	 *
	 */
	enum PaintAttribute
	{
		/// Clip points outside the canvas rectangle
		ClipPoints = 1
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/// Constructor
	explicit QwtPlotSpectroCurve(const QString& title = QString());
	/// Constructor with title
	explicit QwtPlotSpectroCurve(const QwtText& title);

	/// Destructor
	~QwtPlotSpectroCurve() override;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	/// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	/// Set the samples
	void setSamples(const QVector< QwtPoint3D >&);
	/// Set the samples
	void setSamples(QwtSeriesData< QwtPoint3D >*);

	/// Set the color map
	void setColorMap(QwtColorMap*);
	/// Get the color map
	const QwtColorMap* colorMap() const;

	/// Set the color range
	void setColorRange(const QwtInterval&);
	/// Get the color range
	const QwtInterval& colorRange() const;

	/// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	/// Set the pen width
	void setPenWidth(double);
	/// Get the pen width
	double penWidth() const;

protected:
	/// Draw the dots
	virtual void
	drawDots(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

private:
	/// Initialize the spectro curve
	void init();

	QWT_DECLARE_PRIVATE(QwtPlotSpectroCurve)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotSpectroCurve::PaintAttributes)

#endif

/*** End of inlined file: qwt_plot_spectrocurve.h ***/


/*** Start of inlined file: qwt_plot_spectrogram.h ***/
#ifndef QWT_PLOT_SPECTROGRAM_H
#define QWT_PLOT_SPECTROGRAM_H


class QwtColorMap;
template< typename T >
class QList;

/**
 * @brief A plot item, which displays a spectrogram
 * @details A spectrogram displays 3-dimensional data, where the 3rd dimension
 *          ( the intensity ) is displayed using colors. The colors are calculated
 *          from the values using a color map.
 *
 *          On multi-core systems the performance of the image composition
 *          can often be improved by dividing the area into tiles - each of them
 *          rendered in a different thread ( see QwtPlotItem::setRenderThreadCount() ).
 *
 *          In ContourMode contour lines are painted for the contour levels.
 *
 * @sa QwtRasterData, QwtColorMap, QwtPlotItem::setRenderThreadCount()
 *
 */

class QWT_EXPORT QwtPlotSpectrogram : public QwtPlotRasterItem
{
public:
	/**
	 * @brief Display modes
	 * @details The display mode controls how the raster data will be represented.
	 * @sa setDisplayMode(), testDisplayMode()
	 *
	 */

	enum DisplayMode
	{
		/// The values are mapped to colors using a color map.
		ImageMode = 0x01,

		/// The data is displayed using contour lines
		ContourMode = 0x02
	};

	Q_DECLARE_FLAGS(DisplayModes, DisplayMode)

	// Constructor
	explicit QwtPlotSpectrogram(const QString& title = QString());
	// Destructor
	~QwtPlotSpectrogram() override;

	// Set a display mode
	void setDisplayMode(DisplayMode, bool on = true);
	// Test a display mode
	bool testDisplayMode(DisplayMode) const;

	// Set the raster data
	void setData(QwtRasterData* data);
	// Get the raster data (const)
	const QwtRasterData* data() const;
	// Get the raster data
	QwtRasterData* data();

	// Set the color map
	void setColorMap(QwtColorMap*);
	// Get the color map
	const QwtColorMap* colorMap() const;

	// Set the color table size
	void setColorTableSize(int numColors);
	// Get the color table size
	int colorTableSize() const;

	// Get the interval for an axis
	virtual QwtInterval interval(Qt::Axis) const override;
	// Get the pixel hint
	virtual QRectF pixelHint(const QRectF&) const override;

	// Set the default contour pen with color, width and style
	void setDefaultContourPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	// Set the default contour pen
	void setDefaultContourPen(const QPen&);
	// Get the default contour pen
	QPen defaultContourPen() const;

	// Get the contour pen for a specific level
	virtual QPen contourPen(double level) const;

	// Set a conrec flag
	void setConrecFlag(QwtRasterData::ConrecFlag, bool on);
	// Test a conrec flag
	bool testConrecFlag(QwtRasterData::ConrecFlag) const;

	// Set the contour levels
	void setContourLevels(const QList< double >&);
	// Get the contour levels
	QList< double > contourLevels() const;

	// Get the runtime type information
	virtual int rtti() const override;

	// Draw the spectrogram
	virtual void draw(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const override;

protected:
	/**
	 * @brief Render the image
	 */
	virtual QImage
	renderImage(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& area, const QSize& imageSize) const override;

	/**
	 * @brief Calculate the contour raster size
	 */
	virtual QSize contourRasterSize(const QRectF&, const QRect&) const;

	/**
	 * @brief Render the contour lines
	 */
	virtual QwtRasterData::ContourLines renderContourLines(const QRectF& rect, const QSize& raster) const;

	/**
	 * @brief Draw the contour lines
	 */
	virtual void
	drawContourLines(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QwtRasterData::ContourLines&) const;

	/**
	 * @brief Render a tile
	 */
	void renderTile(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRect& tile, QImage*) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotSpectrogram)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotSpectrogram::DisplayModes)

#endif

/*** End of inlined file: qwt_plot_spectrogram.h ***/


/*** Start of inlined file: qwt_plot_svgitem.h ***/
#ifndef QWT_PLOT_SVG_ITEM_H
#define QWT_PLOT_SVG_ITEM_H


class QByteArray;

/**
 * @brief A plot item, which displays data in Scalable Vector Graphics (SVG) format
 * @details SVG images are often used to display maps.
 *          QwtPlotSvgItem is only a small convenience wrapper class for QwtPlotGraphicItem,
 *          that creates a QwtGraphic from SVG data.
 *
 */
class QWT_EXPORT QwtPlotSvgItem : public QwtPlotGraphicItem
{
public:
	// Constructor
	explicit QwtPlotSvgItem(const QString& title = QString());
	// Constructor with QwtText title
	explicit QwtPlotSvgItem(const QwtText& title);
	// Destructor
	~QwtPlotSvgItem() override;

	// Load an SVG file
	bool loadFile(const QRectF&, const QString& fileName);
	// Load SVG data
	bool loadData(const QRectF&, const QByteArray&);
};

#endif

/*** End of inlined file: qwt_plot_svgitem.h ***/


/*** Start of inlined file: qwt_plot_textlabel.h ***/
#ifndef QWT_PLOT_TEXT_LABEL_H
#define QWT_PLOT_TEXT_LABEL_H


class QwtText;

/**
 * @brief A plot item, which displays a text label
 * @details QwtPlotTextLabel displays a text label aligned to the plot canvas.
 *
 *          In opposite to QwtPlotMarker the position of the label is unrelated to
 *          plot coordinates.
 *
 *          As drawing a text is an expensive operation the label is cached
 *          in a pixmap to speed up replots.
 *
 * @par Example
 *  The following code shows how to add a title.
 *  @code
 *    QwtText title( "Plot Title" );
 *    title.setRenderFlags( Qt::AlignHCenter | Qt::AlignTop );
 *
 *    QFont font;
 *    font.setBold( true );
 *    title.setFont( font );
 *
 *    QwtPlotTextLabel *titleItem = new QwtPlotTextLabel();
 *    titleItem->setText( title );
 *    titleItem->attach( plot );
 *  @endcode
 *
 * @sa QwtPlotMarker
 *
 */

class QWT_EXPORT QwtPlotTextLabel : public QwtPlotItem
{
public:
	// Constructor
	QwtPlotTextLabel();
	// Destructor
	~QwtPlotTextLabel() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Set the text
	void setText(const QwtText&);
	// Get the text
	QwtText text() const;

	// Set the margin
	void setMargin(int margin);
	// Get the margin
	int margin() const;

	// Calculate the text rectangle
	virtual QRectF textRect(const QRectF&, const QSizeF&) const;

protected:
	/**
	 * @brief Draw the text label
	 */
	virtual void draw(QPainter*, const QwtScaleMap&, const QwtScaleMap&, const QRectF&) const override;

	/**
	 * @brief Invalidate the cached pixmap
	 */
	void invalidateCache();

private:
	QWT_DECLARE_PRIVATE(QwtPlotTextLabel)
};

#endif

/*** End of inlined file: qwt_plot_textlabel.h ***/


/*** Start of inlined file: qwt_plot_tradingcurve.h ***/
#ifndef QWT_PLOT_TRADING_CURVE_H
#define QWT_PLOT_TRADING_CURVE_H


/**
 * @brief QwtPlotTradingCurve illustrates movements in the price of a financial instrument over time
 * @details QwtPlotTradingCurve supports candlestick or bar ( OHLC ) charts
 *          that are used in the domain of technical analysis.
 *
 *          While the length ( height or width depending on orientation() )
 *          of each symbol depends on the corresponding OHLC sample the size
 *          of the other dimension can be controlled using:
 *
 *          - setSymbolExtent()
 *          - setSymbolMinWidth()
 *          - setSymbolMaxWidth()
 *
 *          The extent is a size in scale coordinates, so that the symbol width
 *          is increasing when the plot is zoomed in. Minimum/Maximum width
 *          is in widget coordinates independent from the zoom level.
 *          When setting the minimum and maximum to the same value, the width of
 *          the symbol is fixed.
 *
 */
class QWT_EXPORT QwtPlotTradingCurve : public QwtPlotSeriesItem, public QwtSeriesStore< QwtOHLCSample >
{
public:
	/**
	 * @brief Symbol styles
	 * @details The default setting is QwtPlotSeriesItem::CandleStick.
	 * @sa setSymbolStyle(), symbolStyle()
	 *
	 */
	enum SymbolStyle
	{
		/// Nothing is displayed
		NoSymbol = -1,

		/**
		 * A line on the chart shows the price range (the highest and lowest
		 * prices) over one unit of time, e.g. one day or one hour.
		 * Tick marks project from each side of the line indicating the
		 * opening and closing price.
		 *
		 */
		Bar,

		/**
		 * The range between opening/closing price are displayed as
		 * a filled box. The fill brush depends on the direction of the
		 * price movement. The box is connected to the highest/lowest
		 * values by lines.
		 *
		 */
		CandleStick,

		/**
		 * SymbolTypes >= UserSymbol are displayed by drawUserSymbol(),
		 * that needs to be overloaded and implemented in derived
		 * curve classes.
		 *
		 * @sa drawUserSymbol()
		 *
		 */
		UserSymbol = 100
	};

	/**
	 * @brief Direction of a price movement
	 *
	 */
	enum Direction
	{
		/// The closing price is higher than the opening price
		Increasing,

		/// The closing price is lower than the opening price
		Decreasing
	};

	/**
	 * @brief Paint attributes
	 * @details Attributes to modify the drawing algorithm.
	 * @sa setPaintAttribute(), testPaintAttribute()
	 *
	 */
	enum PaintAttribute
	{
		/// Check if a symbol is on the plot canvas before painting it.
		ClipSymbols = 0x01
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	// Constructor
	explicit QwtPlotTradingCurve(const QString& title = QString());
	// Constructor with title
	explicit QwtPlotTradingCurve(const QwtText& title);

	// Destructor
	~QwtPlotTradingCurve() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set the samples
	void setSamples(const QVector< QwtOHLCSample >&);
	// Set the samples
	void setSamples(QwtSeriesData< QwtOHLCSample >*);

	// Set the symbol style
	void setSymbolStyle(SymbolStyle style);
	// Get the symbol style
	SymbolStyle symbolStyle() const;

	// Set the symbol pen
	void setSymbolPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	// Set the symbol pen
	void setSymbolPen(const QPen&);
	// Get the symbol pen
	QPen symbolPen() const;

	// Set the symbol brush
	void setSymbolBrush(Direction, const QBrush&);
	// Get the symbol brush
	QBrush symbolBrush(Direction) const;

	// Set the symbol extent
	void setSymbolExtent(double);
	// Get the symbol extent
	double symbolExtent() const;

	// Set the minimum symbol width
	void setMinSymbolWidth(double);
	// Get the minimum symbol width
	double minSymbolWidth() const;

	// Set the maximum symbol width
	void setMaxSymbolWidth(double);
	// Get the maximum symbol width
	double maxSymbolWidth() const;

	// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	void init();

	virtual void
	drawSymbols(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

	virtual void
	drawUserSymbol(QPainter*, SymbolStyle, const QwtOHLCSample&, Qt::Orientation, bool inverted, double symbolWidth) const;

	void drawBar(QPainter*, const QwtOHLCSample&, Qt::Orientation, bool inverted, double width) const;

	void drawCandleStick(QPainter*, const QwtOHLCSample&, Qt::Orientation, double width) const;

	virtual double scaledSymbolWidth(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotTradingCurve)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotTradingCurve::PaintAttributes)

#endif

/*** End of inlined file: qwt_plot_tradingcurve.h ***/


/*** Start of inlined file: qwt_plot_vectorfield.h ***/
#ifndef QWT_PLOT_VECTOR_FIELD_H
#define QWT_PLOT_VECTOR_FIELD_H


class QwtVectorFieldSymbol;
class QwtColorMap;
class QPen;
class QBrush;

/**
 * @brief A plot item, that represents a vector field
 * @details A vector field is a representation of a points with a given magnitude and direction
 *          as arrows. While the direction affects the direction of the arrow, the magnitude
 *          might be represented as a color or by the length of the arrow.
 *
 * @sa QwtVectorFieldSymbol, QwtVectorFieldSample
 *
 */
class QWT_EXPORT QwtPlotVectorField : public QwtPlotSeriesItem, public QwtSeriesStore< QwtVectorFieldSample >
{
public:
	/**
	 * @brief Indicator origin
	 * @details Depending on the origin the indicator symbol ( usually an arrow )
	 *          will be to the position of the corresponding sample.
	 *
	 */
	enum IndicatorOrigin
	{
		/// symbol points to the sample position
		OriginHead,

		/// The arrow starts at the sample position
		OriginTail,

		/// The arrow is centered at the sample position
		OriginCenter
	};

	/**
	 * @brief Paint attributes
	 * @details Attributes to modify the rendering
	 * @sa setPaintAttribute(), testPaintAttribute()
	 *
	 */
	enum PaintAttribute
	{
		/**
		 * FilterVectors calculates an average sample from all samples
		 * that lie in the same cell of a grid that is determined by
		 * setting the rasterSize().
		 *
		 * @sa setRasterSize()
		 *
		 */
		FilterVectors = 0x01
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/**
	 * @brief Magnitude mode
	 * @details Depending on the MagnitudeMode the magnitude component will have
	 *          an impact on the attributes of the symbol/arrow.
	 *
	 * @sa setMagnitudeMode()
	 *
	 */
	enum MagnitudeMode
	{
		/**
		 * The magnitude will be mapped to a color using a color map
		 * @sa magnitudeRange(), colorMap()
		 *
		 */
		MagnitudeAsColor = 0x01,

		/**
		 * The magnitude will have an impact on the length of the arrow/symbol
		 * @sa arrowLength(), magnitudeScaleFactor()
		 *
		 */
		MagnitudeAsLength = 0x02
	};

	Q_DECLARE_FLAGS(MagnitudeModes, MagnitudeMode)

	// Constructor
	explicit QwtPlotVectorField(const QString& title = QString());
	// Constructor with title
	explicit QwtPlotVectorField(const QwtText& title);

	// Destructor
	~QwtPlotVectorField() override;

	// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set a magnitude mode
	void setMagnitudeMode(MagnitudeMode, bool on = true);
	// Test a magnitude mode
	bool testMagnitudeMode(MagnitudeMode) const;

	// Set the symbol
	void setSymbol(QwtVectorFieldSymbol*);
	// Get the symbol
	const QwtVectorFieldSymbol* symbol() const;

	// Set the pen
	void setPen(const QPen&);
	// Get the pen
	QPen pen() const;

	// Set the brush
	void setBrush(const QBrush&);
	// Get the brush
	QBrush brush() const;

	// Set the raster size
	void setRasterSize(const QSizeF&);
	// Get the raster size
	QSizeF rasterSize() const;

	// Set the indicator origin
	void setIndicatorOrigin(IndicatorOrigin);
	// Get the indicator origin
	IndicatorOrigin indicatorOrigin() const;

	// Set the samples
	void setSamples(const QVector< QwtVectorFieldSample >&);
	// Set the samples
	void setSamples(QwtVectorFieldData*);

	// Set the color map
	void setColorMap(QwtColorMap*);
	// Get the color map
	const QwtColorMap* colorMap() const;

	// Set the magnitude range
	void setMagnitudeRange(const QwtInterval&);
	// Get the magnitude range
	QwtInterval magnitudeRange() const;

	// Set the minimum arrow length
	void setMinArrowLength(double);
	// Get the minimum arrow length
	double minArrowLength() const;

	// Set the maximum arrow length
	void setMaxArrowLength(double);
	// Get the maximum arrow length
	double maxArrowLength() const;

	// Calculate the arrow length for a given magnitude
	virtual double arrowLength(double magnitude) const;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

	// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

	// Set the magnitude scale factor
	void setMagnitudeScaleFactor(double factor);
	// Get the magnitude scale factor
	double magnitudeScaleFactor() const;

protected:
	virtual void
	drawSymbols(QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& canvasRect, int from, int to) const;

	virtual void drawSymbol(QPainter*, double x, double y, double vx, double vy) const;

	virtual void dataChanged() override;

private:
	void init();

	QWT_DECLARE_PRIVATE(QwtPlotVectorField)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotVectorField::PaintAttributes)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotVectorField::MagnitudeModes)

#endif

/*** End of inlined file: qwt_plot_vectorfield.h ***/


/*** Start of inlined file: qwt_plot_boxchart.h ***/
#ifndef QWT_PLOT_BOXCHART_H
#define QWT_PLOT_BOXCHART_H



class QwtSymbol;
template< typename T >
class QwtSeriesData;

/**
 * @brief Plot item for box-and-whisker (boxplot) visualization
 * @details QwtPlotBoxChart displays statistical distributions using the boxplot format:
 *          - Box body showing Q1-Q3 interquartile range
 *          - Median line inside the box
 *          - Whiskers extending to data range or calculated bounds
 *          - Outlier symbols for points outside whiskers
 *
 *          Supports multiple box styles (Rectangle, Diamond, Notch),
 *          horizontal/vertical orientation, and extensive customization.
 *
 */
class QWT_EXPORT QwtPlotBoxChart : public QwtPlotSeriesItem, public QwtSeriesStore< QwtBoxSample >
{
public:
	/**
	 * @brief Box body display style
	 */
	enum BoxStyle
	{
		//! No box body, only whiskers and outliers
		NoBox,

		//! Traditional rectangular box (Q1-Q3)
		Rect,

		//! Diamond shape connecting extremes
		Diamond,

		//! Rectangle with notch indentation at median
		Notch
	};

	/**
	 * @brief Whisker display style
	 */
	enum WhiskerStyle
	{
		//! No whisker lines drawn
		NoWhiskers,

		//! Traditional T-bar whiskers with horizontal caps (default)
		StandardWhisker,

		//! Simple line from whiskerLower to whiskerUpper
		MinMaxLine
	};

	/**
	 * @brief Paint attributes for performance optimization
	 */
	enum PaintAttribute
	{
		//! Clip boxes before painting (performance for zoomed views)
		ClipBoxes = 0x01,

		//! Clip outlier symbols before painting
		ClipOutliers = 0x02,

		//! Use image buffer for rendering (optimization for many boxes)
		ImageBuffer = 0x04
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/**
	 * @brief Constructor
	 */
	explicit QwtPlotBoxChart(const QString& title = QString());

	/**
	 * @brief Constructor with QwtText title
	 */
	explicit QwtPlotBoxChart(const QwtText& title);

	/**
	 * @brief Destructor
	 */
	~QwtPlotBoxChart() override;

	// Get runtime type information
	virtual int rtti() const override;

	// Attach the box chart to a plot (applies color cycle if pen not user-set)
	void attach(QwtPlot* plot) override;

	// Set paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);

	// Test paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	// Set box samples
	void setSamples(const QVector< QwtBoxSample >&);
	void setSamples(QwtSeriesData< QwtBoxSample >*);

	// Set outlier samples (optional)
	void setOutliers(const QVector< QwtBoxOutlierSample >&);
	void setOutliers(QwtSeriesData< QwtBoxOutlierSample >*);

	// Get outlier data
	const QwtSeriesData< QwtBoxOutlierSample >* outlierData() const;

	// Set box style
	void setBoxStyle(BoxStyle);
	BoxStyle boxStyle() const;

	// Set whisker style
	void setWhiskerStyle(WhiskerStyle);
	WhiskerStyle whiskerStyle() const;

	// Set orientation (vertical: x-position, horizontal: y-position)
	void setOrientation(Qt::Orientation);
	Qt::Orientation orientation() const;

	// Set box width in scale coordinates
	void setBoxExtent(double extent);
	double boxExtent() const;

	// Set minimum box width in pixels
	void setMinBoxWidth(double pixels);
	double minBoxWidth() const;

	// Set maximum box width in pixels (negative = unlimited)
	void setMaxBoxWidth(double pixels);
	double maxBoxWidth() const;

	// Set pen for box outline and whiskers
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	void setPen(const QPen&);
	const QPen& pen() const;

	// Set brush for box body fill
	void setBrush(const QBrush&);
	const QBrush& brush() const;

	// Set pen for median line
	void setMedianPen(const QPen&);
	QPen medianPen() const;

	// Set symbol for outliers
	void setOutlierSymbol(const QwtSymbol*);
	const QwtSymbol* outlierSymbol() const;

	// Set symbol for the mean marker (drawn at QwtBoxSample::mean)
	void setMeanSymbol(const QwtSymbol*);
	const QwtSymbol* meanSymbol() const;

	// Show/hide median line
	void setMedianVisible(bool);
	bool isMedianVisible() const;

	// Show/hide mean marker (samples without mean draw nothing)
	void setMeanVisible(bool);
	bool isMeanVisible() const;

	// Set outlier jitter width (for overlapping outliers)
	void setOutlierJitter(double jitterWidth);
	double outlierJitter() const;

	// Draw the series
	virtual void drawSeries(QPainter*,
							const QwtScaleMap& xMap,
							const QwtScaleMap& yMap,
							const QRectF& canvasRect,
							int from,
							int to) const override;

	// Get bounding rectangle
	virtual QRectF boundingRect() const override;

	// Get legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	//! Initialize
	void init();

	//! Calculate scaled box width in pixels
	virtual double scaledBoxWidth(const QwtScaleMap& posMap, const QwtScaleMap& valueMap, const QRectF& canvasRect) const;

	//! Draw a single box
	virtual void
	drawBox(QPainter*, const QwtBoxSample&, Qt::Orientation, double boxWidth, double posPixel, const QwtScaleMap& valueMap) const;

	//! Draw whiskers for a single box
	virtual void drawWhiskers(QPainter*,
							  const QwtBoxSample&,
							  Qt::Orientation,
							  double boxWidth,
							  double posPixel,
							  const QwtScaleMap& valueMap) const;

	//! Draw median line for a single box
	virtual void drawMedian(QPainter*,
							const QwtBoxSample&,
							Qt::Orientation,
							double boxWidth,
							double posPixel,
							const QwtScaleMap& valueMap) const;

	//! Draw outliers for boxes in range
	virtual void drawOutliers(QPainter*,
							  const QwtScaleMap& posMap,
							  const QwtScaleMap& valueMap,
							  const QRectF& canvasRect,
							  int from,
							  int to) const;

	//! Draw a single outlier symbol
	virtual void drawOutlierSymbol(QPainter*, double posPixel, double valuePixel, const QwtSymbol& symbol) const;

private:
	QWT_DECLARE_PRIVATE(QwtPlotBoxChart)

	QwtSeriesData< QwtBoxOutlierSample >* m_outlierData;
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotBoxChart::PaintAttributes)

#endif  // QWT_PLOT_BOXCHART_H
/*** End of inlined file: qwt_plot_boxchart.h ***/


/*** Start of inlined file: qwt_plot_zoneitem.h ***/
#ifndef QWT_PLOT_ZONE_ITEM_H
#define QWT_PLOT_ZONE_ITEM_H


#include <qnamespace.h>
class QwtInterval;
class QPen;
class QBrush;

/**
 * @brief A plot item, which displays a zone
 * @details A horizontal zone highlights an interval of the y axis - a vertical
 *          zone an interval of the x axis - and is unbounded in the opposite direction.
 *          It is filled with a brush and its border lines are optionally displayed with a pen.
 *
 * @note For displaying an area that is bounded for x and y coordinates
 *       use QwtPlotShapeItem
 *
 */
class QWT_EXPORT QwtPlotZoneItem : public QwtPlotItem
{
public:
	// Constructor
	explicit QwtPlotZoneItem();
	// Destructor
	~QwtPlotZoneItem() override;

	// Get the runtime type information
	virtual int rtti() const override;

	// Set the orientation
	void setOrientation(Qt::Orientation);
	// Get the orientation
	Qt::Orientation orientation() const;

	// Set the interval
	void setInterval(double min, double max);
	// Set the interval
	void setInterval(const QwtInterval&);
	// Get the interval
	QwtInterval interval() const;

	// Set the pen
	void setPen(const QColor&, qreal width = 0.0, Qt::PenStyle = Qt::SolidLine);
	// Set the pen
	void setPen(const QPen&);
	// Get the pen
	const QPen& pen() const;

	// Set the brush
	void setBrush(const QBrush&);
	// Get the brush
	const QBrush& brush() const;

	// Draw the zone
	virtual void draw(QPainter*, const QwtScaleMap&, const QwtScaleMap&, const QRectF& canvasRect) const override;

	// Get the bounding rectangle
	virtual QRectF boundingRect() const override;

private:
	QWT_DECLARE_PRIVATE(QwtPlotZoneItem)
};

#endif

/*** End of inlined file: qwt_plot_zoneitem.h ***/


/*** Start of inlined file: qwt_plot_panner.h ***/
#ifndef QWT_PLOT_PANNER_H
#define QWT_PLOT_PANNER_H

// qt
class QWidget;

// qwt
class QwtPlot;

/**
 * @brief QwtPlotPanner provides panning of a plot canvas
 * @details QwtPlotPanner is a QwtPicker that translates all pixel coordinates
 *          into plot coordinates and provides panning functionality for the plot canvas.
 */
class QWT_EXPORT QwtPlotPanner : public QwtPicker
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtPlotPanner)
public:
	// Constructor
	explicit QwtPlotPanner(QWidget* canvas);
	// Destructor
	~QwtPlotPanner() override;

	// Get the canvas widget
	QWidget* canvas();
	// Get the canvas widget (const)
	const QWidget* canvas() const;

	// Get the plot widget
	QwtPlot* plot();
	// Get the plot widget (const)
	const QwtPlot* plot() const;

	// Set the orientations for panning
	void setOrientations(Qt::Orientations);
	// Get the orientations for panning
	Qt::Orientations orientations() const;
	// Check if an orientation is enabled
	bool isOrientationEnabled(Qt::Orientation) const;

	// Set the mouse button and modifiers for panning
	void setMouseButton(Qt::MouseButton button, Qt::KeyboardModifiers modifiers = Qt::NoModifier);
	// Get the mouse button and modifiers for panning
	void getMouseButton(Qt::MouseButton& button, Qt::KeyboardModifiers& modifiers) const;

public Q_SLOTS:
	// Move the canvas by dx, dy
	void moveCanvas(int dx, int dy);

Q_SIGNALS:
	/**
	 * @brief Signal emitted after the canvas has been panned
	 * @param dx Offset in x-direction
	 * @param dy Offset in y-direction
	 */
	void panned(int dx, int dy);

protected:
	/// Handle mouse press events
	virtual void widgetMousePressEvent(QMouseEvent* mouseEvent) override;
	/// Move the selection
	virtual void move(const QPoint&) override;
	/// End the panning operation
	virtual bool end(bool ok = true) override;

private:
	/// Initialize the panner
	void init();
};
#endif  // QWT_PLOT_PANNER_H

/*** End of inlined file: qwt_plot_panner.h ***/


/*** Start of inlined file: qwt_plot_axis_zoomer.h ***/
#ifndef QWT_PLOT_AXIS_ZOOMER_H
#define QWT_PLOT_AXIS_ZOOMER_H


class QSizeF;
template< typename T >
class QStack;

/**
 * @brief QwtPlotAxisZoomer provides stacked zooming for a plot widget
 * @details QwtPlotAxisZoomer selects rectangles from user inputs ( mouse or keyboard )
 *          translates them into plot coordinates and adjusts the axes to them.
 *          The selection is supported by a rubber band and optionally by displaying
 *          the coordinates of the current mouse position.
 *
 *          Zooming can be repeated as often as possible, limited only by
 *          maxStackDepth() or minZoomSize().  Each rectangle is pushed on a stack.
 *
 *          The default setting how to select rectangles is
 *          a QwtPickerDragRectMachine with the following bindings:
 *
 *          - QwtEventPattern::MouseSelect1
 *           The first point of the zoom rectangle is selected by a mouse press,
 *           the second point from the position, where the mouse is released.
 *
 *          - QwtEventPattern::KeySelect1
 *           The first key press selects the first, the second key press
 *           selects the second point.
 *
 *          - QwtEventPattern::KeyAbort
 *           Discard the selection in the state, where the first point
 *           is selected.
 *
 *          To traverse the zoom stack the following bindings are used:
 *
 *          - QwtEventPattern::MouseSelect3, QwtEventPattern::KeyUndo
 *           Zoom out one position on the zoom stack
 *
 *          - QwtEventPattern::MouseSelect6, QwtEventPattern::KeyRedo
 *           Zoom in one position on the zoom stack
 *
 *          - QwtEventPattern::MouseSelect2, QwtEventPattern::KeyHome
 *           Zoom to the zoom base
 *
 *          The setKeyPattern() and setMousePattern() functions can be used
 *          to configure the zoomer actions. The following example
 *          shows, how to configure the 'I' and 'O' keys for zooming in and out
 *          one position on the zoom stack. The "Home" key is used to
 *          "unzoom" the plot.
 *
 *          @code
 *          zoomer = new QwtPlotAxisZoomer( plot );
 *          zoomer->setKeyPattern( QwtEventPattern::KeyRedo, Qt::Key_I, Qt::ShiftModifier );
 *          zoomer->setKeyPattern( QwtEventPattern::KeyUndo, Qt::Key_O, Qt::ShiftModifier );
 *          zoomer->setKeyPattern( QwtEventPattern::KeyHome, Qt::Key_Home );
 *          @endcode
 *
 *          QwtPlotAxisZoomer is tailored for plots with one x and y axis, but it is
 *          allowed to attach a second QwtPlotAxisZoomer ( without rubber band and tracker )
 *          for the other axes.
 *
 * @note The realtime example includes an derived zoomer class that adds
 *       scrollbars to the plot canvas.
 * @sa QwtPlotPanner, QwtPlotMagnifier
 *
 */
class QWT_EXPORT QwtPlotAxisZoomer : public QwtPlotPicker
{
	Q_OBJECT
public:
	// Constructor
	explicit QwtPlotAxisZoomer(QWidget*, bool doReplot = true);
	// Constructor with specified axes
	explicit QwtPlotAxisZoomer(QwtAxisId xAxis, QwtAxisId yAxis, QWidget*, bool doReplot = true);

	// Destructor
	~QwtPlotAxisZoomer() override;

	// Set zoom base from current scales
	virtual void setZoomBase(bool doReplot = true);
	// Set zoom base from a rectangle
	virtual void setZoomBase(const QRectF&);

	// Get zoom base rectangle
	QRectF zoomBase() const;
	// Get current zoom rectangle
	QRectF zoomRect() const;

	// Set the axes for the zoomer
	virtual void setAxes(QwtAxisId xAxis, QwtAxisId yAxis) override;

	// Set maximum zoom stack depth
	void setMaxStackDepth(int);
	// Get maximum zoom stack depth
	int maxStackDepth() const;

	// Get the zoom stack
	const QStack< QRectF >& zoomStack() const;
	// Set the zoom stack
	void setZoomStack(const QStack< QRectF >&, int zoomRectIndex = -1);

	// Get current zoom rectangle index in stack
	uint zoomRectIndex() const;

public Q_SLOTS:
	// Move zoom rectangle by offset
	void moveBy(double dx, double dy);
	// Move zoom rectangle to position
	virtual void moveTo(const QPointF&);

	// Zoom to a rectangle
	virtual void zoom(const QRectF&);
	// Zoom by offset in stack
	virtual void zoom(int offset);

Q_SIGNALS:
	/**
	 * A signal emitting the zoomRect(), when the plot has been
	 * zoomed in or out.
	 * @param rect Current zoom rectangle.
	 *
	 */
	void zoomed(const QRectF& rect);

protected:
	/// Rescale the plot
	virtual void rescale();

	/// Get minimum zoom size
	virtual QSizeF minZoomSize() const;

	/// Handle mouse release event
	virtual void widgetMouseReleaseEvent(QMouseEvent*) override;
	/// Handle key press event
	virtual void widgetKeyPressEvent(QKeyEvent*) override;

	/// Begin selection
	virtual void begin() override;
	/// End selection
	virtual bool end(bool ok = true) override;
	/// Accept selection
	virtual bool accept(QPolygon&) const override;

private:
	/// Initialize the zoomer
	void init(bool doReplot);

	QWT_DECLARE_PRIVATE(QwtPlotAxisZoomer)
};

#endif

/*** End of inlined file: qwt_plot_axis_zoomer.h ***/


/*** Start of inlined file: qwt_plot_canvas_zoomer.h ***/
#ifndef QWT_PLOT_CANVAS_ZOOMER_H
#define QWT_PLOT_CANVAS_ZOOMER_H

#include <QPointer>
// Qt
class QSizeF;
template< typename T >
class QStack;
// Qwt
class QwtPlot;

/**
 * @brief Struct that stores zoom states for all four axes
 */
struct QWT_EXPORT QwtPlotCanvasZoomState
{
public:
	// Default constructor
	QwtPlotCanvasZoomState();

	// Constructor with plot and axis intervals
	QwtPlotCanvasZoomState(QwtPlot* p,
						   const QwtInterval& yLeft,
						   const QwtInterval& yRight,
						   const QwtInterval& xBottom,
						   const QwtInterval& xTop);

	// Create zoom state from current plot axis ranges
	static QwtPlotCanvasZoomState fromPlot(QwtPlot* plot);

	// Apply this zoom state to the associated plot
	void apply() const;

	// Check if two zoom states are equal
	bool operator==(const QwtPlotCanvasZoomState& other) const;

	// Check if two zoom states are not equal
	bool operator!=(const QwtPlotCanvasZoomState& other) const;

	// Check if this zoom state is valid (has an associated plot)
	bool isValid() const;

public:
	QPointer< QwtPlot > plot;
	QwtInterval axisInterval[ QwtAxis::AxisPositions ];
};
Q_DECLARE_METATYPE(QwtPlotCanvasZoomState)

/**
 * @brief QwtPlotCanvasZoomer provides zooming for all axes of a plot canvas
 * @details QwtPlotCanvasZoomer selects rectangles from user inputs (mouse or keyboard)
 *          and adjusts ALL axes of the plot simultaneously. Unlike QwtPlotZoomer which
 *          only works on two axes, this zoomer works on the entire canvas and maintains
 *          separate ranges for all four axes.
 *
 *          The selection is supported by a rubber band and optionally by displaying
 *          the coordinates of the current mouse position.
 *
 *          Zooming can be repeated as often as possible, limited only by
 *          maxStackDepth() or minZoomSize(). Each zoom state is pushed on a stack.
 *
 *          Mouse shortcuts:
 *          - MouseSelect2: Reset to base
 *          - MouseSelect3: Zoom out (back)
 *          - MouseSelect6: Zoom in (forward)
 *
 *          Keyboard shortcuts:
 *          - KeyUndo: Zoom out (back)
 *          - KeyRedo: Zoom in (forward)
 *          - KeyHome: Reset to base
 *
 * @sa QwtPlotPanner, QwtPlotMagnifier
 */
class QWT_EXPORT QwtPlotCanvasZoomer : public QwtCanvasPicker
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtPlotCanvasZoomer)
public:
	// Constructor
	explicit QwtPlotCanvasZoomer(QWidget* canvas, bool doReplot = true);

	// Destructor
	~QwtPlotCanvasZoomer() override;

	// Set zoom base to current axis ranges, min zoom size is calculated based on this
	virtual void setZoomBase(bool doReplot = true);

	// Enable or disable automatic replot after zoom operations
	void setAutoReplot(bool on = true);

	// Check if automatic replot is enabled
	bool isAutoReplot() const;

	// Get the base zoom state (initial unzoomed state)
	QList< QwtPlotCanvasZoomState > zoomBase() const;

	// Get the current zoom state
	QList< QwtPlotCanvasZoomState > zoomState() const;

	// Set maximum number of zoom levels in the stack, -1 for unlimited
	void setMaxStackDepth(int);

	// Get maximum stack depth
	int maxStackDepth() const;

	// Get the zoom stack containing all zoom states
	const QStack< QList< QwtPlotCanvasZoomState > >& zoomStack() const;

	// Get the current zoom state index in the stack
	uint zoomStateIndex() const;

public Q_SLOTS:
	// Navigate in the zoom stack by offset (negative = zoom out, positive = zoom in)
	virtual void zoom(int offset);

	// Append a new zoom state to the stack
	virtual void appendZoom(const QList< QwtPlotCanvasZoomState >& rect);

Q_SIGNALS:
	/**
	 * @brief Signal emitted when the plot has been zoomed in or out
	 * @param state Current zoom state containing all axis ranges
	 */
	void zoomed(const QList< QwtPlotCanvasZoomState >& state);

protected:
	virtual void rescale();

	virtual void widgetMouseReleaseEvent(QMouseEvent*) override;
	virtual void widgetKeyPressEvent(QKeyEvent*) override;

	virtual void begin() override;
	virtual bool end(bool ok = true) override;
	virtual bool accept(QPolygon&) const override;

private:
	void init(bool doReplot);

	QList< QwtPlotCanvasZoomState > canvasRectToZoomStateList(const QRect& pixelRect) const;
	QwtPlotCanvasZoomState canvasRectToZoomState(QwtPlot* plt, const QRect& pixelRect) const;
	void moveCurrentState(double dx, double dy);
};

#endif  // QWTCANVASZOOMER_H

/*** End of inlined file: qwt_plot_canvas_zoomer.h ***/

// utility classes

// polar items

/*** Start of inlined file: qwt_polar_canvas.h ***/
#ifndef QWT_POLAR_CANVAS_H
#define QWT_POLAR_CANVAS_H

#include <qframe.h>
class QPainter;
class QwtPolarPlot;

/**
 * @brief Canvas of a QwtPolarPlot
 * @details The canvas is the widget, where all polar items are painted to.
 *
 * @note In opposite to QwtPlot all axes are painted on the canvas.
 * @sa QwtPolarPlot
 */
class QWT_EXPORT QwtPolarCanvas : public QFrame
{
	Q_OBJECT

public:
	/**
	 * @brief Paint attributes
	 * @details The default setting enables BackingStore
	 * @sa setPaintAttribute(), testPaintAttribute(), backingStore()
	 */
	enum PaintAttribute
	{
		/**
		 * Paint double buffered and reuse the content of the pixmap buffer
		 * for some spontaneous repaints that happen when a plot gets unhidden,
		 * deiconified or changes the focus.
		 */
		BackingStore = 0x01,

		/**
		 * Repaint immediately inside replot() instead of scheduling a
		 * coalesced Qt update() event.
		 */
		ImmediatePaint = 0x02
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/// Constructor
	explicit QwtPolarCanvas(QwtPolarPlot*);
	/// Destructor
	~QwtPolarCanvas() override;

	/// Get the plot
	QwtPolarPlot* plot();
	/// Get the plot (const version)
	const QwtPolarPlot* plot() const;

	/// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	/// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	/// Get the backing store
	const QPixmap* backingStore() const;
	/// Invalidate the backing store
	void invalidateBackingStore();

	/// Inverse transform from widget coordinates to polar coordinates
	QwtPointPolar invTransform(const QPoint&) const;
	/// Transform from polar coordinates to widget coordinates
	QPoint transform(const QwtPointPolar&) const;

public Q_SLOTS:
	/// Invalidate backing store and schedule (or immediately trigger) a repaint
	void replot();

protected:
	/// Handle paint events
	virtual void paintEvent(QPaintEvent*) override;
	/// Handle resize events
	virtual void resizeEvent(QResizeEvent*) override;

private:
	QWT_DECLARE_PRIVATE(QwtPolarCanvas)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarCanvas::PaintAttributes)

#endif

/*** End of inlined file: qwt_polar_canvas.h ***/



/*** Start of inlined file: qwt_polar_item.h ***/
#ifndef QWT_POLAR_ITEM_H
#define QWT_POLAR_ITEM_H



class QString;
class QRect;
class QPointF;
class QPainter;
class QwtPolarPlot;
class QwtScaleMap;
class QwtScaleDiv;

/**
 * @brief Base class for items on a polar plot
 * @details A QwtPolarItem is "something that can be painted on the canvas".
 *          It is connected to the QwtPolar framework by a couple of virtual methods,
 *          that are individually implemented in derived item classes.
 *          QwtPolar offers an implementation of the most common types of items,
 *          but deriving from QwtPolarItem makes it easy to implement additional types of items.
 */
class QWT_EXPORT QwtPolarItem
{
public:
	/*!
	 * @brief Runtime type information
	 * @details RttiValues is used to cast plot items, without having to enable runtime type information of the compiler.
	 */
	enum RttiValues
	{
		//! Unspecific value, that can be used, when it doesn't matter
		Rtti_PolarItem = 0,

		//! For QwtPolarGrid
		Rtti_PolarGrid,

		//! For QwtPolarMarker
		Rtti_PolarMarker,

		//! For QwtPolarCurve
		Rtti_PolarCurve,

		//! For QwtPolarSpectrogram
		Rtti_PolarSpectrogram,

		/*!
		   Values >= Rtti_PolarUserItem are reserved for plot items
		   not implemented in the QwtPolar library.
		 */
		Rtti_PolarUserItem = 1000
	};

	/*!
	 * @brief Plot Item Attributes
	 * @sa setItemAttribute(), testItemAttribute()
	 */
	enum ItemAttribute
	{
		//! The item is represented on the legend.
		Legend = 0x01,

		/*!
		   The boundingRect() of the item is included in the
		   autoscaling calculation.
		 */
		AutoScale = 0x02
	};

	Q_DECLARE_FLAGS(ItemAttributes, ItemAttribute)

	/*!
	 * @brief Render hints
	 * @sa setRenderHint(), testRenderHint()
	 */
	enum RenderHint
	{
		//! Enable antialiasing
		RenderAntialiased = 0x01
	};

	Q_DECLARE_FLAGS(RenderHints, RenderHint)

	/// Constructor
	explicit QwtPolarItem(const QwtText& title = QwtText());
	/// Destructor
	virtual ~QwtPolarItem();

	/// Attach the item to a plot
	void attach(QwtPolarPlot* plot);
	/// Detach the item from its plot
	void detach();

	/// Get the attached plot
	QwtPolarPlot* plot() const;

	/// Set the title from a QString
	void setTitle(const QString& title);
	/// Set the title from a QwtText
	void setTitle(const QwtText& title);
	/// Get the title
	const QwtText& title() const;

	/// Get the runtime type information
	virtual int rtti() const;

	/// Set an item attribute
	void setItemAttribute(ItemAttribute, bool on = true);
	/// Test an item attribute
	bool testItemAttribute(ItemAttribute) const;

	/// Set a render hint
	void setRenderHint(RenderHint, bool on = true);
	/// Test a render hint
	bool testRenderHint(RenderHint) const;

	/// Set the number of render threads
	void setRenderThreadCount(uint numThreads);
	/// Get the number of render threads
	uint renderThreadCount() const;

	/// Get the z value
	double z() const;
	/// Set the z value
	void setZ(double z);

	/// Show the item
	void show();
	/// Hide the item
	void hide();
	/// Set the visibility
	virtual void setVisible(bool);
	/// Get the visibility
	bool isVisible() const;

	/// Update the item and trigger autoRefresh
	virtual void itemChanged();
	/// Update the legend
	virtual void legendChanged();

	/*!
	 * @brief Draw the item
	 * @param painter Painter
	 * @param azimuthMap Maps azimuth values to values related to 0.0, M_2PI
	 * @param radialMap Maps radius values into painter coordinates
	 * @param pole Position of the pole in painter coordinates
	 * @param radius Radius of the complete plot area in painter coordinates
	 * @param canvasRect Contents rect of the canvas in painter coordinates
	 */
	virtual void draw(QPainter* painter,
					  const QwtScaleMap& azimuthMap,
					  const QwtScaleMap& radialMap,
					  const QPointF& pole,
					  double radius,
					  const QRectF& canvasRect) const = 0;

	/// Get the bounding interval for a scale
	virtual QwtInterval boundingInterval(int scaleId) const;

	/// Update the scale division
	virtual void updateScaleDiv(const QwtScaleDiv&, const QwtScaleDiv&, const QwtInterval&);

	/// Get the margin hint
	virtual int marginHint() const;

	/// Set the legend icon size
	void setLegendIconSize(const QSize&);
	/// Get the legend icon size
	QSize legendIconSize() const;

	/// Get the legend data
	virtual QList< QwtLegendData > legendData() const;
	/// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const;

private:
	QwtPolarItem(const QwtPolarItem&)            = delete;
	QwtPolarItem& operator=(const QwtPolarItem&) = delete;

	QWT_DECLARE_PRIVATE(QwtPolarItem)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarItem::ItemAttributes)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarItem::RenderHints)

Q_DECLARE_METATYPE(QwtPolarItem*)

#endif

/*** End of inlined file: qwt_polar_item.h ***/


/*** Start of inlined file: qwt_polar_itemdict.h ***/
#ifndef QWT_POLAR_ITEMDICT_H
#define QWT_POLAR_ITEMDICT_H


#include <qlist.h>

using QwtPolarItemIterator = QList< QwtPolarItem* >::ConstIterator;
using QwtPolarItemList     = QList< QwtPolarItem* >;

/**
 * @brief A dictionary for polar plot items
 * @details QwtPolarItemDict organizes polar plot items in increasing z-order.
 *          If autoDelete() is enabled, all attached items will be deleted
 *          in the destructor of the dictionary.
 *
 * @sa QwtPolarItem::attach(), QwtPolarItem::detach(), QwtPolarItem::z()
 */
class QWT_EXPORT QwtPolarItemDict
{
public:
	/// Constructor
	explicit QwtPolarItemDict();
	/// Destructor
	~QwtPolarItemDict();

	/// Set auto delete
	void setAutoDelete(bool);
	/// Get auto delete
	bool autoDelete() const;

	/// Get the item list
	const QwtPolarItemList& itemList() const;

	/// Detach items
	void detachItems(int rtti = QwtPolarItem::Rtti_PolarItem, bool autoDelete = true);

protected:
	/// Insert an item
	void insertItem(QwtPolarItem*);
	/// Remove an item
	void removeItem(QwtPolarItem*);

private:
	QWT_DECLARE_PRIVATE(QwtPolarItemDict)
};

#endif

/*** End of inlined file: qwt_polar_itemdict.h ***/


/*** Start of inlined file: qwt_polar_curve.h ***/
#ifndef QWT_POLAR_CURVE_H
#define QWT_POLAR_CURVE_H



class QPainter;
class QwtSymbol;
class QwtCurveFitter;

/**
 * @brief An item, that represents a series of points
 * @details A curve is the representation of a series of points in polar coordinates.
 *          The points are connected to the curve using the abstract QwtData interface.
 *
 * @sa QwtPolarPlot, QwtSymbol, QwtScaleMap
 */
class QWT_EXPORT QwtPolarCurve : public QwtPolarItem
{
public:
	/**
	 * @brief Curve styles
	 * @sa setStyle(), style()
	 */
	enum CurveStyle
	{
		/// Don't draw a curve. Note: This doesn't affect the symbols.
		NoCurve,

		/**
		 * Connect the points with straight lines. The lines might
		 * be interpolated depending on the 'Fitted' attribute. Curve
		 * fitting can be configured using setCurveFitter().
		 */
		Lines,

		/// Values > 100 are reserved for user specific curve styles
		UserCurve = 100
	};

	/**
	 * @brief Attributes how to represent the curve on the legend
	 * @details If none of the flags is activated QwtPlotCurve tries to find
	 *          a color representing the curve and paints a rectangle with it.
	 *          In the default setting all attributes are off.
	 * @sa setLegendAttribute(), testLegendAttribute()
	 */
	enum LegendAttribute
	{
		/**
		 * If the curveStyle() is not NoCurve a line is painted with the curvePen().
		 */
		LegendShowLine = 0x01,

		/**
		 * If the curve has a valid symbol it is painted.
		 */
		LegendShowSymbol = 0x02
	};

	Q_DECLARE_FLAGS(LegendAttributes, LegendAttribute)

	/// Constructor
	explicit QwtPolarCurve();
	/// Constructor with title
	explicit QwtPolarCurve(const QwtText& title);
	/// Constructor with title string
	explicit QwtPolarCurve(const QString& title);

	/// Destructor
	~QwtPolarCurve() override;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Set a legend attribute
	void setLegendAttribute(LegendAttribute, bool on = true);
	/// Test a legend attribute
	bool testLegendAttribute(LegendAttribute) const;

	/// Set the data
	void setData(QwtSeriesData< QwtPointPolar >* data);
	/// Get the data
	const QwtSeriesData< QwtPointPolar >* data() const;

	/// Get the data size
	size_t dataSize() const;
	/// Get a sample
	QwtPointPolar sample(int i) const;

	/// Set the pen
	void setPen(const QPen&);
	/// Get the pen
	const QPen& pen() const;

	/// Set the curve style
	void setStyle(CurveStyle style);
	/// Get the curve style
	CurveStyle style() const;

	/// Set the symbol
	void setSymbol(QwtSymbol*);
	/// Get the symbol
	const QwtSymbol* symbol() const;

	/// Set the curve fitter
	void setCurveFitter(QwtCurveFitter*);
	/// Get the curve fitter
	QwtCurveFitter* curveFitter() const;

	/// Draw the curve
	virtual void draw(QPainter* p,
					  const QwtScaleMap& azimuthMap,
					  const QwtScaleMap& radialMap,
					  const QPointF& pole,
					  double radius,
					  const QRectF& canvasRect) const override;

	/// Draw the curve from index to index
	virtual void
	draw(QPainter* p, const QwtScaleMap& azimuthMap, const QwtScaleMap& radialMap, const QPointF& pole, int from, int to) const;

	/// Get the bounding interval for a scale
	virtual QwtInterval boundingInterval(int scaleId) const override;

	/// Get the legend icon
	virtual QwtGraphic legendIcon(int index, const QSizeF&) const override;

protected:
	/// Initialize the curve
	void init();

	/// Draw the curve
	virtual void drawCurve(QPainter*,
						   int style,
						   const QwtScaleMap& azimuthMap,
						   const QwtScaleMap& radialMap,
						   const QPointF& pole,
						   int from,
						   int to) const;

	/// Draw the symbols
	virtual void drawSymbols(QPainter*,
							 const QwtSymbol&,
							 const QwtScaleMap& azimuthMap,
							 const QwtScaleMap& radialMap,
							 const QPointF& pole,
							 int from,
							 int to) const;

	/// Draw the lines
	void
	drawLines(QPainter*, const QwtScaleMap& azimuthMap, const QwtScaleMap& radialMap, const QPointF& pole, int from, int to) const;

private:
	QwtSeriesData< QwtPointPolar >* m_series;

	QWT_DECLARE_PRIVATE(QwtPolarCurve)
};

//! @return the the curve data
inline const QwtSeriesData< QwtPointPolar >* QwtPolarCurve::data() const
{
	return m_series;
}

/*!
	@param i index
	@return point at position i
 */
inline QwtPointPolar QwtPolarCurve::sample(int i) const
{
	return m_series->sample(i);
}

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarCurve::LegendAttributes)

#endif

/*** End of inlined file: qwt_polar_curve.h ***/


/*** Start of inlined file: qwt_polar_magnifier.h ***/
#ifndef QWT_POLAR_MAGNIFIER_H
#define QWT_POLAR_MAGNIFIER_H


class QwtPolarPlot;
class QwtPolarCanvas;

/**
 * @brief QwtPolarMagnifier provides zooming, by magnifying in steps
 * @details Using QwtPlotMagnifier a plot can be zoomed in/out in steps using
 *          keys, the mouse wheel or moving a mouse button in vertical direction.
 *
 *          Together with QwtPolarPanner it is possible to implement
 *          an individual navigation of the plot canvas.
 *
 * @sa QwtPolarPanner, QwtPolarPlot, QwtPolarCanvas
 */
class QWT_EXPORT QwtPolarMagnifier : public QwtMagnifier
{
	Q_OBJECT

public:
	/// Constructor
	explicit QwtPolarMagnifier(QwtPolarCanvas*);
	/// Destructor
	~QwtPolarMagnifier() override;

	/// Set the unzoom key
	void setUnzoomKey(int key, int modifiers);
	/// Get the unzoom key
	void getUnzoomKey(int& key, int& modifiers) const;

	/// Get the plot
	QwtPolarPlot* plot();
	/// Get the plot (const version)
	const QwtPolarPlot* plot() const;

	/// Get the canvas
	QwtPolarCanvas* canvas();
	/// Get the canvas (const version)
	const QwtPolarCanvas* canvas() const;

public Q_SLOTS:
	/// Rescale the plot
	virtual void rescale(double factor) override;
	/// Unzoom the plot
	void unzoom();

protected:
	/// Handle key press events
	virtual void widgetKeyPressEvent(QKeyEvent*) override;

private:
	QWT_DECLARE_PRIVATE(QwtPolarMagnifier)
};

#endif

/*** End of inlined file: qwt_polar_magnifier.h ***/


/*** Start of inlined file: qwt_polar_marker.h ***/
#ifndef QWT_POLAR_MARKER_H
#define QWT_POLAR_MARKER_H



class QRect;
class QwtText;
class QwtSymbol;

/**
 * @brief A class for drawing markers
 * @details A marker can be a a symbol, a label or a combination of them, which can
 *          be drawn around a center point inside a bounding rectangle.
 *
 *          The setSymbol() member assigns a symbol to the marker.
 *          The symbol is drawn at the specified point.
 *
 *          With setLabel(), a label can be assigned to the marker.
 *          The setLabelAlignment() member specifies where the label is
 *          drawn. All the Align*-constants in Qt::AlignmentFlags (see Qt documentation)
 *          are valid. The alignment refers to the center point of
 *          the marker, which means, for example, that the label would be painted
 *          left above the center point if the alignment was set to AlignLeft|AlignTop.
 */
class QWT_EXPORT QwtPolarMarker : public QwtPolarItem
{
public:
	/// Constructor
	explicit QwtPolarMarker();
	/// Destructor
	~QwtPolarMarker() override;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Set the position
	void setPosition(const QwtPointPolar&);
	/// Get the position
	QwtPointPolar position() const;

	/// Set the symbol
	void setSymbol(const QwtSymbol* s);
	/// Get the symbol
	const QwtSymbol* symbol() const;

	/// Set the label
	void setLabel(const QwtText&);
	/// Get the label
	QwtText label() const;

	/// Set the label alignment
	void setLabelAlignment(Qt::Alignment);
	/// Get the label alignment
	Qt::Alignment labelAlignment() const;

	/// Draw the marker
	virtual void draw(QPainter* painter,
					  const QwtScaleMap& azimuthMap,
					  const QwtScaleMap& radialMap,
					  const QPointF& pole,
					  double radius,
					  const QRectF& canvasRect) const override;

	/// Get the bounding interval for a scale
	virtual QwtInterval boundingInterval(int scaleId) const override;

private:
	QWT_DECLARE_PRIVATE(QwtPolarMarker)
};

#endif

/*** End of inlined file: qwt_polar_marker.h ***/


/*** Start of inlined file: qwt_polar_cache_panner.h ***/
#ifndef QWT_POLAR_PANNER_H
#define QWT_POLAR_PANNER_H


class QwtPolarPlot;
class QwtPolarCanvas;
/**
 * @brief QwtPolarCachePanner provides panning of a polar plot canvas
 * @details QwtPolarPanner is a panner for a QwtPolarCanvas, that
 *          adjusts the visible area after dropping
 *          the canvas on its new position.
 *
 *          Together with QwtPolarMagnifier individual ways
 *          of navigating on a QwtPolarPlot widget can be implemented easily.
 *
 * @sa QwtPolarMagnifier
 */
class QWT_EXPORT QwtPolarCachePanner : public QwtCachePanner
{
	Q_OBJECT

public:
	/// Constructor
	explicit QwtPolarCachePanner(QwtPolarCanvas*);
	/// Destructor
	~QwtPolarCachePanner() override;

	/// Get the plot
	QwtPolarPlot* plot();
	/// Get the plot (const version)
	const QwtPolarPlot* plot() const;

	/// Get the canvas
	QwtPolarCanvas* canvas();
	/// Get the canvas (const version)
	const QwtPolarCanvas* canvas() const;

public Q_SLOTS:
	/// Move the plot
	virtual void movePlot(int dx, int dy);

protected:
	/// Handle mouse press events
	virtual void widgetMousePressEvent(QMouseEvent*) override;
};

#endif

/*** End of inlined file: qwt_polar_cache_panner.h ***/


/*** Start of inlined file: qwt_polar_picker.h ***/
#ifndef QWT_POLAR_PICKER_H
#define QWT_POLAR_PICKER_H


#include <qvector.h>
#include <qpainterpath.h>

class QwtPolarPlot;
class QwtPolarCanvas;
class QwtPointPolar;

/**
 * @brief QwtPolarPicker provides selections on a plot canvas
 * @details QwtPolarPicker is a QwtPicker tailored for selections on
 *          a polar plot canvas.
 */
class QWT_EXPORT QwtPolarPicker : public QwtPicker
{
	Q_OBJECT

public:
	/// Constructor
	explicit QwtPolarPicker(QwtPolarCanvas*);
	/// Destructor
	~QwtPolarPicker() override;

	/// Constructor with rubber band and tracker mode
	explicit QwtPolarPicker(RubberBand rubberBand, DisplayMode trackerMode, QwtPolarCanvas*);

	/// Get the plot
	QwtPolarPlot* plot();
	/// Get the plot (const version)
	const QwtPolarPlot* plot() const;

	/// Get the canvas
	QwtPolarCanvas* canvas();
	/// Get the canvas (const version)
	const QwtPolarCanvas* canvas() const;

	/// Get the pick rectangle
	virtual QRect pickRect() const;

Q_SIGNALS:

	/**
	 * @brief A signal emitted in case of selectionFlags() & PointSelection
	 * @param pos Selected point
	 */
	void selected(const QwtPointPolar& pos);

	/**
	 * @brief A signal emitting the selected points, at the end of a selection
	 * @param points Selected points
	 */
	void selected(const QVector< QwtPointPolar >& points);

	/**
	 * @brief A signal emitted when a point has been appended to the selection
	 * @param pos Position of the appended point
	 * @sa append(), moved()
	 */
	void appended(const QwtPointPolar& pos);

	/**
	 * @brief A signal emitted whenever the last appended point of the selection has been moved
	 * @param pos Position of the moved last point of the selection
	 * @sa move(), appended()
	 */
	void moved(const QwtPointPolar& pos);

protected:
	/// Inverse transform a point
	QwtPointPolar invTransform(const QPoint&) const;

	/// Get the tracker text
	virtual QwtText trackerText(const QPoint&) const override;
	/// Get the tracker text for a polar point
	virtual QwtText trackerTextPolar(const QwtPointPolar&) const;

	/// Move the selection
	virtual void move(const QPoint&) override;
	/// Append a point to the selection
	virtual void append(const QPoint&) override;
	/// End the selection
	virtual bool end(bool ok = true) override;

private:
	virtual QPainterPath pickArea() const override;

	QWT_DECLARE_PRIVATE(QwtPolarPicker)
};

#endif

/*** End of inlined file: qwt_polar_picker.h ***/


/*** Start of inlined file: qwt_polar_spectrogram.h ***/
#ifndef QWT_POLAR_SPECTROGRAM_H
#define QWT_POLAR_SPECTROGRAM_H


#include <qimage.h>

class QwtRasterData;
class QwtColorMap;

/**
 * @brief An item, which displays a spectrogram
 * @details A spectrogram displays 3-dimensional data, where the 3rd dimension
 *          ( the intensity ) is displayed using colors. The colors are calculated
 *          from the values using a color map.
 *
 * @sa QwtRasterData, QwtColorMap
 */
class QWT_EXPORT QwtPolarSpectrogram : public QwtPolarItem
{
public:
	/**
	 * @brief Attributes to modify the drawing algorithm
	 * @details The default setting disables ApproximatedAtan
	 * @sa setPaintAttribute(), testPaintAttribute()
	 */
	enum PaintAttribute
	{
		/**
		 * Use qwtFastAtan2 instead of atan2 for translating
		 * widget into polar coordinates.
		 */
		ApproximatedAtan = 0x01
	};

	Q_DECLARE_FLAGS(PaintAttributes, PaintAttribute)

	/// Constructor
	explicit QwtPolarSpectrogram();
	/// Destructor
	~QwtPolarSpectrogram() override;

	/// Set the data
	void setData(QwtRasterData* data);
	/// Get the data
	const QwtRasterData* data() const;

	/// Set the color map
	void setColorMap(QwtColorMap*);
	/// Get the color map
	const QwtColorMap* colorMap() const;

	/// Set a paint attribute
	void setPaintAttribute(PaintAttribute, bool on = true);
	/// Test a paint attribute
	bool testPaintAttribute(PaintAttribute) const;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Draw the spectrogram
	virtual void draw(QPainter* painter,
					  const QwtScaleMap& azimuthMap,
					  const QwtScaleMap& radialMap,
					  const QPointF& pole,
					  double radius,
					  const QRectF& canvasRect) const override;

	/// Get the bounding interval for a scale
	virtual QwtInterval boundingInterval(int scaleId) const override;

protected:
	/// Render an image
	virtual QImage
	renderImage(const QwtScaleMap& azimuthMap, const QwtScaleMap& radialMap, const QPointF& pole, const QRect& rect) const;

	/// Render a tile
	virtual void renderTile(const QwtScaleMap& azimuthMap,
							const QwtScaleMap& radialMap,
							const QPointF& pole,
							const QPoint& imagePos,
							const QRect& tile,
							QImage* image) const;

private:
	class TileInfo;
	void renderTileInfo(const QwtScaleMap&, const QwtScaleMap&, const QPointF& pole, TileInfo*) const;

	QWT_DECLARE_PRIVATE(QwtPolarSpectrogram)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarSpectrogram::PaintAttributes)

#endif

/*** End of inlined file: qwt_polar_spectrogram.h ***/

// plot widget

/*** Start of inlined file: qwt_plot.h ***/
#ifndef QWT_PLOT_H
#define QWT_PLOT_H


#include <qframe.h>

class QwtPlotLayout;
class QwtAbstractLegend;
class QwtScaleWidget;
class QwtScaleEngine;
class QwtScaleDiv;
class QwtScaleMap;
class QwtScaleDraw;
class QwtTextLabel;
class QwtInterval;
class QwtText;
class QwtPlotScaleEventDispatcher;
class QwtColorCycle;

template< typename T >
class QList;

// 6.1 compatibility definitions
#define QWT_AXIS_COMPAT 1

/**
 * @brief A 2-D plotting widget
 * @details QwtPlot is a widget for plotting two-dimensional graphs.
 *          An unlimited number of plot items can be displayed on
 *          its canvas. Plot items might be curves (QwtPlotCurve), markers
 *          (QwtPlotMarker), the grid (QwtPlotGrid), or anything else derived
 *          from QwtPlotItem.
 *          A plot can have up to four axes, with each plot item attached to an x- and
 *          a y axis. The scales at the axes can be explicitly set (QwtScaleDiv), or
 *          are calculated from the plot items, using algorithms (QwtScaleEngine) which
 *          can be configured separately for each axis.
 *
 *          The simpleplot example is a good starting point to see how to set up a
 *          plot widget.
 *
 * @image html plot.png
 *
 * @par Example
 *  The following example shows (schematically) the most simple
 *  way to use QwtPlot. By default, only the left and bottom axes are
 *  visible and their scales are computed automatically.
 *  @code
 * #include <qwt_plot.h>
 * #include <qwt_plot_curve.h>
 *
 *      QwtPlot *myPlot = new QwtPlot( "Two Curves", parent );
 *
 *      // add curves
 *      QwtPlotCurve *curve1 = new QwtPlotCurve( "Curve 1" );
 *      QwtPlotCurve *curve2 = new QwtPlotCurve( "Curve 2" );
 *
 *      // connect or copy the data to the curves
 *      curve1->setData( ... );
 *      curve2->setData( ... );
 *
 *      curve1->attach( myPlot );
 *      curve2->attach( myPlot );
 *
 *      // finally, refresh the plot
 *      myPlot->replot();
 *  @endcode
 */

class QWT_EXPORT QwtPlot : public QFrame, public QwtPlotDict
{
	Q_OBJECT

	Q_PROPERTY(QBrush canvasBackground READ canvasBackground WRITE setCanvasBackground)

	Q_PROPERTY(bool autoReplot READ autoReplot WRITE setAutoReplot)

	QWT_DECLARE_PRIVATE(QwtPlot)

	friend class QwtFigure;

public:
	/**
	 * @brief Position of the legend, relative to the canvas
	 * @sa insertLegend()
	 */
	enum LegendPosition
	{
		///< The legend will be left from the QwtAxis::YLeft axis
		LeftLegend,

		///< The legend will be right from the QwtAxis::YRight axis
		RightLegend,

		///< The legend will be below the footer
		BottomLegend,

		///< The legend will be above the title
		TopLegend
	};

	/**
	 * @brief Tick direction enum
	 * @details Controls whether ticks are drawn inside or outside the canvas.
	 *          When ticks are inside, they are drawn from the canvas edge toward
	 *          the interior, while the backbone and labels remain outside.
	 */
	enum TickDirection
	{
		///< Ticks are drawn outside the canvas (default behavior)
		TickOutside = 0,

		///< Ticks are drawn inside the canvas
		TickInside = 1
	};

	// Constructor
	explicit QwtPlot(QWidget* = nullptr);
	// Constructor with title
	explicit QwtPlot(const QwtText& title, QWidget* = nullptr);

	// Destructor
	~QwtPlot() override;

	// Set auto replot
	void setAutoReplot(bool = true);
	// Check if auto replot is enabled
	bool autoReplot() const;

	// plot id
	// Get plot id
	QString plotId() const;
	// Set plot id
	void setPlotId(const QString& id);
	// Layout

	// Set plot layout
	void setPlotLayout(QwtPlotLayout*);

	// Get plot layout
	QwtPlotLayout* plotLayout();
	// Get plot layout (const)
	const QwtPlotLayout* plotLayout() const;

	// Title

	// Set title from string
	void setTitle(const QString&);
	// Set title from QwtText
	void setTitle(const QwtText&);
	// Get title
	QwtText title() const;
	// Check whether the title is visible
	bool isTitleVisible() const;
	// Show or hide the title
	void setTitleVisible(bool on);

	// Get title label
	QwtTextLabel* titleLabel();
	// Get title label (const)
	const QwtTextLabel* titleLabel() const;

	// Footer

	// Set footer from string
	void setFooter(const QString&);
	// Set footer from QwtText
	void setFooter(const QwtText&);
	// Get footer
	QwtText footer() const;

	// Get footer label
	QwtTextLabel* footerLabel();
	// Get footer label (const)
	const QwtTextLabel* footerLabel() const;

	// Canvas

	// Set canvas
	void setCanvas(QWidget*);

	// Get canvas
	QWidget* canvas();
	// Get canvas (const)
	const QWidget* canvas() const;

	// Set canvas background
	void setCanvasBackground(const QBrush&);
	// Get canvas background
	QBrush canvasBackground() const;

	// Color cycle

	// Set color cycle for automatic item coloring
	void setColorCycle(const QwtColorCycle&);
	// Get the current color cycle
	QwtColorCycle colorCycle() const;
	// Get the next auto-assigned color for a plot item type
	QColor nextColorForItem(int rtti);

	// Get canvas map for axis
	virtual QwtScaleMap canvasMap(QwtAxisId) const;

	// Inverse transform from pixel position to value
	double invTransform(QwtAxisId, double pos) const;
	// Transform from value to pixel position
	double transform(QwtAxisId, double value) const;

	// Axes

	// Check if axis is valid
	bool isAxisValid(QwtAxisId) const;

	// Set axis visible
	void setAxisVisible(QwtAxisId, bool on = true);
	// Check if axis is visible
	bool isAxisVisible(QwtAxisId) const;

	// Axes data

	// Get axis scale engine
	QwtScaleEngine* axisScaleEngine(QwtAxisId);
	// Get axis scale engine (const)
	const QwtScaleEngine* axisScaleEngine(QwtAxisId) const;
	// Set axis scale engine
	void setAxisScaleEngine(QwtAxisId, QwtScaleEngine*);

	// Set axis auto scale
	void setAxisAutoScale(QwtAxisId, bool on = true);
	// Check if axis auto scale is enabled
	bool axisAutoScale(QwtAxisId) const;

	// Set axis font
	void setAxisFont(QwtAxisId, const QFont&);
	// Get axis font
	QFont axisFont(QwtAxisId) const;

	// Set axis scale
	void setAxisScale(QwtAxisId, double min, double max, double stepSize = 0);
	// Set axis scale division
	void setAxisScaleDiv(QwtAxisId, const QwtScaleDiv&);
	// Set axis scale draw
	void setAxisScaleDraw(QwtAxisId, QwtScaleDraw*);

	// Get axis step size
	double axisStepSize(QwtAxisId) const;
	// Get axis interval
	QwtInterval axisInterval(QwtAxisId) const;
	// Get axis scale division
	const QwtScaleDiv& axisScaleDiv(QwtAxisId) const;

	// Get axis scale draw (const)
	const QwtScaleDraw* axisScaleDraw(QwtAxisId) const;
	// Get axis scale draw
	QwtScaleDraw* axisScaleDraw(QwtAxisId);

	// Get axis widget (const)
	const QwtScaleWidget* axisWidget(QwtAxisId) const;
	// Get axis widget
	QwtScaleWidget* axisWidget(QwtAxisId);

	// Return the currently visible X/Y axis,XBottom/YLeft first
	// Get visible X axis id
	QwtAxisId visibleXAxisId() const;
	// Get visible Y axis id
	QwtAxisId visibleYAxisId() const;

	// Set axis label alignment
	void setAxisLabelAlignment(QwtAxisId, Qt::Alignment);
	// Set axis label rotation
	void setAxisLabelRotation(QwtAxisId, double rotation);

	// Set axis title from string
	void setAxisTitle(QwtAxisId, const QString&);
	// Set axis title from QwtText
	void setAxisTitle(QwtAxisId, const QwtText&);
	// Get axis title
	QwtText axisTitle(QwtAxisId) const;

	// Set axis title position along the backbone
	void setAxisTitlePosition(QwtAxisId, QwtScaleWidget::TitlePosition);
	// Get axis title position along the backbone
	QwtScaleWidget::TitlePosition axisTitlePosition(QwtAxisId) const;
	// Set axis title placement (inside the scale widget or outside as caption below/above it)
	void setAxisTitlePlacement(QwtAxisId, QwtScaleWidget::TitlePlacement);
	// Get axis title placement
	QwtScaleWidget::TitlePlacement axisTitlePlacement(QwtAxisId) const;
	// Set axis title text alignment (horizontal alignment within the title box)
	void setAxisTitleAlignment(QwtAxisId, Qt::Alignment);
	// Get axis title text alignment
	Qt::Alignment axisTitleAlignment(QwtAxisId) const;

	// Set axis max minor ticks
	void setAxisMaxMinor(QwtAxisId, int maxMinor);
	// Get axis max minor ticks
	int axisMaxMinor(QwtAxisId) const;

	// Set axis max major ticks
	void setAxisMaxMajor(QwtAxisId, int maxMajor);
	// Get axis max major ticks
	int axisMaxMajor(QwtAxisId) const;

	// Tick Direction - NEW

	// Set tick direction for an axis
	void setAxisTickDirection(QwtAxisId axisId, TickDirection direction);

	// Get tick direction for an axis
	TickDirection axisTickDirection(QwtAxisId axisId) const;

	// Legend

	// Insert legend
	void insertLegend(QwtAbstractLegend*, LegendPosition = QwtPlot::RightLegend, double ratio = -1.0);

	// Get legend
	QwtAbstractLegend* legend();
	// Get legend (const)
	const QwtAbstractLegend* legend() const;

	// Update legend
	void updateLegend();
	// Update legend for specific item
	void updateLegend(const QwtPlotItem*);

	// Misc

	// Get size hint
	virtual QSize sizeHint() const override;
	// Get minimum size hint
	virtual QSize minimumSizeHint() const override;

	// Update layout
	virtual void updateLayout();
	// Draw canvas
	virtual void drawCanvas(QPainter*);

	// Update axes
	void updateAxes();
	// Update canvas margins
	void updateCanvasMargins();

	// Get canvas margins hint
	virtual void getCanvasMarginsHint(const QwtScaleMap maps[],
									  const QRectF& canvasRect,
									  double& left,
									  double& top,
									  double& right,
									  double& bottom) const;

	// Handle events
	virtual bool event(QEvent*) override;
	// Event filter
	virtual bool eventFilter(QObject*, QEvent*) override;

	// Draw items
	virtual void drawItems(QPainter*, const QRectF&, const QwtScaleMap maps[ QwtAxis::AxisPositions ]) const;

	// Convert item to info
	virtual QVariant itemToInfo(QwtPlotItem*) const;
	// Convert info to item
	virtual QwtPlotItem* infoToItem(const QVariant&) const;

	// add since v7.1.0

	// Create a parasite plot based on this axis as host
	QwtPlot* createParasitePlot(QwtAxis::Position enableAxis);

	// Set which axes of the host the parasite shares, only valid for parasite plots
	void setParasiteShareAxis(QwtAxisId axisId, bool isShare = true);

	// Get which axes of the host the parasite shares, only valid for parasite plots
	bool isParasiteShareAxis(QwtAxisId axisId) const;
	// Remove a parasite plot from this host plot
	void removeParasitePlot(QwtPlot* parasite);

	// Get all parasite plots associated with this host plot
	QList< QwtPlot* > parasitePlots() const;
	// Return all plots, including host plot, ascending order by default
	QList< QwtPlot* > plotList(bool descending = false) const;
	// Get the nth parasite plot
	QwtPlot* parasitePlotAt(int index) const;

	// Get parasite plot index (level), higher level means closer to plot boundary
	int parasitePlotIndex(QwtPlot* parasite) const;

	// Get the host plot for this parasite plot
	QwtPlot* hostPlot() const;

	// Check if this plot is a parasite plot
	bool isParasitePlot() const;
	// Check if this plot is the top parasite plot
	bool isTopParasitePlot() const;

	// Check if this plot is a host plot
	bool isHostPlot() const;

	// Set background color
	void setBackgroundColor(const QColor& c);
	// Get background color
	QColor backgroundColor() const;

	// Synchronize the axis ranges of the corresponding plot
	void syncAxis(QwtAxisId axis, const QwtPlot* plot);
	// Rescale the axes to encompass the full range of all data items
	void rescaleAxes(bool onlyVisibleItems = true,
					 double marginPercent  = 0.05,
					 QwtAxisId xAxis       = QwtPlot::xBottom,
					 QwtAxisId yAxis       = QwtPlot::yLeft);

	// Set the specified axis to logarithmic scale
	void setAxisToLogScale(QwtAxisId axisId);

	// Set the specified axis to date-time scale
	void setAxisToDateTime(QwtAxisId axisId, Qt::TimeSpec timeSpec = Qt::LocalTime);

	// Restore the specified axis to linear scale
	void setAxisToLinearScale(QwtAxisId axisId);

	// Align parasite plot to host plot
	void alignToHost();

	// Get the number of parasite plots
	int parasitePlotCount() const;

	// Update axis edge margin
	void updateAxisEdgeMargin(QwtAxisId axisId);
	// Update all axis edge margins
	void updateAllAxisEdgeMargin();
	// Align borderDist across host and all parasite layers for the given axis
	void alignAxisBorderDist(QwtAxisId axisId);
	// Align borderDist for all axis positions
	void alignAllAxisBorderDist();
	// Update items to fit scale division range
	void updateItemsToScaleDiv();
	// Enable/disable scale built-in actions
	void setEnableScaleBuildinActions(bool on);
	// Check if scale built-in actions are enabled
	bool isEnableScaleBuildinActions() const;
	// Set scale event dispatcher
	void setupScaleEventDispatcher(QwtPlotScaleEventDispatcher* dispatcher);
	// Save current auto replot state
	void saveAutoReplotState();
	// Restore auto replot state
	void restoreAutoReplotState();
	// Pan axis by canvas pixels
	void panAxis(QwtAxisId axisId, int deltaPixels);
	// Pan canvas
	void panCanvas(const QPoint& offset);
	// Zoom axis
	void zoomAxis(QwtAxisId axisId, double factor, const QPoint& centerPosPixels);
#if QWT_AXIS_COMPAT
	enum Axis
	{
		yLeft   = QwtAxis::YLeft,
		yRight  = QwtAxis::YRight,
		xBottom = QwtAxis::XBottom,
		xTop    = QwtAxis::XTop,

		axisCnt = QwtAxis::AxisPositions
	};

	void enableAxis(int axisId, bool on = true)
	{
		setAxisVisible(axisId, on);
	}

	bool axisEnabled(int axisId) const
	{
		return isAxisVisible(axisId);
	}
#endif

Q_SIGNALS:
	/**
	 * @brief A signal indicating that an item has been attached/detached
	 * @param plotItem Plot item
	 * @param on Attached/Detached
	 */
	void itemAttached(QwtPlotItem* plotItem, bool on);

	/**
	 * @brief A signal with the attributes how to update
	 * the legend entries for a plot item.
	 * @param itemInfo Info about a plot item, built from itemToInfo()
	 * @param data Attributes of the entries (usually <= 1) for
	 *            the plot item.
	 * @sa itemToInfo(), infoToItem(), QwtAbstractLegend::updateLegend()
	 */
	void legendDataChanged(const QVariant& itemInfo, const QList< QwtLegendData >& data);

	/**
	 * @brief Identify the relationship between the parasitic plot and its host plot
	 * @param parasitePlot Parasite plot
	 * @param on When a parasitic plot is added, on = true. When the parasitic plot is removed, on = false.
	 * @note This signal is emitted only by the host plot.
	 */
	void parasitePlotAttached(QwtPlot* parasitePlot, bool on);
public Q_SLOTS:
	// Replot the plot
	virtual void replot();
	// Auto refresh
	void autoRefresh();
	// Replot all plots, including parasite or host plots
	virtual void replotAll();
	// Auto refresh all plots
	void autoRefreshAll();

protected:
	// Handle resize event
	virtual void resizeEvent(QResizeEvent*) override;
	// Add a parasite plot to this host plot
	void addParasitePlot(QwtPlot* parasite);
	// Initialize parasite axes basic attributes
	void initParasiteAxes(QwtPlot* parasitePlot) const;
	// Implementation of updateLayout
	void doLayout();

	// NEW: Draw inside ticks for axes with TickInside direction
	void drawInsideTicks(QPainter*, const QRectF& canvasRect, const QwtScaleMap maps[ QwtAxis::AxisPositions ]) const;

private Q_SLOTS:
	// Update legend items
	void updateLegendItems(const QVariant& itemInfo, const QList< QwtLegendData >& legendData);
	// Handle yLeft scale range update request
	void yLeftRequestScaleRangeUpdate(double min, double max);
	// Handle yRight scale range update request
	void yRightRequestScaleRangeUpdate(double min, double max);
	// Handle xBottom scale range update request
	void xBottomRequestScaleRangeUpdate(double min, double max);
	// Handle xTop scale range update request
	void xTopRequestScaleRangeUpdate(double min, double max);

private:
	friend class QwtPlotItem;
	friend class QwtScaleWidget;
	friend class QwtLegend;

	// True while doLayout() is executing on this plot
	bool isInLayout() const;

	// Attach/detach item
	void attachItem(QwtPlotItem*, bool);

	// Initialize axes data
	void initAxesData();
	// Delete axes data
	void deleteAxesData();

	// Initialize plot
	void initPlot(const QwtText& title);
	// Top parasite plot triggers host to update all axis margins
	void topParasiteTriggerHostUpdateAxisMargins();

	class ScaleData;
	ScaleData* m_scaleData;
};

#endif

/*** End of inlined file: qwt_plot.h ***/



/*** Start of inlined file: qwt_plot_layout_engine.h ***/
#ifndef QWTPLOTLAYOUTENGINE_H
#define QWTPLOTLAYOUTENGINE_H
#include <QRectF>
#include <QSize>
#include <QFont>
class QWidget;
// qwt

class QwtAbstractLegend;
class QwtTextLabel;
class QwtScaleWidget;
/**
 * @brief Layout engine for QwtPlot components
 * @details Originally a private class in QwtPlotLayout, previously written as class LayoutEngine in
 * qwt_plot_layout.cpp. It was extracted as a public class because other layouts need to use it.
 */
class QWT_EXPORT QwtPlotLayoutEngine
{
public:
	/**
	 * @brief Structure holding dimension values for layout calculation
	 * @details Contains width/height values for title, footer, and all four axes.
	 */
	struct Dimensions
	{
		// Constructor
		Dimensions();

		// Get the dimension for a specific axis
		int dimAxis(QwtAxisId axisId) const;

		// Set the dimension for a specific axis
		void setDimAxis(QwtAxisId axisId, int dim);

		// Get the dimension for an axis position (YLeft, YRight, XTop, XBottom)
		// Includes the extra caption band reserved for outside axis titles
		int dimAxes(int axisPos) const;

		// Get the extra caption band pixels reserved beyond the scale dimension
		// of an axis position for outside axis titles (QwtScaleWidget::TitleOutside).
		// The extra of the XBottom band also covers captions of the Y axes,
		// which are painted below their scale widgets.
		int captionExtra(int axisPos) const;

		// Set the extra caption band pixels for an axis position
		void setCaptionExtra(int axisPos, int extra);

		// Get the total width of left and right Y axes
		int dimYAxes() const;

		// Get the total height of top and bottom X axes
		int dimXAxes() const;

		// Center a label rectangle within available space after accounting for Y axes
		QRectF centered(const QRectF& rect, const QRectF& labelRect) const;

		// Calculate inner rectangle after reserving space for all axes
		QRectF innerRect(const QRectF& rect) const;

		int dimTitle;
		int dimFooter;

	private:
		int m_dimAxes[ QwtAxis::AxisPositions ];
		int m_captionExtra[ QwtAxis::AxisPositions ];
	};

	/**
	 * @brief Data structure for layout calculation
	 * @details Contains cached data extracted from plot components for efficient layout calculation.
	 */
	class LayoutData
	{
	public:
		/**
		 * @brief Data for legend layout calculation
		 * @details Contains frame width, scroll extents, and size hint for the legend.
		 */
		struct LegendData
		{
			// Initialize legend data from a QwtAbstractLegend
			void init(const QwtAbstractLegend* legend);

			// Calculate optimal legend size for the given rectangle
			QSize legendHint(const QwtAbstractLegend* legend, const QRectF& rect) const;

			int frameWidth;
			int hScrollExtent;
			int vScrollExtent;
			QSize hint;
		};

		/**
		 * @brief Data for title/footer label layout calculation
		 * @details Contains text and frame width for a label widget.
		 */
		struct LabelData
		{
			// Initialize label data from a QwtTextLabel
			void init(const QwtTextLabel* label);

			QwtText text;
			int frameWidth;
		};

		/**
		 * @brief Data for axis scale widget layout calculation
		 * @details Contains visibility, font, border distances, and tick offset for an axis.
		 */
		struct ScaleData
		{
			// Initialize scale data from a QwtScaleWidget
			void init(const QwtScaleWidget* axisWidget);

			// Reset scale data to default values
			void reset();

			bool isVisible;
			const QwtScaleWidget* scaleWidget;
			QFont scaleFont;
			int start;
			int end;
			int baseLineOffset;
			double tickOffset;
			int dimWithoutTitle;
			int edgeMargin;
		};

		/**
		 * @brief Data for canvas layout calculation
		 * @details Contains content margins for the canvas widget.
		 */
		struct CanvasData
		{
			// Initialize canvas data from a QWidget
			void init(const QWidget* canvas);

			int contentsMargins[ QwtAxis::AxisPositions ];
		};

		/**
		 * @brief Label type enumeration
		 * @details Identifies title or footer labels in the layout.
		 */
		enum Label
		{
			Title,   //!< Title label
			Footer,  //!< Footer label

			NumLabels  //!< Number of label types
		};

		// Construct LayoutData from a QwtPlot
		LayoutData(const QwtPlot* plot);

		// Check if left and right Y axes have the same visibility state
		bool hasSymmetricYAxes() const;

		// Get mutable scale data for a specific axis
		ScaleData& axisData(QwtAxisId axisId);

		// Get const scale data for a specific axis
		const ScaleData& axisData(QwtAxisId axisId) const;

		// Get tick offset for a specific axis position
		double tickOffset(int axisPos) const;

		LegendData legendData;
		LabelData labelData[ NumLabels ];
		CanvasData canvasData;

		// Outside title caption heights (QwtScaleWidget::TitleOutside) demanded by
		// the parasite plots sharing the bands of this plot, per axis position.
		// 0 means no caption demand. For a host plot these demands are aggregated
		// from all parasite plots in the constructor; parasite captions are painted
		// into the same band as the host captions.
		int parasiteCaptionHeight[ QwtAxis::AxisPositions ];

	private:
		ScaleData m_scaleData[ QwtAxis::AxisPositions ];
	};

public:
	// Constructor
	QwtPlotLayoutEngine();

	// Calculate and return the legend rectangle within the available space
	QRectF layoutLegend(int plotLayoutOptions,
						const LayoutData::LegendData& legendData,
						const QRectF& rect,
						const QSize& legendHint) const;

	// Align the legend rectangle relative to the canvas
	QRectF alignLegend(const QSize& legendHint, const QRectF& canvasRect, const QRectF& legendRect) const;

	// Align scale rectangles with the canvas, adjusting positions for proper layout
	void alignScales(int plotLayoutOptions,
					 const LayoutData& layoutData,
					 QRectF& canvasRect,
					 QRectF scaleRect[ QwtAxis::AxisPositions ]) const;

	// Align scale rectangles to canvas boundaries
	void alignScalesToCanvas(int plotLayoutOptions,
							 const LayoutData& layoutData,
							 const QRectF& canvasRect,
							 QRectF scaleRect[ QwtAxis::AxisPositions ]) const;

	// Calculate layout dimensions for title, footer, and all axes
	Dimensions layoutDimensions(int plotLayoutOptions, const LayoutData& layoutData, const QRectF& rect) const;

	// Set the spacing between plot components
	void setSpacing(unsigned int spacing);

	// Get the spacing between plot components
	unsigned int spacing() const;

	// Set whether the canvas should align to the scale at a given axis position
	void setAlignCanvas(int axisPos, bool on);

	// Check if the canvas is aligned to the scale at a given axis position
	bool alignCanvas(int axisPos) const;

	// Enable/disable fixed canvas size for an axis direction.
	// YLeft/YRight fix the canvas width; XBottom/XTop fix the canvas height.
	// When enabled, the canvas dimension is captured on the next layout and
	// held stable against axis label growth; overflowing labels are clipped.
	void setFixedCanvas(int axisPos, bool on);

	// Check if fixed canvas size is enabled for a given axis position
	bool isFixedCanvas(int axisPos) const;

	// Set a manual fixed canvas size, overriding the auto-captured value.
	// A component < 0 means "use auto-capture" for that direction.
	void setFixedCanvasSize(const QSize& size);

	// Get the manual fixed canvas size (-1 component = auto-capture)
	QSize fixedCanvasSize() const;

	// True if canvas width is fixed (any Y axis fixed or manual width set)
	bool isFixedCanvasWidth() const;

	// True if canvas height is fixed (any X axis fixed or manual height set)
	bool isFixedCanvasHeight() const;

	// Set the margin between canvas and scale at a given axis position
	void setCanvasMargin(int axisPos, int margin);

	// Get the margin between canvas and scale at a given axis position
	int canvasMargin(int axisPos) const;

	// Set the legend position
	void setLegendPos(QwtPlot::LegendPosition pos);

	// Get the legend position
	QwtPlot::LegendPosition legendPos() const;

	// Set the legend ratio for size calculation
	void setLegendRatio(double ratio);

	// Get the legend ratio for size calculation
	double legendRatio() const;

private:
	/**
	 * @brief Get height for width
	 */
	int heightForWidth(LayoutData::Label labelType,
					   const LayoutData& layoutData,
					   int plotLayoutOptions,
					   double width,
					   int axesWidth) const;

	QwtPlot::LegendPosition m_legendPos;
	double m_legendRatio;

	unsigned int m_canvasMargin[ QwtAxis::AxisPositions ] = { 0, 0, 0, 0 };
	bool m_alignCanvas[ QwtAxis::AxisPositions ];

	bool m_fixedCanvas[ QwtAxis::AxisPositions ] = { false, false, false, false };
	QSize m_fixedCanvasSize { -1, -1 };

	unsigned int m_spacing;
};

#endif  // QWTPLOTLAYOUTENGINE_H

/*** End of inlined file: qwt_plot_layout_engine.h ***/


/*** Start of inlined file: qwt_plot_layout.h ***/
#ifndef QWT_PLOT_LAYOUT_H
#define QWT_PLOT_LAYOUT_H


#include <QSize>
class QwtPlotLayoutEngine;

/**
 * @brief Layout engine for QwtPlot
 * @details It is used by the QwtPlot widget to organize its internal widgets
 *          or by QwtPlot::print() to render its content to a QPaintDevice like
 *          a QPrinter, QPixmap/QImage or QSvgRenderer.
 * @sa QwtPlot::setPlotLayout()
 */
class QWT_EXPORT QwtPlotLayout
{
public:
	/**
	 * @brief Options to configure the plot layout engine
	 * @sa activate(), QwtPlotRenderer
	 */
	enum Option
	{
		/**
		 * @brief Unused
		 */
		AlignScales = 0x01,

		/**
		 * @brief Ignore the dimension of the scrollbars.
		 * @details There are no scrollbars when the plot is not rendered to widgets.
		 */
		IgnoreScrollbars = 0x02,

		/**
		 * @brief Ignore all frames
		 */
		IgnoreFrames = 0x04,

		/**
		 * @brief Ignore the legend
		 */
		IgnoreLegend = 0x08,

		/**
		 * @brief Ignore the title
		 */
		IgnoreTitle = 0x10,

		/**
		 * @brief Ignore the footer
		 */
		IgnoreFooter = 0x20
	};

	Q_DECLARE_FLAGS(Options, Option)

	explicit QwtPlotLayout();
	virtual ~QwtPlotLayout();

	void setCanvasMargin(int margin, int axis = -1);
	int canvasMargin(int axisId) const;

	void setAlignCanvasToScales(bool);
	void setAlignCanvasToScale(int axisId, bool);
	bool alignCanvasToScale(int axisId) const;

	// Enable fixed canvas size for an axis direction (auto-lock the current
	// dimension on the next layout). YLeft/YRight fix width; XBottom/XTop fix height.
	void setFixedCanvasSize(int axisPos, bool on);
	// Check if fixed canvas size is enabled for a given axis position
	bool isFixedCanvasSize(int axisPos) const;

	// Set a manual fixed canvas size, overriding the auto-captured value.
	// A component < 0 means "use auto-capture" for that direction.
	void setFixedCanvasSize(const QSize& size);
	// Get the manual fixed canvas size (-1 component = auto-capture)
	QSize fixedCanvasSize() const;

	// Clear all locked canvas sizes (captured offsets and manual override),
	// re-capturing from the current layout on the next activate(). Does not
	// change the enabled state of each axis direction.
	void resetFixedCanvasSize();

	// Minimum distance the canvas keeps from the plot contents rect on one side.
	// The natural layout stays authoritative: an inset that is smaller than the
	// space the content asks for on that side has no effect. QwtFigure uses it
	// to align the plot areas of several sub plots.
	void setMinCanvasInset(int axisPos, qreal inset);
	// Get the minimum canvas inset of one side (see setMinCanvasInset)
	qreal minCanvasInset(int axisPos) const;
	// Reset all minimum canvas insets to 0
	void resetMinCanvasInsets();

	// Canvas rectangle the current content asks for, before the fixed canvas
	// pinning and the minimum canvas insets are applied. The sub plot alignment
	// of QwtFigure measures the plot areas with it.
	QRectF naturalCanvasRect() const;

	void setSpacing(int);
	int spacing() const;

	void setLegendPosition(QwtPlot::LegendPosition pos, double ratio);
	void setLegendPosition(QwtPlot::LegendPosition pos);
	QwtPlot::LegendPosition legendPosition() const;

	void setLegendRatio(double ratio);
	double legendRatio() const;

	virtual QSize minimumSizeHint(const QwtPlot*) const;
	virtual void activate(const QwtPlot* plot, const QRectF& plotRect, Options options = Options());
	virtual void invalidate();

	QRectF titleRect() const;
	QRectF footerRect() const;
	QRectF legendRect() const;
	QRectF scaleRect(QwtAxisId) const;

	// Geometry of the caption strip for an outside axis title
	// (QwtScaleWidget::TitleOutside). The strip is adjacent to the scale rect:
	// below it for YLeft/YRight/XBottom, above it for XTop. Empty if the axis
	// has no outside title. Caption strips of all parasite layers are placed
	// within the bands reserved by the host plot layout.
	QRectF scaleCaptionRect(QwtAxisId) const;

	QRectF canvasRect() const;

protected:
	void setTitleRect(const QRectF&);
	void setFooterRect(const QRectF&);
	void setLegendRect(const QRectF&);
	void setScaleRect(QwtAxisId, const QRectF&);

	// Set the geometry of the caption strip for an outside axis title
	void setScaleCaptionRect(QwtAxisId, const QRectF&);

	// Recompute all caption rects from the current scale rects and the
	// title state of the scale widgets. Called at the end of doActivate().
	// Derived layouts that replace scale rects after doActivate() (like
	// QwtParasitePlotLayout copying the host rects) must call it again.
	void updateScaleCaptionRects(const QwtPlot* plot);

	void setCanvasRect(const QRectF&);
	QwtPlotLayoutEngine* layoutEngine();
	void doActivate(const QwtPlot* plot, const QRectF& plotRect, Options options = Options());

private:
	QwtPlotLayout(const QwtPlotLayout&)            = delete;
	QwtPlotLayout& operator=(const QwtPlotLayout&) = delete;

	// Pin the canvas rect to its locked dimension(s) after the natural layout
	// (innerRect) has been computed. Captures the offsets on first use.
	void applyFixedCanvas(QRectF& canvasRect, const QRectF& rect);

	// Grow the canvas rect inward until every side keeps its minimum inset,
	// measured from the plot contents rect.
	void applyMinCanvasInsets(QRectF& canvasRect, const QRectF& plotRect);

	QWT_DECLARE_PRIVATE(QwtPlotLayout)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPlotLayout::Options)

#endif

/*** End of inlined file: qwt_plot_layout.h ***/


/*** Start of inlined file: qwt_parasite_plot_layout.h ***/
#ifndef QWTPARASITEPLOTLAYOUT_H
#define QWTPARASITEPLOTLAYOUT_H

/**
 * @brief Layout manager for parasite plots
 *
 * QwtParasitePlotLayout manages the layout of parasite plots that share
 * the same canvas area with their host plot. It copies layout attributes
 * from the host plot to ensure visual consistency.
 *
 * @sa QwtPlot::createParasitePlot()
 */
class QWT_EXPORT QwtParasitePlotLayout : public QwtPlotLayout
{
public:
	QwtParasitePlotLayout();
	~QwtParasitePlotLayout() override;
	virtual void activate(const QwtPlot* plot, const QRectF& plotRect, Options options = Options()) override;

	virtual QSize minimumSizeHint(const QwtPlot* plot) const override;
	/// Get the parasite axis scale rect without offset
	QRectF parasiteScaleRect(QwtAxisId aid) const;

private:
	QRectF mScaleRects[ QwtAxis::AxisPositions ];
};

#endif  // QWTPLOTPARASITELAYOUT_H

/*** End of inlined file: qwt_parasite_plot_layout.h ***/


/*** Start of inlined file: qwt_plot_scale_event_dispatcher.h ***/
#ifndef QWTPLOTSCALEEVENTDISPATCHER_H
#define QWTPLOTSCALEEVENTDISPATCHER_H
#include <QObject>

class QMouseEvent;
class QWheelEvent;
class QwtPlot;
class QwtScaleWidget;
/**
 * @brief Event filter for parasitic plots, handling axis interactions
 * @details Since parasitic plots are child windows of host plots, events from multiple parasitic
 *          plots' widgets cannot be passed to other parasitic plots' widgets.
 *          For example, with 2 parasitic plots, their axis areas overlap. The top-level parasitic
 *          plot's axis widget has the same size as the lower-level and host plot's axis widgets.
 *          Only the top-level parasitic axis widget receives events. Even if ignored, events only
 *          fall to the current parasitic plot window, not the next level's axis widget.
 *          This class is designed to solve this problem. Axis actions are executed here as event
 *          handlers rather than event propagators.
 *
 */
class QWT_EXPORT QwtPlotScaleEventDispatcher : public QObject
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtPlotScaleEventDispatcher)
public:
	/// Constructor
	explicit QwtPlotScaleEventDispatcher(QwtPlot* plot, QObject* par = nullptr);
	/// Destructor
	~QwtPlotScaleEventDispatcher() override;
	/// Check if enabled
	bool isEnable() const;
	/// Find axis ID corresponding to QwtScaleWidget
	static QwtAxisId findAxisIdByScaleWidget(const QwtPlot* plot, const QwtScaleWidget* scaleWidget);
public Q_SLOTS:
	/// Update cache
	void updateCache();
	/// Set enabled state
	void setEnable(bool on = true);

protected:
	virtual bool eventFilter(QObject* obj, QEvent* e) override;
	// Update data
	void rebuildCache();
	// Handle various mouse events
	virtual bool handleMousePress(QwtPlot* bindPlot, QMouseEvent* e);
	virtual bool handleMouseMove(QwtPlot* bindPlot, QMouseEvent* e);
	virtual bool handleMouseRelease(QwtPlot* bindPlot, QMouseEvent* e);
	virtual bool handleWheelEvent(QwtPlot* bindPlot, QWheelEvent* e);
	// Find the scale widget that should handle the event
	QwtScaleWidget* findTargetOnScale(const QPoint& pos);
};

#endif  // QWTPLOTSCALEEVENTDISPATCHER_H

/*** End of inlined file: qwt_plot_scale_event_dispatcher.h ***/


/*** Start of inlined file: qwt_plot_axis_wheel_interaction.h ***/
#ifndef QWT_PLOT_AXIS_WHEEL_INTERACTION_H
#define QWT_PLOT_AXIS_WHEEL_INTERACTION_H


#include <qobject.h>

class QWheelEvent;
class QEvent;
class QWidget;
class QwtPlot;
class QwtScaleWidget;

/**
 * @brief Configurable wheel interaction for a single plot axis
 *
 * @details QwtPlotAxisWheelInteraction installs an event filter on a
 *          QwtScaleWidget (the axis tick area) and provides two
 *          configurable wheel actions:
 *
 *          - <b>Zoom</b> (plain wheel by default): zooms the axis centered
 *            at the cursor position using QwtPlot::zoomAxis().
 *          - <b>Pan</b> (Ctrl+wheel by default): pans the axis by a fixed
 *            pixel amount per step using QwtPlot::panAxis().
 *
 *          Unlike the built-in QwtPlotScaleEventDispatcher (which hardcodes
 *          wheel=zoom and requires the axis to be clicked/selected first),
 *          this class:
 *          - Supports keyboard modifiers to switch between zoom and pan.
 *          - Works immediately without needing to select the axis first.
 *          - Is fully configurable (modifiers, factors, enable/disable).
 *          - Is designed for inheritance — override wheelZoom(),
 *            wheelPan(), or handleWheelEvent() to implement custom behavior.
 *
 *          When the modifier matches zoom or pan, the event is consumed
 *          (return true) so the dispatcher does not also process it.
 *          When the modifier matches neither, the event is passed through
 *          to the dispatcher for default handling.
 *
 *          Typical usage:
 *          @code
 *          // Plain wheel zooms XBottom at cursor; Ctrl+wheel pans it
 *          new QwtPlotAxisWheelInteraction(plot, QwtAxis::XBottom);
 *
 *          // Customize: Shift+wheel zooms YLeft, plain wheel pans
 *          auto* ix = new QwtPlotAxisWheelInteraction(plot, QwtAxis::YLeft);
 *          ix->setZoomModifiers(Qt::ShiftModifier);
 *          ix->setPanModifiers(Qt::NoModifier);
 *          @endcode
 *
 *          Inheritance example:
 *          @code
 *          class CenterZoom : public QwtPlotAxisWheelInteraction {
 *          public:
 *              using QwtPlotAxisWheelInteraction::QwtPlotAxisWheelInteraction;
 *          protected:
 *              void wheelZoom(double factor, const QPoint&) override {
 *                  // Zoom centered on axis midpoint instead of cursor
 *                  const QwtScaleMap m = plot()->canvasMap(axisId());
 *                  const int mid = static_cast<int>((m.p1() + m.p2()) / 2);
 *                  QwtPlotAxisWheelInteraction::wheelZoom(factor, QPoint(mid, 0));
 *              }
 *          };
 *          @endcode
 *
 * @sa QwtPlotScaleEventDispatcher, QwtPlot::zoomAxis(), QwtPlot::panAxis()
 */
class QWT_EXPORT QwtPlotAxisWheelInteraction : public QObject
{
	Q_OBJECT

public:
	// Construct from a plot and axis id
	explicit QwtPlotAxisWheelInteraction(QwtPlot* plot, QwtAxisId axisId);

	// Construct from a scale widget (auto-derives plot and axis id)
	explicit QwtPlotAxisWheelInteraction(QwtScaleWidget* scaleWidget);

	// Destructor
	~QwtPlotAxisWheelInteraction() override;

	// Enable or disable the interaction
	void setEnabled(bool on);
	// Return whether the interaction is enabled
	bool isEnabled() const;

	// ---- Zoom configuration (plain wheel by default) ----

	// Set keyboard modifiers for zoom mode (default: Qt::NoModifier)
	void setZoomModifiers(Qt::KeyboardModifiers modifiers);
	// Return the zoom modifiers
	Qt::KeyboardModifiers zoomModifiers() const;

	// Set the zoom factor per wheel step (default: 1.2; >1 zoom in, <1 zoom out)
	void setZoomFactor(double factor);
	// Return the zoom factor
	double zoomFactor() const;

	// ---- Pan configuration (Ctrl+wheel by default) ----

	// Set keyboard modifiers for pan mode (default: Qt::ControlModifier)
	void setPanModifiers(Qt::KeyboardModifiers modifiers);
	// Return the pan modifiers
	Qt::KeyboardModifiers panModifiers() const;

	// Set pixels to pan per wheel step (default: 30)
	void setPanFactor(int pixelsPerStep);
	// Return the pan factor in pixels
	int panFactor() const;

	// Return the observed scale widget
	QwtScaleWidget* scaleWidget();
	// Return the observed scale widget (const version)
	const QwtScaleWidget* scaleWidget() const;

	// Return the plot that owns the axis
	QwtPlot* plot();
	// Return the plot that owns the axis (const version)
	const QwtPlot* plot() const;

	// Return the axis id
	QwtAxisId axisId() const;

protected:
	// Event filter — intercepts wheel events on the scale widget
	virtual bool eventFilter(QObject* obj, QEvent* event) override;

	// Top-level wheel handler. Override for completely custom behavior.
	// Return true if handled (event consumed), false to pass through.
	virtual bool handleWheelEvent(QWheelEvent* event);

	// Called when zoom action is triggered. Override to customize zoom.
	// @param factor Zoom factor (>1 zoom in, <1 zoom out)
	// @param cursorPos Cursor position in canvas coordinates
	virtual void wheelZoom(double factor, const QPoint& cursorPos);

	// Called when pan action is triggered. Override to customize pan.
	// @param deltaPixels Pixel offset (positive = right/down, negative = left/up)
	virtual void wheelPan(int deltaPixels);

private:
	QWT_DECLARE_PRIVATE(QwtPlotAxisWheelInteraction)
};

#endif  // QWT_PLOT_AXIS_WHEEL_INTERACTION_H

/*** End of inlined file: qwt_plot_axis_wheel_interaction.h ***/


/*** Start of inlined file: qwt_plot_rescaler.h ***/
#ifndef QWT_PLOT_RESCALER_H
#define QWT_PLOT_RESCALER_H


#include <qobject.h>

class QwtPlot;
class QwtInterval;
class QResizeEvent;

/**
 * @brief QwtPlotRescaler takes care of fixed aspect ratios for plot scales
 * @details QwtPlotRescaler auto adjusts the axes of a QwtPlot according
 *          to fixed aspect ratios.
 *
 */

class QWT_EXPORT QwtPlotRescaler : public QObject
{
	Q_OBJECT

public:
	/**
	 * @brief Rescale policies
	 * @details The rescale policy defines how to rescale the reference axis and
	 *          their depending axes.
	 * @sa ExpandingDirection, setIntervalHint()
	 *
	 */
	enum RescalePolicy
	{
		/**
		 * The interval of the reference axis remains unchanged, when the
		 * geometry of the canvas changes. All other axes
		 * will be adjusted according to their aspect ratio.
		 *
		 */
		Fixed,

		/**
		 * The interval of the reference axis will be shrunk/expanded,
		 * when the geometry of the canvas changes. All other axes
		 * will be adjusted according to their aspect ratio.
		 *
		 * The interval, that is represented by one pixel is fixed.
		 *
		 */
		Expanding,

		/**
		 * The intervals of the axes are calculated, so that all axes include
		 * their interval hint.
		 *
		 */
		Fitting
	};

	/**
	 * @brief Expanding directions
	 * @details When rescalePolicy() is set to Expanding its direction depends
	 *          on ExpandingDirection
	 *
	 */
	enum ExpandingDirection
	{
		/// The upper limit of the scale is adjusted
		ExpandUp,

		/// The lower limit of the scale is adjusted
		ExpandDown,

		/// Both limits of the scale are adjusted
		ExpandBoth
	};

	// Constructs a rescaler for the given canvas with specified reference axis and policy
	explicit QwtPlotRescaler(QWidget* canvas, QwtAxisId referenceAxis = QwtAxis::XBottom, RescalePolicy = Expanding);

	// Destructs the rescaler
	~QwtPlotRescaler() override;

	// Enable or disable the rescaler
	void setEnabled(bool);
	// Check if the rescaler is enabled
	bool isEnabled() const;

	// Set the rescale policy
	void setRescalePolicy(RescalePolicy);
	// Get the rescale policy
	RescalePolicy rescalePolicy() const;

	// Set the expanding direction for all axes
	void setExpandingDirection(ExpandingDirection);
	// Set the expanding direction for a specific axis
	void setExpandingDirection(QwtAxisId, ExpandingDirection);
	// Get the expanding direction for a specific axis
	ExpandingDirection expandingDirection(QwtAxisId) const;

	// Set the reference axis
	void setReferenceAxis(QwtAxisId);
	// Get the reference axis
	QwtAxisId referenceAxis() const;

	// Set the aspect ratio for all axes
	void setAspectRatio(double ratio);
	// Set the aspect ratio for a specific axis
	void setAspectRatio(QwtAxisId, double ratio);
	// Get the aspect ratio for a specific axis
	double aspectRatio(QwtAxisId) const;

	// Set the interval hint for a specific axis
	void setIntervalHint(QwtAxisId, const QwtInterval&);
	// Get the interval hint for a specific axis
	QwtInterval intervalHint(QwtAxisId) const;

	// Get the canvas widget
	QWidget* canvas();
	// Get the canvas widget (const version)
	const QWidget* canvas() const;

	// Get the plot widget
	QwtPlot* plot();
	// Get the plot widget (const version)
	const QwtPlot* plot() const;

	// Event filter for the plot canvas
	virtual bool eventFilter(QObject*, QEvent*) override;

	// Rescale the plot axes
	void rescale() const;

protected:
	// Handle canvas resize events
	virtual void canvasResizeEvent(QResizeEvent*);

	// Rescale the axes with old and new sizes
	virtual void rescale(const QSize& oldSize, const QSize& newSize) const;
	// Expand a scale interval
	virtual QwtInterval expandScale(QwtAxisId, const QSize& oldSize, const QSize& newSize) const;

	// Sync a scale to the reference axis
	virtual QwtInterval syncScale(QwtAxisId, const QwtInterval& reference, const QSize& size) const;

	// Update the axes scales
	virtual void updateScales(QwtInterval intervals[ QwtAxis::AxisPositions ]) const;

	// Get the orientation of an axis
	Qt::Orientation orientation(QwtAxisId) const;
	// Get the normalized interval of an axis
	QwtInterval interval(QwtAxisId) const;
	// Expand an interval by the specified width
	QwtInterval expandInterval(const QwtInterval&, double width, ExpandingDirection) const;

private:
	// Calculate the pixel distance for an axis
	double pixelDist(QwtAxisId, const QSize&) const;

	class AxisData;
	QWT_DECLARE_PRIVATE(QwtPlotRescaler)
};

#endif

/*** End of inlined file: qwt_plot_rescaler.h ***/


/*** Start of inlined file: qwt_polar_plot.h ***/
#ifndef QWT_POLAR_PLOT_H
#define QWT_POLAR_PLOT_H


#include <qframe.h>

class QwtRoundScaleDraw;
class QwtScaleEngine;
class QwtScaleDiv;
class QwtTextLabel;
class QwtPolarCanvas;
class QwtPolarLayout;
class QwtAbstractLegend;

/**
 * @brief A plotting widget, displaying a polar coordinate system
 * @details An unlimited number of plot items can be displayed on
 *          its canvas. Plot items might be curves (QwtPolarCurve), markers
 *          (QwtPolarMarker), the grid (QwtPolarGrid), or anything else derived
 *          from QwtPolarItem.
 *
 *          The coordinate system is defined by a radial and a azimuth scale.
 *          The scales at the axes can be explicitly set (QwtScaleDiv), or
 *          are calculated from the plot items, using algorithms (QwtScaleEngine) which
 *          can be configured separately for each axis. Autoscaling is supported
 *          for the radial scale.
 *
 *          In opposite to QwtPlot the scales might be different from the
 *          view, that is displayed on the canvas. The view can be changed by
 *          zooming - f.e. by using QwtPolarPanner or QwtPolarMaginfier.
 */
class QWT_EXPORT QwtPolarPlot : public QFrame, public QwtPolarItemDict
{
	Q_OBJECT

	Q_PROPERTY(QBrush plotBackground READ plotBackground WRITE setPlotBackground)
	Q_PROPERTY(double azimuthOrigin READ azimuthOrigin WRITE setAzimuthOrigin)

public:
	/**
	 * @brief Position of the legend, relative to the canvas
	 * @sa insertLegend()
	 */
	enum LegendPosition
	{
		/// The legend will be left from the canvas
		LeftLegend,

		/// The legend will be right from the canvas
		RightLegend,

		/// The legend will be below the canvas
		BottomLegend,

		/// The legend will be between canvas and title
		TopLegend,

		/**
		 * External means that only the content of the legend
		 * will be handled by QwtPlot, but not its geometry.
		 * This might be interesting if an application wants to
		 * have a legend in an external window ( or on the canvas ).
		 *
		 * @note The legend is not painted by QwtPolarRenderer
		 */
		ExternalLegend
	};

	/// Constructor
	explicit QwtPolarPlot(QWidget* parent = nullptr);
	/// Constructor with title
	QwtPolarPlot(const QwtText& title, QWidget* parent = nullptr);

	/// Destructor
	~QwtPolarPlot() override;

	/// Set the title
	void setTitle(const QString&);
	/// Set the title
	void setTitle(const QwtText&);

	/// Get the title
	QwtText title() const;

	/// Get the title label
	QwtTextLabel* titleLabel();
	/// Get the title label (const version)
	const QwtTextLabel* titleLabel() const;

	/// Set auto replot
	void setAutoReplot(bool tf = true);
	/// Get auto replot
	bool autoReplot() const;

	/// Set auto scale for a scale
	void setAutoScale(int scaleId);
	/// Check if a scale has auto scale
	bool hasAutoScale(int scaleId) const;

	/// Set the maximum number of minor ticks for a scale
	void setScaleMaxMinor(int scaleId, int maxMinor);
	/// Get the maximum number of minor ticks for a scale
	int scaleMaxMinor(int scaleId) const;

	/// Get the maximum number of major ticks for a scale
	int scaleMaxMajor(int scaleId) const;
	/// Set the maximum number of major ticks for a scale
	void setScaleMaxMajor(int scaleId, int maxMajor);

	/// Get the scale engine for a scale
	QwtScaleEngine* scaleEngine(int scaleId);
	/// Get the scale engine for a scale (const version)
	const QwtScaleEngine* scaleEngine(int scaleId) const;
	/// Set the scale engine for a scale
	void setScaleEngine(int scaleId, QwtScaleEngine*);

	/// Set the scale for a scale
	void setScale(int scaleId, double min, double max, double step = 0);

	/// Set the scale division for a scale
	void setScaleDiv(int scaleId, const QwtScaleDiv&);
	/// Get the scale division for a scale (const version)
	const QwtScaleDiv* scaleDiv(int scaleId) const;
	/// Get the scale division for a scale
	QwtScaleDiv* scaleDiv(int scaleId);

	/// Get the scale map for a scale with radius
	QwtScaleMap scaleMap(int scaleId, double radius) const;
	/// Get the scale map for a scale
	QwtScaleMap scaleMap(int scaleId) const;

	/// Update a scale
	void updateScale(int scaleId);

	/// Get the azimuth origin
	double azimuthOrigin() const;

	/// Zoom to a position with a factor
	void zoom(const QwtPointPolar&, double factor);
	/// Unzoom the plot
	void unzoom();

	/// Get the zoom position
	QwtPointPolar zoomPos() const;
	/// Get the zoom factor
	double zoomFactor() const;

	// Canvas

	/// Get the canvas
	QwtPolarCanvas* canvas();
	/// Get the canvas (const version)
	const QwtPolarCanvas* canvas() const;

	/// Set the plot background
	void setPlotBackground(const QBrush& c);
	/// Get the plot background
	const QBrush& plotBackground() const;

	/// Set the background color
	void setBackgroundColor(const QColor& c);
	/// Get the background color
	QColor backgroundColor() const;

	/// Draw the canvas
	virtual void drawCanvas(QPainter*, const QRectF&) const;

	// Legend

	/// Insert a legend
	void insertLegend(QwtAbstractLegend*, LegendPosition = RightLegend, double ratio = -1.0);

	/// Get the legend
	QwtAbstractLegend* legend();
	/// Get the legend (const version)
	const QwtAbstractLegend* legend() const;

	/// Update the legend
	void updateLegend();
	/// Update the legend for an item
	void updateLegend(const QwtPolarItem*);

	// Layout
	/// Get the plot layout
	QwtPolarLayout* plotLayout();
	/// Get the plot layout (const version)
	const QwtPolarLayout* plotLayout() const;

	/// Get the visible interval
	QwtInterval visibleInterval() const;
	/// Get the plot rectangle
	QRectF plotRect() const;
	/// Get the plot rectangle for a given rectangle
	QRectF plotRect(const QRectF&) const;

	/// Get the plot margin hint
	int plotMarginHint() const;

	/// Convert an item to info
	virtual QVariant itemToInfo(QwtPolarItem*) const;
	/// Convert info to an item
	virtual QwtPolarItem* infoToItem(const QVariant&) const;

Q_SIGNALS:
	/**
	 * @brief A signal indicating, that an item has been attached/detached
	 * @param plotItem Plot item
	 * @param on Attached/Detached
	 */
	void itemAttached(QwtPolarItem* plotItem, bool on);

	/**
	 * @brief A signal with the attributes how to update the legend entries for a plot item
	 * @param itemInfo Info about a plot, build from itemToInfo()
	 * @param data Attributes of the entries ( usually <= 1 ) for the plot item
	 * @sa itemToInfo(), infoToItem(), QwtAbstractLegend::updateLegend()
	 */
	void legendDataChanged(const QVariant& itemInfo, const QList< QwtLegendData >& data);

	/**
	 * @brief A signal that is emitted, whenever the layout of the plot has been recalculated
	 */
	void layoutChanged();

public Q_SLOTS:
	/// Replot the plot
	virtual void replot();
	/// Auto refresh the plot
	void autoRefresh();
	/// Set the azimuth origin
	void setAzimuthOrigin(double);

protected:
	/// Handle events
	virtual bool event(QEvent*) override;
	/// Handle resize events
	virtual void resizeEvent(QResizeEvent*) override;

	/// Update the layout
	virtual void updateLayout();

	/// Draw items
	virtual void drawItems(QPainter* painter,
						   const QwtScaleMap& radialMap,
						   const QwtScaleMap& azimuthMap,
						   const QPointF& pole,
						   double radius,
						   const QRectF& canvasRect) const;

private:
	friend class QwtPolarItem;
	void attachItem(QwtPolarItem*, bool);

	void initPlot(const QwtText&);

	QWT_DECLARE_PRIVATE(QwtPolarPlot)
};

#endif

/*** End of inlined file: qwt_polar_plot.h ***/


/*** Start of inlined file: qwt_polar_grid.h ***/
#ifndef QWT_POLAR_GRID_H
#define QWT_POLAR_GRID_H


class QPainter;
class QPen;
class QwtScaleMap;
class QwtScaleDiv;
class QwtRoundScaleDraw;
class QwtScaleDraw;

/**
 * @brief An item which draws scales and grid lines on a polar plot
 * @details The QwtPolarGrid class can be used to draw a coordinate grid.
 *          A coordinate grid consists of major and minor gridlines.
 *          The locations of the gridlines are determined by the azimuth and radial
 *          scale divisions.
 *
 *          QwtPolarGrid is also responsible for drawing the axis representing the
 *          scales. It is possible to display 4 radial and one azimuth axis.
 *
 *          Whenever the scale divisions of the plot widget changes the grid
 *          is synchronized by updateScaleDiv().
 *
 * @sa QwtPolarPlot, QwtPolar::Axis
 */
class QWT_EXPORT QwtPolarGrid : public QwtPolarItem
{
public:
	/**
	 * @brief Display flags to avoid conflicts when painting scales and grid lines
	 * @details The default setting enables all flags.
	 * @sa setDisplayFlag(), testDisplayFlag()
	 */
	enum DisplayFlag
	{
		/**
		 * Try to avoid situations, where the label of the origin is
		 * painted over another axis.
		 */
		SmartOriginLabel = 1,

		/**
		 * Often the outermost tick of the radial scale is close to the
		 * canvas border. With HideMaxRadiusLabel enabled it is not painted.
		 */
		HideMaxRadiusLabel = 2,

		/**
		 * The tick labels of the radial scales might be hard to read, when
		 * they are painted on top of the radial grid lines ( or on top
		 * of a curve/spectrogram ). When ClipAxisBackground the bounding rect
		 * of each label is added to the clip region.
		 */
		ClipAxisBackground = 4,

		/**
		 * Don't paint the backbone of the radial axes, when they are very close
		 * to a line of the azimuth grid.
		 */
		SmartScaleDraw = 8,

		/**
		 * All grid lines are clipped against the plot area before being painted.
		 * When the plot is zoomed in this will have an significant impact
		 * on the performance of the painting code.
		 */
		ClipGridLines = 16
	};

	Q_DECLARE_FLAGS(DisplayFlags, DisplayFlag)

	/**
	 * @brief Grid attributes
	 * @sa setGridAttributes(), testGridAttributes()
	 */
	enum GridAttribute
	{
		/**
		 * When AutoScaling is enabled, the radial axes will be adjusted
		 * to the interval, that is currently visible on the canvas plot.
		 */
		AutoScaling = 0x01
	};

	Q_DECLARE_FLAGS(GridAttributes, GridAttribute)

	/// Constructor
	explicit QwtPolarGrid();
	/// Destructor
	~QwtPolarGrid() override;

	/// Get the runtime type information
	virtual int rtti() const override;

	/// Set a display flag
	void setDisplayFlag(DisplayFlag, bool on = true);
	/// Test a display flag
	bool testDisplayFlag(DisplayFlag) const;

	/// Set a grid attribute
	void setGridAttribute(GridAttribute, bool on = true);
	/// Test a grid attribute
	bool testGridAttribute(GridAttribute) const;

	/// Show/hide the grid for a scale
	void showGrid(int scaleId, bool show = true);
	/// Check if the grid is visible for a scale
	bool isGridVisible(int scaleId) const;

	/// Show/hide the minor grid for a scale
	void showMinorGrid(int scaleId, bool show = true);
	/// Check if the minor grid is visible for a scale
	bool isMinorGridVisible(int scaleId) const;

	/// Show/hide an axis
	void showAxis(int axisId, bool show = true);
	/// Check if an axis is visible
	bool isAxisVisible(int axisId) const;

	/// Set the pen
	void setPen(const QPen& p);
	/// Set the font
	void setFont(const QFont&);

	/// Set the major grid pen
	void setMajorGridPen(const QPen& p);
	/// Set the major grid pen for a scale
	void setMajorGridPen(int scaleId, const QPen& p);
	/// Get the major grid pen for a scale
	QPen majorGridPen(int scaleId) const;

	/// Set the minor grid pen
	void setMinorGridPen(const QPen& p);
	/// Set the minor grid pen for a scale
	void setMinorGridPen(int scaleId, const QPen& p);
	/// Get the minor grid pen for a scale
	QPen minorGridPen(int scaleId) const;

	/// Set the axis pen
	void setAxisPen(int axisId, const QPen& p);
	/// Get the axis pen
	QPen axisPen(int axisId) const;

	/// Set the axis font
	void setAxisFont(int axisId, const QFont& p);
	/// Get the axis font
	QFont axisFont(int axisId) const;

	/// Set the scale draw for an axis
	void setScaleDraw(int axisId, QwtScaleDraw*);
	/// Get the scale draw for an axis (const version)
	const QwtScaleDraw* scaleDraw(int axisId) const;
	/// Get the scale draw for an axis
	QwtScaleDraw* scaleDraw(int axisId);

	/// Set the azimuth scale draw
	void setAzimuthScaleDraw(QwtRoundScaleDraw*);
	/// Get the azimuth scale draw (const version)
	const QwtRoundScaleDraw* azimuthScaleDraw() const;
	/// Get the azimuth scale draw
	QwtRoundScaleDraw* azimuthScaleDraw();

	/// Draw the grid
	virtual void draw(QPainter* p,
					  const QwtScaleMap& azimuthMap,
					  const QwtScaleMap& radialMap,
					  const QPointF& pole,
					  double radius,
					  const QRectF& rect) const override;

	/// Update the scale division
	virtual void updateScaleDiv(const QwtScaleDiv& azimuthMap, const QwtScaleDiv& radialMap, const QwtInterval&) override;

	/// Get the margin hint
	virtual int marginHint() const override;

protected:
	/// Draw the rays
	void drawRays(QPainter*,
				  const QRectF&,
				  const QPointF& pole,
				  double radius,
				  const QwtScaleMap& azimuthMap,
				  const QList< double >&) const;
	/// Draw the circles
	void drawCircles(QPainter*, const QRectF&, const QPointF& pole, const QwtScaleMap& radialMap, const QList< double >&) const;

	/// Draw an axis
	void drawAxis(QPainter*, int axisId) const;

private:
	void updateScaleDraws(const QwtScaleMap& azimuthMap,
						  const QwtScaleMap& radialMap,
						  const QPointF& pole,
						  const double radius) const;

private:
	QWT_DECLARE_PRIVATE(QwtPolarGrid)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarGrid::DisplayFlags)
Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarGrid::GridAttributes)

#endif

/*** End of inlined file: qwt_polar_grid.h ***/


/*** Start of inlined file: qwt_polar_layout.h ***/
#ifndef QWT_POLAR_LAYOUT_H
#define QWT_POLAR_LAYOUT_H


/**
 * @brief Layout class for QwtPolarPlot
 * @details Organizes the geometry for the different QwtPolarPlot components.
 *          It is used by the QwtPolar widget to organize its internal widgets
 *          or by QwtPolarRenderer to render its content to a QPaintDevice like
 *          a QPrinter, QPixmap/QImage or QSvgRenderer.
 */
class QWT_EXPORT QwtPolarLayout
{
public:
	//! @brief Options to configure the plot layout engine
	enum Option
	{
		//! Ignore the dimension of the scrollbars.
		IgnoreScrollbars = 0x01,

		//! Ignore all frames.
		IgnoreFrames = 0x02,

		//! Ignore the title.
		IgnoreTitle = 0x04,

		//! Ignore the legend.
		IgnoreLegend = 0x08
	};

	Q_DECLARE_FLAGS(Options, Option)

	/// Constructor
	explicit QwtPolarLayout();
	/// Destructor
	virtual ~QwtPolarLayout();

	/// Set the legend position with ratio
	void setLegendPosition(QwtPolarPlot::LegendPosition pos, double ratio);
	/// Set the legend position
	void setLegendPosition(QwtPolarPlot::LegendPosition pos);
	/// Get the legend position
	QwtPolarPlot::LegendPosition legendPosition() const;

	/// Set the legend ratio
	void setLegendRatio(double ratio);
	/// Get the legend ratio
	double legendRatio() const;

	/// Activate the layout
	virtual void activate(const QwtPolarPlot*, const QRectF& rect, Options options = Options());

	/// Invalidate the layout
	virtual void invalidate();

	/// Get the title rectangle
	const QRectF& titleRect() const;
	/// Get the legend rectangle
	const QRectF& legendRect() const;
	/// Get the canvas rectangle
	const QRectF& canvasRect() const;

	class LayoutData;

protected:
	QRectF layoutLegend(Options options, QRectF&) const;

private:
	QWT_DECLARE_PRIVATE(QwtPolarLayout)
};

Q_DECLARE_OPERATORS_FOR_FLAGS(QwtPolarLayout::Options)

#endif

/*** End of inlined file: qwt_polar_layout.h ***/


/*** Start of inlined file: qwt_figure_layout.h ***/
#ifndef QWT_FIGURE_LAYOUT_H
#define QWT_FIGURE_LAYOUT_H
// stl
#include <memory>

// Qt
#include <QLayout>

// qwt

/**
 * @class QwtFigureLayout
 *
 * @brief Custom layout manager for QwtFigureWidget that handles both normalized coordinates and grid layouts
 */
class QWT_EXPORT QwtFigureLayout : public QLayout
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtFigureLayout)
public:
	QwtFigureLayout();
	explicit QwtFigureLayout(QWidget* parent);
	~QwtFigureLayout() override;

	virtual void addItem(QLayoutItem* item) override;
	virtual QLayoutItem* itemAt(int index) const override;
	virtual QLayoutItem* takeAt(int index) override;
	virtual int count() const override;
	virtual QSize sizeHint() const override;
	virtual QSize minimumSize() const override;
	virtual void setGeometry(const QRect& rect) override;

	// Add a widget with normalized coordinates
	void addAxes(QWidget* widget, const QRectF& rect);

	// Add a widget with normalized coordinates using separate parameters
	void addAxes(QWidget* widget, qreal left, qreal top, qreal width, qreal height);

	// Add a widget by grid layout
	void addGridAxes(QWidget* widget,
					 int rowCnt,
					 int colCnt,
					 int row,
					 int col,
					 int rowSpan  = 1,
					 int colSpan  = 1,
					 qreal wspace = 0.0,
					 qreal hspace = 0.0);

	// Change the normalized position of an already added widget
	void setAxesNormPos(QWidget* widget, const QRectF& rect);

	// Get the normalized rectangle for a widget
	QRectF widgetNormRect(QWidget* widget) const;

	// Calculate normalized coordinates of rect relative to parentRect
	static QRectF calcNormRect(const QRect& parentRect, const QRect& rect);
	// Calculate actual rectangle from normalized coordinates
	QRect calcActualRect(const QRect& parentRect, const QRectF& normRect);

protected:
	// Calculate the normalized rectangle for a grid cell
	QRectF calcGridRect(int rowCnt,
						int colCnt,
						int row,
						int col,
						int rowSpan  = 1,
						int colSpan  = 1,
						qreal wspace = 0.0,
						qreal hspace = 0.0) const;
};

#endif  // QWT_FIGURE_LAYOUT_H

/*** End of inlined file: qwt_figure_layout.h ***/


/*** Start of inlined file: qwt_figure.h ***/
#ifndef QWT_FIGURE_H
#define QWT_FIGURE_H
// stl
#include <memory>

// Qt
#include <QFrame>
class QResizeEvent;
class QPaintEvent;
class QEvent;

// qwt

class QwtPlot;
class QwtFigureGrid;
class QwtFigureGridSplitter;

/**
 * @class QwtFigure
 *
 * @brief A figure container for organizing Qwt plots with flexible layout options
 *
 * @details
 * This class provides a figure-like container similar to matplotlib's Figure class,
 * supporting both normalized coordinate positioning and grid layouts for Qwt plots.
 * It uses Qt's standard top-left coordinate system for intuitive positioning.
 *
 * The plot areas of the members can be aligned (see addAxisAlignment() and
 * setGridAxisAlignment()): the axis backbones and the plotted data of plots that
 * share a grid column or row line up even when their tick labels, titles,
 * legends or parasite axes have very different sizes.
 *
 * @par Example:
 * @code
 * // Example usage:
 * QwtFigure figure;
 *
 * // Add a plot using normalized coordinates (Qt top-left coordinate system)
 * QwtPlot* plot1 = new QwtPlot;
 * figure.addAxes(plot1, QRectF(0.1, 0.1, 0.8, 0.4));
 *
 * // Add plots to a retained grid layout: the track sizes are kept and the plots
 * // follow them when the figure is resized.
 * figure.enableGrid(2, 2);
 *
 * QwtPlot* plot2 = new QwtPlot;
 * figure.addAxes(plot2, 0, 1); // row 0, column 1
 *
 * QwtPlot* plot3 = new QwtPlot;
 * figure.addAxes(plot3, 1, 0, 1, 2); // row 1, columns 0-1 (span 2 columns)
 *
 * // Add a non-plot widget (for example a 3D plot) to the grid
 * figure.addGridItem(customWidget, 0, 0);
 *
 * // Save the figure
 * figure.saveFig("output.png", 300);
 * @endcode
 */
class QWT_EXPORT QwtFigure : public QFrame
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtFigure)
public:
	QwtFigure(QWidget* parent = nullptr, Qt::WindowFlags f = Qt::WindowFlags());
	~QwtFigure() override;

	// Add a widget with normalized coordinates
	void addWidget(QWidget* widget, qreal left, qreal top, qreal width, qreal height);
	void addWidget(QWidget* widget,
				   int rowCnt,
				   int colCnt,
				   int row,
				   int col,
				   int rowSpan  = 1,
				   int colSpan  = 1,
				   qreal wspace = 0.0,
				   qreal hspace = 0.0);

	// Add a plot with normalized coordinates
	void addAxes(QwtPlot* plot, const QRectF& rect);

	// Add a plot with normalized coordinates using separate parameters
	void addAxes(QwtPlot* plot, qreal left, qreal top, qreal width, qreal height);

	// Add a plot by grid layout
	void addGridAxes(QwtPlot* plot,
					 int rowCnt,
					 int colCnt,
					 int row,
					 int col,
					 int rowSpan  = 1,
					 int colSpan  = 1,
					 qreal wspace = 0.0,
					 qreal hspace = 0.0);

	// Enable the retained grid layout with equal tracks (returns false for invalid counts)
	bool enableGrid(int rowCount, int columnCount);

	// Leave the retained grid layout: members keep their current geometry as free members
	// (returns false when no grid is enabled; the ratios are dropped and cannot be undone)
	bool disableGrid();

	// Get the retained grid model (nullptr until enableGrid() was called)
	QwtFigureGrid* grid() const;

	// Check whether a retained grid layout is enabled
	bool isGridEnabled() const;

	// Add a plot as a member of the retained grid layout
	void addAxes(QwtPlot* plot, int row, int col, int rowSpan = 1, int colSpan = 1);

	// Add a non-plot widget (e.g. a 3D plot) as a member of the retained grid layout
	// (not named addWidget() on purpose: a 5 argument addWidget() call would be
	// ambiguous with the legacy addWidget(widget, rowCnt, colCnt, row, col) overload)
	bool addGridItem(QWidget* widget, int row, int col, int rowSpan = 1, int colSpan = 1);

	// Remove a widget from the figure without deleting it
	void removeWidget(QWidget* widget);

	// Enable/disable dragging the dividers of the retained grid
	void setGridEditable(bool on);

	// Check whether the grid dividers can be dragged
	bool isGridEditable() const;

	// Change the normalized position of an added widget
	void setWidgetNormPos(QWidget* widget, const QRectF& rect);

	// Get all axes (plots) in the figure (not including parasite axes)
	QList< QwtPlot* > allAxes(bool byZOrder = false) const;

	// Check if the figure has any axes
	bool hasAxes() const;

	// Check if the figure has a specific plot
	bool hasAxes(QwtPlot* plot) const;

	// Remove a specific axes (plot) from the figure
	void removeAxes(QwtPlot* plot);

	// Take a specific axes (plot) from the figure without deleting it
	bool takeAxes(QwtPlot* plot);

	// Clear all axes from the figure
	void clear();

	// Get the size of the figure in inches
	QSize getSizeInches() const;

	// Set the size of the figure in inches
	void setSizeInches(float width, float height);
	void setSizeInches(const QSizeF& size);

	// Set the face color of the figure
	void setFaceColor(const QColor& color);
	QColor faceColor() const;

	// Set the face brush of the figure
	void setFaceBrush(const QBrush& brush);
	QBrush faceBrush() const;

	// Set the edge color of the figure
	void setEdgeColor(const QColor& color);
	QColor edgeColor() const;

	// Set the edge line width of the figure
	void setEdgeLineWidth(int width);
	int edgeLineWidth() const;

	// Create parasite axes for a host plot
	QwtPlot* createParasiteAxes(QwtPlot* hostPlot, QwtAxis::Position enableAxis);

	// Get all parasite axes for a host plot
	QList< QwtPlot* > getParasiteAxes(QwtPlot* hostPlot) const;

	// Save the figure to a QPixmap with specified DPI
	QPixmap saveFig(int dpi = -1) const;

	// Save the figure to a QPixmap with specified size in inches
	QPixmap saveFig(QSizeF& inchesSize) const;

	// Save the figure to a file with specified DPI
	bool saveFig(const QString& filename, int dpi = -1) const;

	// Set the current axes (plot)
	void setCurrentAxes(QwtPlot* plot);
	void sca(QwtPlot* plot);

	// Get the current axes (plot)
	QwtPlot* currentAxes() const;
	QwtPlot* gca() const;

	// Get the normalized rectangle for an axes
	QRectF axesNormRect(QwtPlot* plot) const;

	// Get the normalized rectangle for a child widget
	QRectF widgetNormRect(QWidget* w) const;

	// Get the plot at a given position (returns host plot if parasite exists)
	QwtPlot* plotUnderPos(const QPoint& pos) const;

	// Calculate normalized coordinates from actual geometry
	QRectF calcNormRect(const QRect& geoRect) const;

	// Calculate actual rectangle from normalized coordinates
	QRect calcActualRect(const QRectF& normRect);

	// Update all plots
	void replotAll();

	// Add axis alignment configuration
	void addAxisAlignment(const QList< QwtPlot* >& plots, int axisId);

	// Remove specified axis alignment configuration
	bool removeAxisAlignment(const QList< QwtPlot* >& plots, int axisId);

	// Clear all axis alignment configurations
	void clearAxisAlignment();

	// Enable the automatic alignment of the plot areas of the retained grid members
	void setGridAxisAlignment(bool on);
	// Check whether the retained grid members are aligned automatically
	bool isGridAxisAlignment() const;

	// Recompute and apply the axis alignment of the figure
	void applyAllAxisAlignments(bool replot = true);

	// Apply all alignment configurations for a specific axis ID
	void applyAlignmentsForAxis(int axisId);

	// Get the count of axis alignment configurations
	int axisAligmentCount() const;

	// Get axis alignment information at specified index
	QPair< QList< QwtPlot* >, int > axisAligmentInfo(int index) const;

public:
	// Align axes of multiple QwtPlot objects
	static void alignAxes(QList< QwtPlot* > plots, int axisId, bool update = true);
Q_SIGNALS:
	/**
	 * @brief Signal emitted when axes are added to the figure
	 * @param newAxes Pointer to the newly added QwtPlot
	 * @note Parasite axes addition also triggers this signal
	 */
	void axesAdded(QwtPlot* newAxes);

	/**
	 * @brief Signal emitted when axes are removed from the figure
	 * @param removedAxes Pointer to the removed QwtPlot
	 * @note Parasite axes removal also triggers this signal
	 */
	void axesRemoved(QwtPlot* removedAxes);

	/**
	 * @brief Signal emitted when the figure is cleared
	 */
	void figureCleared();

	/**
	 * @brief Signal emitted when the current active axes changes
	 * @param current Pointer to the current QwtPlot, nullptr if no valid axes
	 * @note Parasite axes cannot be set as current axes
	 */
	void currentAxesChanged(QwtPlot* current);

	/**
	 * @brief Signal emitted when the retained grid track sizes/spacing change
	 * @note Forwarded from QwtFigureGrid::sizesChanged(), also emitted while
	 *       the user drags a grid divider
	 */
	void gridSizesChanged();

	/**
	 * @brief Signal emitted once when an interactive grid size change finished
	 * @note Forwarded from QwtFigureGrid::sizesChangeFinished()
	 */
	void gridSizesChangeFinished();

private:
	// Recompute the insets of the grid groups and of the manual configurations
	void recomputeAxisAlignment(bool replot);
	// Check whether a plot participates in any active alignment
	bool isAxisAlignmentParticipant(const QwtPlot* plot) const;
	// Queue one merged alignment pass for the next event loop iteration
	void scheduleAxisAlignment();

protected:
	void paintEvent(QPaintEvent* event) override;
	void resizeEvent(QResizeEvent* event) override;
	bool eventFilter(QObject* watched, QEvent* event) override;
};

#endif  // QWT_FIGURE_H

/*** End of inlined file: qwt_figure.h ***/


/*** Start of inlined file: qwt_figure_widget_overlay.h ***/
#ifndef QWTFIGUREWIDGETOVERLAY_H
#define QWTFIGUREWIDGETOVERLAY_H

// Qt
class QEvent;
class QMouseEvent;
class QHoverEvent;
class QKeyEvent;
// Qwt
class QwtFigure;
class QwtPlot;

/**
 * @brief An overlay widget for QwtFigure that provides interactive manipulation
 *
 * This class provides functionality for resizing child widgets within a figure window
 * and changing the currently active plot. You can extend this class to implement
 * additional operations.
 *
 * @note QwtFigureWidgetOverlay does not directly modify sizes. Size changes are
 *       performed in the managing window, allowing greater flexibility such as
 *       implementing undo/redo functionality.
 */
class QWT_EXPORT QwtFigureWidgetOverlay : public QwtWidgetOverlay
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtFigureWidgetOverlay)
public:
	/**
	 * @brief Enum for marking rectangular control regions
	 */
	enum ControlType
	{
		ControlLineTop,
		ControlLineBottom,
		ControlLineLeft,
		ControlLineRight,
		ControlPointTopLeft,
		ControlPointTopRight,
		ControlPointBottomLeft,
		ControlPointBottomRight,
		Inner,
		OutSide
	};
	Q_ENUM(ControlType)

	/**
	 * @brief Built-in functionality flags
	 */
	enum BuiltInFunctionsFlag
	{
		FunSelectCurrentPlot = 1,  ///< Enable changing the currently selected plot
		FunResizePlot        = 2   ///< Enable resizing plots
	};
	Q_ENUM(BuiltInFunctionsFlag)
	Q_DECLARE_FLAGS(BuiltInFunctions, BuiltInFunctionsFlag)
	Q_FLAG(BuiltInFunctions)

public:
	/// Constructor, passing nullptr is not allowed
	explicit QwtFigureWidgetOverlay(QwtFigure* fig);
	~QwtFigureWidgetOverlay() override;
	/// Returns the associated QwtFigure
	QwtFigure* figure() const;
	void setTransparentForMouseEvents(bool on);
	bool isTransparentForMouseEvents() const;

public:
	/// Returns the cursor shape based on control type
	static Qt::CursorShape controlTypeToCursor(ControlType rr);
	/// Determines control type based on point position relative to rectangle
	static ControlType getPositionControlType(const QPoint& pos, const QRect& region, int err = 1);
	/// Checks if a point is on the edge of a rectangle
	static bool isPointInRectEdget(const QPoint& pos, const QRect& region, int err = 1);
	/// Enables or disables built-in functions
	void setBuiltInFunctionsEnable(BuiltInFunctionsFlag flag, bool on = true);
	/// Tests if a built-in function is enabled
	bool testBuiltInFunctions(BuiltInFunctionsFlag flag) const;
	/// Checks if there is an active widget
	bool hasActiveWidget() const;
	/// Checks if currently resizing
	bool isResizing() const;
	/// Sets the border pen
	void setBorderPen(const QPen& p);
	/// Returns the border pen
	QPen borderPen() const;
	/// Sets the control point brush
	void setControlPointBrush(const QBrush& b);
	/// Returns the control point brush
	QBrush controlPointBrush() const;
	/// Sets the control point size
	void setControlPointSize(const QSize& c);
	/// Returns the control point size (default 8x8)
	QSize controlPointSize() const;
	/// Selects the next widget as the active widget
	void selectNextWidget(bool forward = true);
	/// Selects the next plot as the active widget
	void selectNextPlot(bool forward = true);
	/// Returns the current active widget
	QWidget* currentActiveWidget() const;
	/// Returns the current active plot
	QwtPlot* currentActivePlot() const;
	/// Shows or hides percentage text
	void showPercentText(bool on = true);
	/// Cancels the operation, emits finished(false) signal. Override should call this explicitly
	virtual bool cancel();
public Q_SLOTS:
	/// Changes the active widget
	void setActiveWidget(QWidget* w);

protected:
	virtual void drawOverlay(QPainter* p) const override;
	virtual QRegion maskHint() const override;
	/// Draws the active widget
	virtual void drawActiveWidget(QPainter* painter, QWidget* activeW) const;
	/// Draws the resizing rubber-band control line
	virtual void drawResizeingControlLine(QPainter* painter, const QRectF& willSetNormRect) const;
	/// Draws the control line
	virtual void drawControlLine(QPainter* painter, const QRect& actualRect, const QRectF& normRect) const;
	/// Helper function to mark the start of resizing
	void startResize(ControlType controlType, const QPoint& pos);

protected:
	void mouseMoveEvent(QMouseEvent* me) override;
	void mouseReleaseEvent(QMouseEvent* me) override;
	void mousePressEvent(QMouseEvent* me) override;
	void keyPressEvent(QKeyEvent* ke) override;
Q_SIGNALS:

	/**
	 * @brief Signal emitted when widget normalized geometry changes
	 * @param w The widget
	 * @param oldNormGeo The old normalized geometry
	 * @param newNormGeo The new normalized geometry
	 */
	void widgetNormGeometryChanged(QWidget* w, const QRectF& oldNormGeo, const QRectF& newNormGeo);

	/**
	 * @brief Signal emitted when the active widget changes
	 * @param oldActive The previously active widget (may be nullptr if none)
	 * @param newActive The newly active widget (may be nullptr if none)
	 */
	void activeWidgetChanged(QWidget* oldActive, QWidget* newActive);

	/**
	 * @brief Signal emitted when the operation finishes
	 * @param isCancel Whether the operation was cancelled
	 */
	void finished(bool isCancel);
private Q_SLOTS:
	void onAxesRemove(QwtPlot* removedAxes);
};

#endif  // QWTFIGUREWIDGETOVERLAY_H
/*** End of inlined file: qwt_figure_widget_overlay.h ***/


/*** Start of inlined file: qwt_figure_grid.h ***/
#ifndef QWT_FIGURE_GRID_H
#define QWT_FIGURE_GRID_H

#include <QList>
#include <QObject>
#include <QRectF>
#include <QVector>


class QWidget;

/**
 * @class QwtFigureGrid
 *
 * @brief Retained grid track model for a figure with several members
 *
 * QwtFigureGrid owns the authoritative track ratios of the columns/rows and
 * the (row, column, rowSpan, columnSpan) registration of every member widget.
 * Normalized rectangles are computed on demand from the retained tracks, so
 * the grid can be resized interactively without touching the registrations.
 *
 * The model only depends on Qt (QObject/QWidget) and never references
 * QwtFigure or QwtFigureLayout, which keeps the geometry math testable in
 * isolation.
 *
 * @code
 * QwtFigureGrid* grid = new QwtFigureGrid(figure);
 * grid->setup(2, 2);                           // enable a 2x2 grid
 * grid->setColumnSizes({ 0.6, 0.4 });          // column ratios
 * grid->addItem(plot, 0, 0, 1, 2);             // plot spans the top row
 * const QRectF cell = grid->normRectFor(1, 0); // normalized geometry of a cell
 * @endcode
 */
class QWT_EXPORT QwtFigureGrid : public QObject
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtFigureGrid)

public:
	/// Constructor
	explicit QwtFigureGrid(QObject* parent = nullptr);
	/// Destructor
	~QwtFigureGrid() override;

	bool isEnabled() const;                     // True once setup() succeeded
	void setup(int rowCount, int columnCount);  // Enable the grid and init equal tracks
	void disable();                             // Disable the grid and drop the member registrations
	int rowCount() const;                       // Number of row tracks (0 when disabled)
	int columnCount() const;                    // Number of column tracks (0 when disabled)

	QVector< qreal > rowSizes() const;                   // Normalized row ratios, sum == 1
	QVector< qreal > columnSizes() const;                // Normalized column ratios, sum == 1
	void setRowSizes(const QVector< qreal >& sizes);     // Set the row ratios (normalized on input)
	void setColumnSizes(const QVector< qreal >& sizes);  // Set the column ratios (normalized on input)
	void setSpacing(qreal wspace, qreal hspace);         // Gap between tracks, normalized
	qreal wspace() const;                                // Horizontal gap between columns, normalized
	qreal hspace() const;                                // Vertical gap between rows, normalized
	void setMinimumTrackPixels(int px);                  // Minimum track extent while dragging
	int minimumTrackPixels() const;                      // Minimum track extent while dragging

	bool addItem(QWidget* w, int row, int col, int rowSpan = 1, int colSpan = 1);         // Register a member
	bool removeItem(QWidget* w);                                                          // Unregister a member
	bool gridPosition(QWidget* w, int* row, int* col, int* rowSpan, int* colSpan) const;  // Query a member
	QList< QWidget* > items() const;                                                      // Registered members

	QRectF normRectFor(int row, int col, int rowSpan = 1, int colSpan = 1) const;  // Normalized cell rect

	/**
	 * @brief A draggable divider between two adjacent tracks
	 *
	 * A Horizontal divider is the vertical line between two columns (it changes
	 * the column sizes and stores a normalized X position). A Vertical divider
	 * is the horizontal line between two rows (it changes the row sizes and
	 * stores a normalized Y position).
	 */
	struct Divider
	{
		Qt::Orientation orientation;  ///< Horizontal = column divider, Vertical = row divider
		int index;                    ///< Left/top track index (0 .. count - 2)
		qreal position;               ///< Normalized position of the gap center
	};
	QList< Divider > dividers() const;  // Divider list for the current tracks

	void finishChange();  // Emit sizesChangeFinished() when an interactive change session ends

Q_SIGNALS:
	/**
	 * @brief Emitted whenever the track ratios or the spacing change
	 *
	 * Also emitted repeatedly while a divider is being dragged.
	 */
	void sizesChanged();

	/**
	 * @brief Emitted once when an interactive change session ends
	 *
	 * The splitter calls finishChange() on mouse release.
	 */
	void sizesChangeFinished();
};

#endif  // QWT_FIGURE_GRID_H

/*** End of inlined file: qwt_figure_grid.h ***/


/*** Start of inlined file: qwt_figure_grid_splitter.h ***/
#ifndef QWT_FIGURE_GRID_SPLITTER_H
#define QWT_FIGURE_GRID_SPLITTER_H

// Qt
#include <QObject>
#include <QPen>

// qwt

class QEvent;
class QwtFigure;

/**
 * @class QwtFigureGridSplitter
 *
 * @brief Interactive divider of the retained grid layout of a QwtFigure
 *
 * @details
 * The splitter installs event filters on the figure and on the widgets that can
 * receive the mouse over the grid cells. Only events inside a narrow band around
 * a divider are consumed, every other event is passed through unchanged so
 * zooming, panning, picking and hovering of the plots keep working.
 *
 * Dragging a divider changes the ratio of the two adjacent tracks only: a
 * Horizontal divider sits between two columns (the mouse moves along X), a
 * Vertical divider sits between two rows (the mouse moves along Y). The track
 * ratios are clamped by QwtFigureGrid::minimumTrackPixels(), so no track can
 * collapse and the tracks can never overlap.
 *
 * A drag can be previewed in two ways ( DragPreviewMode ):
 *  - BoundaryLine ( default ): the tracks keep their size while the mouse is
 *    down. A virtual boundary line follows the divider and the new ratios are
 *    applied exactly once, when the mouse is released. The members are not
 *    relaid out or repainted during the drag, which is the cheapest option for
 *    figures with expensive members ( rasters, spectrograms, OpenGL ).
 *  - Live: the ratios are applied on every mouse move, the figure is relaid
 *    out synchronously and the members are replotted, so the plots really
 *    follow the divider. This costs a full layout and replot per mouse move.
 *
 * The boundary line is a thin strip above the members; its pen is
 * configurable with setBoundaryLinePen(). Releasing the mouse emits
 * QwtFigureGrid::sizesChangeFinished() once, but only when the ratios really
 * changed. Pressing Esc cancels the drag: the original ratios are restored
 * (Live) or simply never applied (BoundaryLine) and no finished signal is
 * emitted.
 *
 * The drag grabs the mouse on the figure, so the release always returns to the
 * splitter even when a filter installed after this one (Qt invokes the event
 * filters in reverse installation order) consumes the move/release of the
 * canvas. When the grab is lost (QEvent::UngrabMouse) or the window is
 * deactivated, the drag ends as if Esc was pressed.
 *
 * The split cursor is applied to the widget the mouse is really over (the
 * canvas of a plot, not the plot itself), together with its original
 * WA_SetCursor state, so it stays visible even when the canvas has a cursor
 * of its own (an explicitly set child cursor overrides the inherited one) and
 * the original cursor is restored when the band is left.
 *
 * QOpenGLWidget members (for example a 3D plot) never get an event filter, so
 * their events are not intercepted. The boundary of a 3D cell is served by the
 * adjacent 2D plot.
 *
 * @par Example:
 * @code
 * QwtFigure* figure = new QwtFigure;
 * figure->enableGrid(2, 2);
 * figure->addAxes(wavePlot, 0, 0, 1, 2);
 * figure->addAxes(spectrumPlot, 1, 0);
 * figure->addAxes(heatmapPlot, 1, 1);
 *
 * // The splitter is owned by the figure, enableGrid() must be called first
 * figure->setGridEditable(true);
 *
 * // Optional: show the plots live while the divider is dragged instead of
 * // the default virtual boundary line
 * if (QwtFigureGridSplitter* splitter = figure->findChild< QwtFigureGridSplitter* >())
 *     splitter->setDragPreviewMode(QwtFigureGridSplitter::Live);
 * @endcode
 *
 * @sa QwtFigure::setGridEditable(), QwtFigureGrid
 */
class QWT_EXPORT QwtFigureGridSplitter : public QObject
{
	Q_OBJECT
	QWT_DECLARE_PRIVATE(QwtFigureGridSplitter)

public:
	/**
	 * @brief How the members follow a divider while it is dragged
	 */
	enum DragPreviewMode
	{
		/// Only a virtual boundary line follows the divider; the tracks are resized on release (default)
		BoundaryLine = 0,

		/// The tracks are resized, relaid out and replotted on every mouse move
		Live = 1
	};
	Q_ENUM(DragPreviewMode)

public:
	// Constructor, the figure must not be null and becomes the parent
	explicit QwtFigureGridSplitter(QwtFigure* figure);
	~QwtFigureGridSplitter() override;

	// The figure the splitter works on
	QwtFigure* figure() const;

	// Enable or disable the divider interaction
	void setEnabled(bool on);
	bool isEnabled() const;

	// Set the half width of the hit band around a divider in pixels
	void setHitWidth(int px);
	int hitWidth() const;

	// True while a divider is dragged
	bool isDragging() const;

	// Set how a drag is previewed, a running drag is cancelled first
	void setDragPreviewMode(DragPreviewMode mode);
	DragPreviewMode dragPreviewMode() const;

	// Set the pen of the virtual boundary line (BoundaryLine mode)
	void setBoundaryLinePen(const QPen& pen);
	QPen boundaryLinePen() const;

Q_SIGNALS:
	/**
	 * @brief Emitted when the cursor shape over the divider bands changes
	 * @param shape SplitHCursor/SplitVCursor inside a band, ArrowCursor when
	 *              the mouse left the band
	 */
	void hoverChanged(Qt::CursorShape shape);

protected:
	bool eventFilter(QObject* watched, QEvent* event) override;
};

#endif  // QWT_FIGURE_GRID_SPLITTER_H

/*** End of inlined file: qwt_figure_grid_splitter.h ***/

/*** End of inlined file: QWTAmalgamPlot2DHeaders.h ***/

#endif // QWTPLOT2D_AMALGAM_H
