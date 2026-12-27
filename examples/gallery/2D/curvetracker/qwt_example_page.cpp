/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "Plot.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Curvetracker
{

QWidget* createPage( QWidget* parent )
{
    Plot* plot = new Plot( parent );
    plot->resize( 600, 400 );
    return plot;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/curvetracker", "Curve Tracker", "Editing & Interaction",
    "examples/gallery/2D/curvetracker/", QwtExampleFeature::Plot,
    QwtExamples::Curvetracker::createPage, nullptr, nullptr, false )
