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
#include <QLabel>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Rasterview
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

            QToolBar* toolBar = new QToolBar( this );

            QComboBox* rasterBox = new QComboBox( toolBar );
            rasterBox->addItem( "Wikipedia" );

            toolBar->addWidget( new QLabel( "Data ", toolBar ) );
            toolBar->addWidget( rasterBox );
            toolBar->addSeparator();

            QComboBox* modeBox = new QComboBox( toolBar );
            modeBox->setObjectName( "resampleModeBox" );
            modeBox->addItem( "Nearest Neighbour" );
            modeBox->addItem( "Bilinear Interpolation" );
            modeBox->addItem( "Bicubic Interpolation" );

            toolBar->addWidget( new QLabel( "Resampling ", toolBar ) );
            toolBar->addWidget( modeBox );

            toolBar->addSeparator();

            QToolButton* btnExport = new QToolButton( toolBar );
            btnExport->setText( "Export" );
            btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
            btnExport->setIconSize( QSize( 20, 20 ) );
            btnExport->setToolButtonStyle( Qt::ToolButtonTextUnderIcon );
            toolBar->addWidget( btnExport );

            addToolBar( toolBar );

            connect( modeBox, SIGNAL(activated(int)), plot, SLOT(setResampleMode(int)) );
            connect( btnExport, SIGNAL(clicked()), plot, SLOT(exportPlot()) );

        }
    };
}

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 600, 400 );
    return window;
}

bool applyVariant( QWidget* page, const QString& variant )
{
    Plot* plot = page->findChild< Plot* >();
    QComboBox* modeBox = page->findChild< QComboBox* >( "resampleModeBox" );
    if ( !plot || !modeBox )
        return false;

    int mode = -1;
    if ( variant == QLatin1String( "nearest" ) )
        mode = 0;
    else if ( variant == QLatin1String( "bilinear" ) )
        mode = 1;
    else if ( variant == QLatin1String( "bicubic" ) )
        mode = 2;
    else
        return false;

    modeBox->setCurrentIndex( mode );
    plot->setResampleMode( mode );
    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/rasterview", "Raster View", "Data & Analysis",
    "examples/gallery/2D/rasterview/", QwtExampleFeature::Plot,
    QwtExamples::Rasterview::createPage, QwtExamples::Rasterview::applyVariant, nullptr, false )
