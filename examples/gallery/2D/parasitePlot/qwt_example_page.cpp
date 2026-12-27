/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace ParasitePlot
{

QWidget* createPage(QWidget* parent)
{
    MainWindow* window = new MainWindow(parent);
    window->setWindowTitle("Qwt Parasite Plot Example");
    window->resize(1200, 800);
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/parasiteplot", "Parasite Plot", "Data & Analysis",
    "examples/gallery/2D/parasitePlot/", QwtExampleFeature::Plot,
    QwtExamples::ParasitePlot::createPage, nullptr, nullptr, false )
