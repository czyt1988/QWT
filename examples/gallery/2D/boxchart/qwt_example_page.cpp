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

    QLabel* styleLabel = new QLabel( "Box Style:", toolBar );
    toolBar->addWidget( styleLabel );

    QComboBox* styleBox = new QComboBox( toolBar );
    styleBox->addItem( "Rect" );
    styleBox->addItem( "Diamond" );
    styleBox->addItem( "Notch" );
    styleBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );
    toolBar->addWidget( styleBox );

    toolBar->addSeparator();

    QLabel* orientLabel = new QLabel( "Orientation:", toolBar );
    toolBar->addWidget( orientLabel );

    QComboBox* orientationBox = new QComboBox( toolBar );
    orientationBox->addItem( "Vertical" );
    orientationBox->addItem( "Horizontal" );
    orientationBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );
    toolBar->addWidget( orientationBox );

    toolBar->addSeparator();

    QToolButton* btnExport = new QToolButton( toolBar );
    btnExport->setText( "Export" );
    btnExport->setIcon( QIcon( ":/icons/export.svg" ) );
    btnExport->setIconSize( QSize( 20, 20 ) );
    btnExport->setToolButtonStyle( Qt::ToolButtonTextUnderIcon );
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
