/*****************************************************************************
 * Qwt Examples
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Bode
{

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 540, 400 );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/bode", "Bode Plot", "Data & Analysis",
    "examples/gallery/2D/bode/", QwtExampleFeature::Plot | QwtExampleFeature::Widgets,
    QwtExamples::Bode::createPage, nullptr, nullptr, false )
