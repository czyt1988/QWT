/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Legends
{

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 700, 500 );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/legends", "Legends", "Charts",
    "examples/gallery/2D/legends/", QwtExampleFeature::Plot,
    QwtExamples::Legends::createPage, nullptr, nullptr, false )
