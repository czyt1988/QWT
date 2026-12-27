/*****************************************************************************
 * Qwt Polar Examples - Copyright (C) 2008   Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "PlotWindow.h"
#include "Plot.h"

#include "../../common/qwt_example_window.h"
#include <QToolBar>
#include <QToolButton>
#include <QComboBox>
#include <QIcon>
#include <QLabel>

#include <QwtColorMapPreset>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Polarspectrogram
{

namespace
{
    class ToolButton : public QToolButton
    {
      public:
        ToolButton( const QString& text, QWidget* parent = NULL )
            : QToolButton( parent )
        {
            setText( text );
        };
    };

    class MainWindow : public QwtExampleWindow
    {
      public:
        MainWindow( QWidget* = NULL );
    };
}

MainWindow::MainWindow( QWidget* parent )
    : QwtExampleWindow( parent )
{
    PlotWindow* plotWindow = new PlotWindow();
    setCentralWidget( plotWindow );

    ToolButton* btnGrid = new ToolButton( QObject::tr( "Grid" ) );
    btnGrid->setIcon( QIcon( ":/icons/grid.svg" ) );
    btnGrid->setToolTip( QObject::tr( "Show or hide the polar grid" ) );
    btnGrid->setCheckable( true );
    btnGrid->setChecked( true );

    ToolButton* btnExport = new ToolButton( QObject::tr( "Export" ) );
    btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
    btnExport->setToolTip( QObject::tr( "Export the polar spectrogram as a PDF document" ) );
    ToolButton* btnRotate = new ToolButton( QObject::tr( "Rotate" ) );
    btnRotate->setIcon( QIcon( ":/icons/rotate.svg" ) );
    btnRotate->setToolTip( QObject::tr( "Rotate the spectrogram by 90 degrees" ) );
    ToolButton* btnMirror = new ToolButton( QObject::tr( "Mirror" ) );
    btnMirror->setIcon( QIcon( ":/icons/mirror.svg" ) );
    btnMirror->setToolTip( QObject::tr( "Mirror the spectrogram" ) );

    QComboBox* themeBox = new QComboBox();
    for ( const QString& name : QwtColorMapPreset::availablePresets() )
        themeBox->addItem( name, name );
    themeBox->setCurrentIndex( 0 );

    QToolBar* toolBar = new QToolBar();

    toolBar->addWidget( btnExport );
    toolBar->addWidget( btnGrid );
    toolBar->addWidget( btnRotate );
    toolBar->addWidget( btnMirror );
    toolBar->addWidget( new QLabel( QObject::tr( "  Theme " ) ) );
    toolBar->addWidget( themeBox );

    addToolBar( toolBar );

    Plot* plot = plotWindow->plot();

    connect( btnExport, SIGNAL(clicked()), plot, SLOT(exportDocument()) );
    connect( btnGrid, SIGNAL(toggled(bool)), plot, SLOT(showGrid(bool)) );
    connect( btnRotate, SIGNAL(clicked()), plot, SLOT(rotate()) );
    connect( btnMirror, SIGNAL(clicked()), plot, SLOT(mirror()) );

    QObject::connect( themeBox, QOverload< int >::of( &QComboBox::currentIndexChanged ),
        plotWindow, [themeBox, plotWindow]( int ) {
            plotWindow->setColorMapPreset( themeBox->currentData().toString() );
        } );
}

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 700, 600 );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/polarspectrogram", "Polar Spectrogram", "Polar",
    "examples/gallery/2D/polarspectrogram/", QwtExampleFeature::Polar,
    QwtExamples::Polarspectrogram::createPage, nullptr, nullptr, false )
