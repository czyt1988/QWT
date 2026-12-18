/******************************************************************************
 * QwtPolar Widget Library
 * Copyright (C) 2008   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_polar_curve.h"
#include "qwt_polar.h"
#include "qwt_painter.h"
#include "qwt_scale_map.h"
#include "qwt_math.h"
#include "qwt_symbol.h"
#include "qwt_legend.h"
#include "qwt_curve_fitter.h"
#include "qwt_clipper.h"

#include <qpainter.h>

static inline bool qwtInsidePole(const QwtScaleMap& map, double radius)
{
    return map.isInverting() ? (radius > map.s1()) : (radius < map.s1());
}

class QwtPolarCurve::PrivateData
{
    QWT_DECLARE_PUBLIC(QwtPolarCurve)
public:
    PrivateData(QwtPolarCurve* p) : q_ptr(p), style(QwtPolarCurve::Lines), curveFitter(nullptr)
    {
        symbol = new QwtSymbol();
        pen    = QPen(Qt::black);
    }

    ~PrivateData()
    {
        delete symbol;
        delete curveFitter;
    }

    QwtPolarCurve::CurveStyle style;
    const QwtSymbol* symbol;
    QPen pen;
    QwtCurveFitter* curveFitter;

    QwtPolarCurve::LegendAttributes legendAttributes;
};

/**
 * @brief Constructor
 */
QwtPolarCurve::QwtPolarCurve() : QwtPolarItem(QwtText())
{
    init();
}

/**
 * @brief Constructor with title
 * @param title Title of the curve
 */
QwtPolarCurve::QwtPolarCurve(const QwtText& title) : QwtPolarItem(title)
{
    init();
}

/**
 * @brief Constructor with title string
 * @param title Title of the curve as string
 */
QwtPolarCurve::QwtPolarCurve(const QString& title) : QwtPolarItem(QwtText(title))
{
    init();
}

/**
 * @brief Destructor
 */
QwtPolarCurve::~QwtPolarCurve()
{
    delete m_series;
}

//! Initialize data members
void QwtPolarCurve::init()
{
    QWT_PIMPL_CONSTRUCT_INIT();
    m_series = nullptr;

    setItemAttribute(QwtPolarItem::AutoScale);
    setItemAttribute(QwtPolarItem::Legend);
    setZ(20.0);

    setRenderHint(RenderAntialiased, true);
}

/**
 * @brief Get the runtime type information
 * @return QwtPolarCurve::Rtti_PolarCurve
 */
int QwtPolarCurve::rtti() const
{
    return QwtPolarItem::Rtti_PolarCurve;
}

/**
 * @brief Specify an attribute for how to draw the legend identifier
 * @param attribute Legend attribute to set
 * @param on True to enable, false to disable
 * @sa LegendAttribute, testLegendAttribute()
 */
void QwtPolarCurve::setLegendAttribute(LegendAttribute attribute, bool on)
{
    QWT_D(d);

    if (on)
        d->legendAttributes |= attribute;
    else
        d->legendAttributes &= ~attribute;
}

/**
 * @brief Test if a legend attribute is enabled
 * @param attribute Legend attribute to test
 * @return True if attribute is enabled
 * @sa LegendAttribute, setLegendAttribute()
 */
bool QwtPolarCurve::testLegendAttribute(LegendAttribute attribute) const
{
    QWT_DC(d);
    return (d->legendAttributes & attribute);
}

/**
 * @brief Set the curve's drawing style
 * @param style Curve style
 * @sa CurveStyle, style()
 */
void QwtPolarCurve::setStyle(CurveStyle style)
{
    QWT_D(d);

    if (style != d->style) {
        d->style = style;
        itemChanged();
    }
}

/**
 * @brief Get the current style
 * @return Current style
 * @sa CurveStyle, setStyle()
 */
QwtPolarCurve::CurveStyle QwtPolarCurve::style() const
{
    QWT_DC(d);
    return d->style;
}

/**
 * @brief Assign a symbol
 * @param symbol New symbol (ownership is transferred)
 * @sa symbol()
 */
void QwtPolarCurve::setSymbol(QwtSymbol* symbol)
{
    QWT_D(d);

    if (symbol != d->symbol) {
        delete d->symbol;
        d->symbol = symbol;
        itemChanged();
    }
}

/**
 * @brief Get the current symbol
 * @return The current symbol
 * @sa setSymbol()
 */
const QwtSymbol* QwtPolarCurve::symbol() const
{
    QWT_DC(d);
    return d->symbol;
}

/**
 * @brief Assign a pen
 * @param pen New pen
 * @sa pen()
 */
void QwtPolarCurve::setPen(const QPen& pen)
{
    QWT_D(d);

    if (pen != d->pen) {
        d->pen = pen;
        itemChanged();
    }
}

/**
 * @brief Get the pen used to draw the lines
 * @return Pen used to draw the lines
 * @sa setPen()
 */
const QPen& QwtPolarCurve::pen() const
{
    QWT_DC(d);
    return d->pen;
}

/**
 * @brief Initialize data with a pointer to QwtSeriesData<QwtPointPolar>
 * @param data Series data. The x-values represent azimuth, y-values represent radius.
 * @details Ownership of the data is transferred to the curve.
 * @sa data()
 */
void QwtPolarCurve::setData(QwtSeriesData< QwtPointPolar >* data)
{
    if (m_series != data) {
        delete m_series;
        m_series = data;
        itemChanged();
    }
}

/**
 * @brief Insert a curve fitter
 * @param curveFitter Curve fitter (ownership is transferred)
 * @details A curve fitter interpolates the curve points. For example, QwtPolarFitter
 *          adds equidistant points so that the connection gets rounded instead
 *          of having straight lines. If curveFitter is nullptr, fitting is disabled.
 * @sa curveFitter()
 */
void QwtPolarCurve::setCurveFitter(QwtCurveFitter* curveFitter)
{
    QWT_D(d);

    if (curveFitter != d->curveFitter) {
        delete d->curveFitter;
        d->curveFitter = curveFitter;

        itemChanged();
    }
}

/**
 * @brief Get the curve fitter
 * @return The curve fitter
 * @sa setCurveFitter()
 */
QwtCurveFitter* QwtPolarCurve::curveFitter() const
{
    QWT_DC(d);
    return d->curveFitter;
}

/**
 * @brief Draw the curve
 * @param painter Painter
 * @param azimuthMap Maps azimuth values to values related to 0.0, M_2PI
 * @param radialMap Maps radius values into painter coordinates
 * @param pole Position of the pole in painter coordinates
 * @param radius Radius of the complete plot area in painter coordinates
 * @param canvasRect Contents rect of the canvas in painter coordinates
 */
void QwtPolarCurve::draw(QPainter* painter,
                         const QwtScaleMap& azimuthMap,
                         const QwtScaleMap& radialMap,
                         const QPointF& pole,
                         double radius,
                         const QRectF& canvasRect) const
{
    Q_UNUSED(radius);
    Q_UNUSED(canvasRect);

    draw(painter, azimuthMap, radialMap, pole, 0, -1);
}

/**
 * @brief Draw an interval of the curve
 * @param painter Painter
 * @param azimuthMap Maps azimuth values to values related to 0.0, M_2PI
 * @param radialMap Maps radius values into painter coordinates
 * @param pole Position of the pole in painter coordinates
 * @param from Index of the first point to be painted
 * @param to Index of the last point to be painted. If to < 0, the curve will be painted to its last point.
 * @sa drawCurve(), drawSymbols()
 */
void QwtPolarCurve::draw(QPainter* painter,
                         const QwtScaleMap& azimuthMap,
                         const QwtScaleMap& radialMap,
                         const QPointF& pole,
                         int from,
                         int to) const
{
    QWT_DC(d);

    if (!painter || dataSize() <= 0)
        return;

    if (to < 0)
        to = dataSize() - 1;

    if (qwtVerifyRange(dataSize(), from, to) > 0) {
        painter->save();
        painter->setPen(d->pen);

        drawCurve(painter, d->style, azimuthMap, radialMap, pole, from, to);

        painter->restore();

        if (d->symbol->style() != QwtSymbol::NoSymbol) {
            painter->save();
            drawSymbols(painter, *d->symbol, azimuthMap, radialMap, pole, from, to);
            painter->restore();
        }
    }
}

/*!
   Draw the line part (without symbols) of a curve interval.

   @param painter Painter
   @param style Curve style, see QwtPolarCurve::CurveStyle
   @param azimuthMap Maps azimuth values to values related to 0.0, M_2PI
   @param radialMap Maps radius values into painter coordinates.
   @param pole Position of the pole in painter coordinates
   @param from index of the first point to be painted
   @param to index of the last point to be painted.
   @sa draw(), drawLines()
 */
void QwtPolarCurve::drawCurve(QPainter* painter,
                              int style,
                              const QwtScaleMap& azimuthMap,
                              const QwtScaleMap& radialMap,
                              const QPointF& pole,
                              int from,
                              int to) const
{
    switch (style) {
    case Lines:
        drawLines(painter, azimuthMap, radialMap, pole, from, to);
        break;
    case NoCurve:
    default:
        break;
    }
}

/*!
   Draw lines

   @param painter Painter
   @param azimuthMap Maps azimuth values to values related to 0.0, M_2PI
   @param radialMap Maps radius values into painter coordinates.
   @param pole Position of the pole in painter coordinates
   @param from index of the first point to be painted
   @param to index of the last point to be painted.
   @sa draw(), drawLines(), setCurveFitter()
 */
void QwtPolarCurve::drawLines(QPainter* painter,
                              const QwtScaleMap& azimuthMap,
                              const QwtScaleMap& radialMap,
                              const QPointF& pole,
                              int from,
                              int to) const
{
    int size = to - from + 1;
    if (size <= 0)
        return;

    QPolygonF polyline;

    QWT_DC(d);

    if (d->curveFitter) {
        QPolygonF points(size);
        int validCount = 0;
        for (int j = from; j <= to; j++) {
            const QwtPointPolar point = sample(j);
            if (isSampleNanOrInf(point))
                continue;

            points[ validCount++ ] = QPointF(point.azimuth(), point.radius());
        }
        points.resize(validCount);

        if (validCount == 0)
            return;

        points = d->curveFitter->fitCurve(points);

        polyline.resize(points.size());

        QPointF* polylineData = polyline.data();
        QPointF* pointsData   = points.data();

        for (int i = 0; i < points.size(); i++) {
            const QwtPointPolar point(pointsData[ i ].x(), pointsData[ i ].y());

            double r       = radialMap.transform(point.radius());
            const double a = azimuthMap.transform(point.azimuth());

            polylineData[ i ] = qwtPolar2Pos(pole, r, a);
        }
    } else {
        polyline.resize(size);
        QPointF* polylineData = polyline.data();

        int validCount = 0;
        for (int i = from; i <= to; i++) {
            QwtPointPolar point = sample(i);
            if (isSampleNanOrInf(point))
                continue;

            if (!qwtInsidePole(radialMap, point.radius())) {
                double r                 = radialMap.transform(point.radius());
                const double a           = azimuthMap.transform(point.azimuth());
                polylineData[ validCount++ ] = qwtPolar2Pos(pole, r, a);
            } else {
                polylineData[ validCount++ ] = pole;
            }
        }
        polyline.resize(validCount);
    }

    QRectF clipRect;
    if (painter->hasClipping()) {
        clipRect = painter->clipRegion().boundingRect();
    } else {
        clipRect = painter->window();
        if (!clipRect.isEmpty())
            clipRect = painter->transform().inverted().mapRect(clipRect);
    }

    if (!clipRect.isEmpty()) {
        double off = qCeil(qMax(qreal(1.0), painter->pen().widthF()));
        clipRect   = clipRect.toRect().adjusted(-off, -off, off, off);
        QwtClipper::clipPolygonF(clipRect, polyline);
    }

    QwtPainter::drawPolyline(painter, polyline);
}

/*!
   Draw symbols

   @param painter Painter
   @param symbol Curve symbol
   @param azimuthMap Maps azimuth values to values related to 0.0, M_2PI
   @param radialMap Maps radius values into painter coordinates.
   @param pole Position of the pole in painter coordinates
   @param from index of the first point to be painted
   @param to index of the last point to be painted.

   @sa setSymbol(), draw(), drawCurve()
 */
void QwtPolarCurve::drawSymbols(QPainter* painter,
                                const QwtSymbol& symbol,
                                const QwtScaleMap& azimuthMap,
                                const QwtScaleMap& radialMap,
                                const QPointF& pole,
                                int from,
                                int to) const
{
    painter->setBrush(symbol.brush());
    painter->setPen(symbol.pen());

    const int chunkSize = 500;

    for (int i = from; i <= to; i += chunkSize) {
        const int n = qMin(chunkSize, to - i + 1);

        QPolygonF points;
        for (int j = 0; j < n; j++) {
            const QwtPointPolar point = sample(i + j);

            if (isSampleNanOrInf(point))
                continue;

            if (!qwtInsidePole(radialMap, point.radius())) {
                const double r = radialMap.transform(point.radius());
                const double a = azimuthMap.transform(point.azimuth());

                points += qwtPolar2Pos(pole, r, a);
            } else {
                points += pole;
            }
        }

        if (points.size() > 0)
            symbol.drawSymbols(painter, points);
    }
}

/**
 * @brief Get the number of data points
 * @return Number of points
 * @sa setData()
 */
size_t QwtPolarCurve::dataSize() const
{
    return m_series ? m_series->size() : 0;
}

/**
 * @brief Get the icon representing the curve on the legend
 * @param index Index of the legend entry (ignored as there is only one)
 * @param size Icon size
 * @return Icon representing the curve on the legend
 * @sa QwtPolarItem::setLegendIconSize(), QwtPolarItem::legendData()
 */
QwtGraphic QwtPolarCurve::legendIcon(int index, const QSizeF& size) const
{
    Q_UNUSED(index);

    if (size.isEmpty())
        return QwtGraphic();

    QwtGraphic graphic;
    graphic.setDefaultSize(size);
    graphic.setRenderHint(QwtGraphic::RenderPensUnscaled, true);

    QPainter painter(&graphic);
    painter.setRenderHint(QPainter::Antialiasing, testRenderHint(QwtPolarItem::RenderAntialiased));

    QWT_DC(d);

    if (d->legendAttributes == 0) {
        QBrush brush;

        if (style() != QwtPolarCurve::NoCurve) {
            brush = QBrush(pen().color());
        } else if (d->symbol && (d->symbol->style() != QwtSymbol::NoSymbol)) {
            brush = QBrush(d->symbol->pen().color());
        }

        if (brush.style() != Qt::NoBrush) {
            QRectF r(0, 0, size.width(), size.height());
            painter.fillRect(r, brush);
        }
    }

    if (d->legendAttributes & QwtPolarCurve::LegendShowLine) {
        if (pen() != Qt::NoPen) {
            QPen pn = pen();
            pn.setCapStyle(Qt::FlatCap);

            painter.setPen(pn);

            const double y = 0.5 * size.height();
            QwtPainter::drawLine(&painter, 0.0, y, size.width(), y);
        }
    }

    if (d->legendAttributes & QwtPolarCurve::LegendShowSymbol) {
        if (d->symbol) {
            QRectF r(0, 0, size.width(), size.height());
            d->symbol->drawSymbol(&painter, r);
        }
    }

    return graphic;
}

/**
 * @brief Get the bounding interval necessary to display the item
 * @param scaleId Scale index
 * @return Bounding interval
 * @details This interval can be useful for operations like clipping or autoscaling.
 * @sa QwtData::boundingRect()
 */
QwtInterval QwtPolarCurve::boundingInterval(int scaleId) const
{
    if (!m_series || m_series->size() == 0)
        return QwtInterval();

    const QRectF boundingRect = m_series->boundingRect();

    if (scaleId == QwtPolar::ScaleAzimuth)
        return QwtInterval(boundingRect.left(), boundingRect.right());

    if (scaleId == QwtPolar::ScaleRadius)
        return QwtInterval(boundingRect.top(), boundingRect.bottom());

    return QwtInterval();
}
