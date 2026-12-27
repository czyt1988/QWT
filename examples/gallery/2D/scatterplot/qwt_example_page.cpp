/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "Plot.h"

#include <QwtMath>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Scatterplot
{

static inline double randomValue()
{
    // a number between [ 0.0, 1.0 ]
    return ( qwtRand() % 100000 ) / 100000.0;
}

class ScatterPlot : public Plot
{
  public:
    ScatterPlot()
    {
        setTitle( QObject::tr( "Scatter Plot" ) );

        // a million points

        const int numPoints = 100000;

        QPolygonF samples;
        samples.reserve( numPoints );

        for ( int i = 0; i < numPoints; i++ )
        {
            const double x = randomValue() * 24.0 + 1.0;
            const double y = std::log( 10.0 * ( x - 1.0 ) + 1.0 )
                * ( randomValue() * 0.5 + 0.9 );

            samples += QPointF( x, y );
        }

        setSamples( samples );
    }
};

QWidget* createPage( QWidget* parent )
{
    ScatterPlot* plot = new ScatterPlot();
    plot->setParent( parent );
    plot->resize( 800, 600 );
    return plot;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/scatterplot", "Scatter Plot", "Core Plotting",
    "examples/gallery/2D/scatterplot/", QwtExampleFeature::Plot,
    QwtExamples::Scatterplot::createPage, nullptr, nullptr, false )
