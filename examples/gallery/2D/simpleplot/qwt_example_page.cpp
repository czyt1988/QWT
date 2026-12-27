/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include <QwtPlot>
#include <QwtPlotCurve>
#include <QwtPlotGrid>
#include <QwtSymbol>
#include <QwtLegend>

#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Simpleplot
{

QWidget* createPage( QWidget* parent )
{
    QwtPlot* plot = new QwtPlot( parent );
    plot->setTitle( QObject::tr( "Plot Demo" ) );
    plot->setCanvasBackground( Qt::white );
    plot->setAxisScale( QwtAxis::YLeft, 0.0, 10.0 );
    plot->insertLegend( new QwtLegend() );

    QwtPlotGrid* grid = new QwtPlotGrid();
    grid->attach( plot );

    QwtPlotCurve* curve = new QwtPlotCurve();
    curve->setTitle( QObject::tr( "Some Points" ) );
    curve->setPen( QColor("#1f77b4"), 2.5 ),
    curve->setRenderHint( QwtPlotItem::RenderAntialiased, true );

    QwtSymbol* symbol = new QwtSymbol( QwtSymbol::Ellipse,
        QBrush( QColor("#ff7f0e") ), QPen( QColor("#d62728"), 2 ), QSize( 8, 8 ) );
    curve->setSymbol( symbol );

    QPolygonF points;
    points << QPointF( 0.0, 4.4 ) << QPointF( 1.0, 3.0 )
           << QPointF( 2.0, 4.5 ) << QPointF( 3.0, 6.8 )
           << QPointF( 4.0, 7.9 ) << QPointF( 5.0, 7.1 );
    curve->setSamples( points );

    curve->attach( plot );

    plot->resize( 600, 400 );
    return plot;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/simpleplot", "Simple Plot", "Core Plotting",
    "examples/gallery/2D/simpleplot/", QwtExampleFeature::Plot,
    QwtExamples::Simpleplot::createPage, nullptr, nullptr, false )
