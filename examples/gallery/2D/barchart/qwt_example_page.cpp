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
namespace Barchart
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
    BarChart* chart = new BarChart();
    setCentralWidget( chart );

    QToolBar* toolBar = new QToolBar();

    QComboBox* typeBox = new QComboBox( toolBar );
    typeBox->setObjectName( "chartTypeBox" );
    typeBox->addItem( QObject::tr( "Grouped" ) );
    typeBox->addItem( QObject::tr( "Stacked" ) );
    typeBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

    QComboBox* orientationBox = new QComboBox( toolBar );
    orientationBox->addItem( QObject::tr( "Vertical" ) );
    orientationBox->addItem( QObject::tr( "Horizontal" ) );
    orientationBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

    QToolButton* btnExport = new QToolButton( toolBar );
    btnExport->setText( QObject::tr( "Export" ) );
    btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
    btnExport->setToolTip( QObject::tr( "Export the bar chart as an image" ) );
    connect( btnExport, SIGNAL(clicked()), chart, SLOT(exportChart()) );

    toolBar->addWidget( typeBox );
    toolBar->addWidget( orientationBox );
    toolBar->addWidget( btnExport );
    addToolBar( toolBar );

    chart->setMode( typeBox->currentIndex() );
    connect( typeBox, SIGNAL(currentIndexChanged(int)),
        chart, SLOT(setMode(int)) );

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

bool applyVariant( QWidget* page, const QString& variant )
{
    QComboBox* typeBox = page->findChild< QComboBox* >( "chartTypeBox" );
    if ( !typeBox )
        return false;

    if ( variant == QLatin1String( "grouped" ) )
        typeBox->setCurrentIndex( 0 );
    else if ( variant == QLatin1String( "stacked" ) )
        typeBox->setCurrentIndex( 1 );
    else
        return false;

    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/barchart", "Bar Chart", "Charts",
    "examples/gallery/2D/barchart/", QwtExampleFeature::Plot,
    QwtExamples::Barchart::createPage, QwtExamples::Barchart::applyVariant, nullptr, false )
