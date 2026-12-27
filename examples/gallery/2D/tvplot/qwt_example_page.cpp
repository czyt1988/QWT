/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "TVPlot.h"

#include "../../common/qwt_example_window.h"
#include <QToolBar>
#include <QToolButton>
#include <QComboBox>
#include <QIcon>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Tvplot
{

namespace
{
    class MainWindow : public QwtExampleWindow
    {
      public:
        MainWindow()
        {
            TVPlot* plot = new TVPlot();
            setCentralWidget( plot );

            QComboBox* typeBox = new QComboBox();
            typeBox->addItem( QObject::tr( "Outline" ) );
            typeBox->addItem( QObject::tr( "Columns" ) );
            typeBox->addItem( QObject::tr( "Lines" ) );
            typeBox->addItem( QObject::tr( "Column Symbol" ) );
            typeBox->setCurrentIndex( typeBox->count() - 1 );
            typeBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

            QToolButton* btnExport = new QToolButton();
            btnExport->setText( QObject::tr( "Export" ) );
            btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
            btnExport->setToolTip( QObject::tr( "Export the plot as an image" ) );
            connect( btnExport, SIGNAL(clicked()), plot, SLOT(exportPlot()) );

            QToolBar* toolBar = new QToolBar( this );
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
    MainWindow* window = new MainWindow();
    window->setParent( parent );
    window->resize( 600, 400 );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/tvplot", "TV Plot", "Charts",
    "examples/gallery/2D/tvplot/", QwtExampleFeature::Plot,
    QwtExamples::Tvplot::createPage, nullptr, nullptr, false )
