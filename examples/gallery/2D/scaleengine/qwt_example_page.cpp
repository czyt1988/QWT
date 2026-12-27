/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Scaleengine
{

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 800, 600 );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/scaleengine", "Scale Engine", "Axes & Scales",
    "examples/gallery/2D/scaleengine/", QwtExampleFeature::Plot,
    QwtExamples::Scaleengine::createPage, nullptr, nullptr, false )
