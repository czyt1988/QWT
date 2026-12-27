/*****************************************************************************
 * Qwt Examples
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "Plot.h"
#include "../../common/qwt_example_page.h"
#include <QwtPlotOpenGLCanvas>

namespace QwtExamples
{
namespace Animation
{

typedef QwtPlotOpenGLCanvas Canvas;

namespace
{
    class AminatedPlot : public Plot
    {
      public:
        AminatedPlot()
        {
            Canvas* canvas = new Canvas();
            canvas->setPaintAttribute( Canvas::BackingStore, false );
            canvas->setFrameStyle( QFrame::NoFrame );

            setCanvas( canvas );
            setCanvasBackground( QColor( 30, 30, 50 ) );
        }
    };
}

QWidget* createPage( QWidget* parent )
{
    AminatedPlot* plot = new AminatedPlot();
    plot->setParent( parent );
    plot->resize( 400, 400 );
    return plot;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/animation", "Animated Curves", "Realtime & Animation",
    "examples/gallery/2D/animation/", QwtExampleFeature::Plot | QwtExampleFeature::OpenGL,
    QwtExamples::Animation::createPage, nullptr, nullptr, true )
