/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include <QwtPlot>
#include <QwtLegend>
#include <QwtPlotPanner>
#include <QwtPlotMagnifier>
#include <QwtPlotShapeItem>

#include <QPainterPath>

#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Shapes
{

namespace
{
class ShapeItem : public QwtPlotShapeItem
{
  public:
    ShapeItem()
        : QwtPlotShapeItem( QObject::tr( "Shape" ) )
    {
        setRenderHint( QwtPlotItem::RenderAntialiased, true );
        setRenderTolerance( 1.0 );

        setPen( Qt::yellow );

        QColor c = Qt::darkRed;
        c.setAlpha( 100 );
        setBrush( c );

        setShape( demoShape() );
    }

  private:
    static QPainterPath demoShape()
    {
        const double d = 900.0;
        const QRectF rect( 1.0, 1.0, d, d );

        QPainterPath path;
        //path.setFillRule( Qt::WindingFill );
        path.addEllipse( rect );

        const QRectF rect2 = rect.adjusted( 0.2 * d, 0.3 * d, -0.22 * d, 1.5 * d );
        path.addEllipse( rect2 );

#if 0
        QFont font;
        font.setPointSizeF( 200 );
        QPainterPath textPath;
        textPath.addText( rect.center(), font, QObject::tr( "Shape" ) );

        QTransform transform;
        transform.translate( rect.center().x() - 600, rect.center().y() + 50 );
        transform.rotate( 180.0, Qt::XAxis );

        textPath = transform.map( textPath );

        path.addPath( textPath );
#endif
        return path;
    }
};

class Plot : public QwtPlot
{
  public:
    explicit Plot( QWidget* parent = nullptr )
        : QwtPlot( parent )
    {
        setPalette( QColor( 60, 60, 60 ) );
        canvas()->setPalette( Qt::white );

        // panning with the left mouse button
        ( void ) new QwtPlotPanner( canvas() );

        // zoom in/out with the wheel
        ( void ) new QwtPlotMagnifier( canvas() );

        setTitle( QObject::tr( "Shapes" ) );
        insertLegend( new QwtLegend(), QwtPlot::RightLegend );

        // axes
        using namespace QwtAxis;

        setAxisTitle( XBottom, "x -->" );
        setAxisTitle( YLeft, "y -->" );
#if 0
        setAxisScaleEngine( XBottom, new QwtLog10ScaleEngine );
        setAxisScaleEngine( YLeft, new QwtLog10ScaleEngine );
#endif

        ShapeItem* item = new ShapeItem();
        item->setItemAttribute( QwtPlotItem::Legend, true );
        item->attach( this );
    }
};
}

QWidget* createPage( QWidget* parent )
{
    Plot* plot = new Plot( parent );
    plot->resize( 600, 400 );
    return plot;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/shapes", "Shapes", "Shapes & Symbols",
    "examples/gallery/2D/shapes/", QwtExampleFeature::Plot,
    QwtExamples::Shapes::createPage, nullptr, nullptr, false )
