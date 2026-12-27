/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "BarChart.h"

#include "../../common/qwt_example_window.h"
#include <QToolBar>
#include <QToolButton>
#include <QComboBox>
#include <QIcon>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Distrowatch
{

namespace
{
    class MainWindow : public QwtExampleWindow
    {
      public:
        MainWindow( QWidget* = NULL );

    };
}

MainWindow::MainWindow( QWidget* parent )
    : QwtExampleWindow( parent )
{
    BarChart* chart = new BarChart( this );
    setCentralWidget( chart );

    QToolBar* toolBar = new QToolBar( this );

    QComboBox* orientationBox = new QComboBox( toolBar );
    orientationBox->addItem( "Vertical" );
    orientationBox->addItem( "Horizontal" );
    orientationBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

    QToolButton* btnExport = new QToolButton( toolBar );
    btnExport->setText( "Export" );
    btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
    btnExport->setIconSize( QSize( 20, 20 ) );
    btnExport->setToolButtonStyle( Qt::ToolButtonTextUnderIcon );
    connect( btnExport, SIGNAL(clicked()), chart, SLOT(exportChart()) );

    QToolButton* btnScreenshot = new QToolButton( toolBar );
    btnScreenshot->setText( "Screenshot" );
    btnScreenshot->setIcon( QIcon( ":/icons/camera.svg" ) );
    btnScreenshot->setIconSize( QSize( 20, 20 ) );
    btnScreenshot->setToolButtonStyle( Qt::ToolButtonTextUnderIcon );
    connect( btnScreenshot, SIGNAL(clicked()), chart, SLOT(doScreenShot()) );

    toolBar->addWidget( orientationBox );
    toolBar->addWidget( btnExport );
    toolBar->addWidget( btnScreenshot );
    addToolBar( toolBar );

    chart->setOrientation( orientationBox->currentIndex() );
    connect( orientationBox, SIGNAL(currentIndexChanged(int)),
        chart, SLOT(setOrientation(int)) );
}

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 600, 400 );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/distrowatch", "Distribution Watch", "Charts",
    "examples/gallery/2D/distrowatch/", QwtExampleFeature::Plot,
    QwtExamples::Distrowatch::createPage, nullptr, nullptr, false )
