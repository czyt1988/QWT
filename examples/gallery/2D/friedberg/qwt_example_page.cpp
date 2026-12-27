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
namespace Friedberg
{

namespace
{
    class MainWindow : public QwtExampleWindow
    {
      public:
        MainWindow( QWidget* parent = NULL )
            : QwtExampleWindow( parent )
        {
            Plot* plot = new Plot();
            setCentralWidget( plot );

            QComboBox* typeBox = new QComboBox();
            typeBox->setObjectName( "typeBox" );
            typeBox->addItem( "Bars" );
            typeBox->addItem( "Tube" );
            typeBox->setCurrentIndex( 1 );
            typeBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

            QToolButton* btnExport = new QToolButton();
            btnExport->setText( "Export" );
            btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
            btnExport->setIconSize( QSize( 20, 20 ) );
            btnExport->setToolButtonStyle( Qt::ToolButtonTextUnderIcon );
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

bool applyVariant( QWidget* page, const QString& variant )
{
    QComboBox* typeBox = page->findChild< QComboBox* >( "typeBox" );
    if ( !typeBox )
        return false;

    if ( variant == QLatin1String( "bar" ) )
        typeBox->setCurrentIndex( 0 );
    else if ( variant == QLatin1String( "tube" ) )
        typeBox->setCurrentIndex( 1 );
    else
        return false;

    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/friedberg", "Friedberg 2007", "Charts",
    "examples/gallery/2D/friedberg/", QwtExampleFeature::Plot,
    QwtExamples::Friedberg::createPage, QwtExamples::Friedberg::applyVariant, nullptr, false )
