/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "CpuPlot.h"

#include <QLayout>
#include <QLabel>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Cpuplot
{

QWidget* createPage( QWidget* parent )
{
    QWidget* vBox = new QWidget( parent );
    vBox->setWindowTitle( QObject::tr( "Cpu Plot" ) );

    CpuPlot* plot = new CpuPlot( vBox );
    plot->setTitle( QObject::tr( "History" ) );

    const int margin = 5;
    plot->setContentsMargins( margin, margin, margin, margin );

    QString info( QObject::tr( "Press the legend to en/disable a curve" ) );

    QLabel* label = new QLabel( info, vBox );

    QVBoxLayout* layout = new QVBoxLayout( vBox );
    layout->addWidget( plot );
    layout->addWidget( label );

    vBox->resize( 600, 400 );
    return vBox;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/cpuplot", "CPU Plot", "Realtime & Animation",
    "examples/gallery/2D/cpuplot/", QwtExampleFeature::Plot,
    QwtExamples::Cpuplot::createPage, nullptr, nullptr, false )
