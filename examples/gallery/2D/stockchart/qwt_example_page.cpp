/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "Plot.h"

#include "../../common/qwt_example_window.h"
#include <QComboBox>
#include <QToolBar>
#include <QToolButton>
#include <QIcon>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Stockchart
{

namespace
{
    class MainWindow : public QwtExampleWindow
    {
      public:
        MainWindow( QWidget* parent = NULL )
            : QwtExampleWindow( parent )
        {
            Plot* plot = new Plot( this );
            setCentralWidget( plot );

            QComboBox* typeBox = new QComboBox();
            typeBox->addItem( QObject::tr( "Bars" ) );
            typeBox->addItem( QObject::tr( "CandleSticks" ) );
            typeBox->setCurrentIndex( 1 );
            typeBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

            QToolButton* btnExport = new QToolButton();
            btnExport->setText( QObject::tr( "Export" ) );
            btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
            btnExport->setToolTip( QObject::tr( "Export the stock chart as an image" ) );
            connect( btnExport, SIGNAL(clicked()), plot, SLOT(exportPlot()) );

            QToolBar* toolBar = new QToolBar();
            toolBar->addWidget( typeBox );
            toolBar->addWidget( btnExport );
            addToolBar( toolBar );

            plot->setMode( typeBox->currentIndex() );
            connect( typeBox, SIGNAL(currentIndexChanged(int)),
                plot, SLOT(setMode(int)) );
        }
    };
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
    "2d/stockchart", "Stock Chart", "Charts",
    "examples/gallery/2D/stockchart/", QwtExampleFeature::Plot,
    QwtExamples::Stockchart::createPage, nullptr, nullptr, false )
