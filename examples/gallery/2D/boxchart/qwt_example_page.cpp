/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "BoxChart.h"

#include "../../common/qwt_example_window.h"
#include <QToolBar>
#include <QToolButton>
#include <QComboBox>
#include <QIcon>
#include <QLabel>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Boxchart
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
    BoxChart* chart = new BoxChart();
    setCentralWidget( chart );

    QToolBar* toolBar = new QToolBar();

    QLabel* styleLabel = new QLabel( QObject::tr( "Box Style:" ), toolBar );
    toolBar->addWidget( styleLabel );

    QComboBox* styleBox = new QComboBox( toolBar );
    styleBox->addItem( QObject::tr( "Rect" ) );
    styleBox->addItem( QObject::tr( "Diamond" ) );
    styleBox->addItem( QObject::tr( "Notch" ) );
    styleBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );
    toolBar->addWidget( styleBox );

    toolBar->addSeparator();

    QLabel* orientLabel = new QLabel( QObject::tr( "Orientation:" ), toolBar );
    toolBar->addWidget( orientLabel );

    QComboBox* orientationBox = new QComboBox( toolBar );
    orientationBox->addItem( QObject::tr( "Vertical" ) );
    orientationBox->addItem( QObject::tr( "Horizontal" ) );
    orientationBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );
    toolBar->addWidget( orientationBox );

    toolBar->addSeparator();

    QToolButton* btnExport = new QToolButton( toolBar );
    btnExport->setText( QObject::tr( "Export" ) );
    btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
    btnExport->setToolTip( QObject::tr( "Export the box chart as an image" ) );
    connect( btnExport, SIGNAL(clicked()), chart, SLOT(exportChart()) );
    toolBar->addWidget( btnExport );

    addToolBar( toolBar );

    chart->setBoxStyle( styleBox->currentIndex() );
    connect( styleBox, SIGNAL(currentIndexChanged(int)),
        chart, SLOT(setBoxStyle(int)) );

    chart->setOrientation( orientationBox->currentIndex() );
    connect( orientationBox, SIGNAL(currentIndexChanged(int)),
        chart, SLOT(setOrientation(int)) );
}

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 700, 500 );
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/boxchart", "Box Chart", "Charts",
    "examples/gallery/2D/boxchart/", QwtExampleFeature::Plot,
    QwtExamples::Boxchart::createPage, nullptr, nullptr, false )
