/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "MainWindow.h"

#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace TicksInside
{

QWidget* createPage(QWidget* parent)
{
    MainWindow* mainWindow = new MainWindow(parent);
    mainWindow->resize(800, 600);
    return mainWindow;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/ticks_inside", "Ticks Inside", "Editing & Interaction",
    "examples/gallery/2D/ticks_inside/", QwtExampleFeature::Plot,
    QwtExamples::TicksInside::createPage, nullptr, nullptr, false )
