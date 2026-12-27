/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Realtime
{

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow();
    window->setParent( parent );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/realtime", "Realtime Plot", "Realtime & Animation",
    "examples/gallery/2D/realtime/", QwtExampleFeature::Plot,
    QwtExamples::Realtime::createPage, nullptr, nullptr, true )
