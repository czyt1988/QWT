/*****************************************************************************
 * Qwt Polar Examples - Copyright (C) 2008   Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "PlotBox.h"

#include <QIcon>
#include <QToolBar>
#include <QToolButton>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Polardemo
{

namespace
{
    class MainWindow : public QwtExampleWindow
    {
      public:
        MainWindow()
        {
            PlotBox* plotBox = new PlotBox( this );
            setCentralWidget( plotBox );

            QToolButton* btnZoom = new QToolButton();

            const QString zoomHelp = QObject::tr(
                "Use the wheel to zoom in/out.\n"
                "When the plot is zoomed in,\n"
                "use the left mouse button to move it." );

            btnZoom->setText( QObject::tr( "Zoom" ) );
            btnZoom->setIcon( QIcon( ":/icons/zoom.svg" ) );
            btnZoom->setToolTip( zoomHelp );
            btnZoom->setCheckable( true );
            connect( btnZoom, SIGNAL(toggled(bool)),
                plotBox, SLOT(enableZoomMode(bool)) );

            QToolButton* btnPrint = new QToolButton();
            btnPrint->setText( QObject::tr( "Print" ) );
            btnPrint->setIcon( QIcon( ":/icons/print.svg" ) );
            btnPrint->setToolTip( QObject::tr( "Print the polar plot" ) );
            connect( btnPrint, SIGNAL(clicked()),
                plotBox, SLOT(printDocument()) );

            QToolButton* btnExport = new QToolButton();
            btnExport->setText( QObject::tr( "Export" ) );
            btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
            btnExport->setToolTip( QObject::tr( "Export the polar plot as a PDF document" ) );

            QToolBar* toolBar = new QToolBar();
            toolBar->addWidget( btnZoom );
            toolBar->addWidget( btnPrint );
            toolBar->addWidget( btnExport );

            connect( btnExport, SIGNAL(clicked()),
                plotBox, SLOT(exportDocument()) );

            addToolBar( toolBar );
        }
    };
}

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow();
    window->setParent( parent );
    window->resize( 800, 600 );
    return window;
}


}
}

QWT_EXAMPLE_PAGE(
    "2d/polardemo", "Polar Plot", "Polar",
    "examples/gallery/2D/polardemo/", QwtExampleFeature::Polar,
    QwtExamples::Polardemo::createPage, nullptr, nullptr, false )
