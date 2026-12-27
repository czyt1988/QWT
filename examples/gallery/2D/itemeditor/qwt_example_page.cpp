/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "Plot.h"

#include "../../common/qwt_example_window.h"
#include <QToolBar>
#include <QToolButton>
#include <QComboBox>
#include <QIcon>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Itemeditor
{

namespace
{
    class MainWindow : public QwtExampleWindow
    {
      public:
        MainWindow( QWidget* parent = nullptr )
            : QwtExampleWindow( parent )
        {
            Plot* plot = new Plot( this );
            setCentralWidget( plot );

            QToolBar* toolBar = new QToolBar( this );

            QComboBox* modeBox = new QComboBox( toolBar );
            modeBox->addItem( QObject::tr( "No Mask" ) );
            modeBox->addItem( QObject::tr( "Mask" ) );
            modeBox->addItem( QObject::tr( "Alpha Mask" ) );
            modeBox->addItem( QObject::tr( "Alpha Mask/Redraw" ) );
            modeBox->addItem( QObject::tr( "Alpha Mask/Copy Mask" ) );
            modeBox->setCurrentIndex( 1 );
            modeBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

            connect( modeBox, SIGNAL(currentIndexChanged(int)),
                plot, SLOT(setMode(int)) );

            QToolButton* btnExport = new QToolButton( toolBar );
            btnExport->setText( QObject::tr( "Export" ) );
            btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
            btnExport->setToolTip( QObject::tr( "Export the plot as an image" ) );
            connect( btnExport, SIGNAL(clicked()), plot, SLOT(exportPlot()) );

            toolBar->addWidget( modeBox );
            toolBar->addWidget( btnExport );
            addToolBar( toolBar );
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
    "2d/itemeditor", "Item Editor", "Editing & Interaction",
    "examples/gallery/2D/itemeditor/", QwtExampleFeature::Plot,
    QwtExamples::Itemeditor::createPage, nullptr, nullptr, false )
