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
#include <QTabWidget>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Splineeditor
{

namespace
{
    class ToolButton : public QToolButton
    {
      public:
        ToolButton( const QString& text, const char* iconPath )
        {
            setText( text );
            setIcon( QIcon( iconPath ) );
        }
    };

    class PlotTab : public QwtExampleWindow
    {
      public:
        PlotTab( bool parametric,  QWidget* parent )
            : QwtExampleWindow( parent )
        {
            Plot* plot = new Plot( parametric, this );
            setCentralWidget( plot );

            QToolBar* toolBar = new QToolBar();

#ifndef QT_NO_PRINTER
            ToolButton* btnPrint = new ToolButton( QObject::tr( "Print" ), ":/icons/print.svg" );
            btnPrint->setToolTip( QObject::tr( "Print the spline plot" ) );
            toolBar->addWidget( btnPrint );
            QObject::connect( btnPrint, SIGNAL(clicked()),
                plot, SLOT(printPlot()) );
#endif

            ToolButton* btnOverlay = new ToolButton( QObject::tr( "Overlay" ), ":/icons/overlay.svg" );
            btnOverlay->setCheckable( true );
            btnOverlay->setToolTip( QObject::tr( "Overlay the curve and its control points" ) );
            toolBar->addWidget( btnOverlay );
            QObject::connect( btnOverlay, SIGNAL(toggled(bool)),
                plot, SLOT(setOverlaying(bool)) );

            if ( parametric )
            {
                QComboBox* parameterBox = new QComboBox();

                parameterBox->addItem( QObject::tr( "Uniform" ) );
                parameterBox->addItem( QObject::tr( "Centripetral" ) );
                parameterBox->addItem( QObject::tr( "Chordal" ) );
                parameterBox->addItem( QObject::tr( "Manhattan" ) );
                toolBar->addWidget( parameterBox );
#if QT_VERSION >= 0x060000
                connect( parameterBox, SIGNAL(textActivated(const QString&)),
                    plot, SLOT(setParametric(const QString&)) );
#else
                connect( parameterBox, SIGNAL(activated(const QString&)),
                    plot, SLOT(setParametric(const QString&)) );
#endif

                parameterBox->setCurrentIndex( 2 ); // chordal
                plot->setParametric( parameterBox->currentText() );

                ToolButton* btnClosed = new ToolButton( QObject::tr( "Closed" ), ":/icons/closed.svg" );
                btnClosed->setCheckable( true );
                btnClosed->setToolTip( QObject::tr( "Close the spline curve" ) );
                toolBar->addWidget( btnClosed );
                QObject::connect( btnClosed, SIGNAL(toggled(bool)),
                    plot, SLOT(setClosed(bool)) );
            }

            QComboBox* boundaryBox = new QComboBox();

            boundaryBox->addItem( QObject::tr( "Natural" ) );
            boundaryBox->addItem( QObject::tr( "Linear Runout" ) );
            boundaryBox->addItem( QObject::tr( "Parabolic Runout" ) );
            boundaryBox->addItem( QObject::tr( "Cubic Runout" ) );
            boundaryBox->addItem( QObject::tr( "Not a Knot" ) );

            toolBar->addWidget( boundaryBox );
#if QT_VERSION >= 0x060000
            connect( boundaryBox, SIGNAL(textActivated(const QString&)),
                plot, SLOT(setBoundaryCondition(const QString&)) );
#else
            connect( boundaryBox, SIGNAL(activated(const QString&)),
                plot, SLOT(setBoundaryCondition(const QString&)) );
#endif

            addToolBar( toolBar );
        }
    };
}

QWidget* createPage( QWidget* parent )
{
    QTabWidget* tabWidget = new QTabWidget( parent );
    tabWidget->addTab( new PlotTab( false, tabWidget ), QObject::tr( "Non Parametric" ) );
    tabWidget->addTab( new PlotTab( true, tabWidget ), QObject::tr( "Parametric" ) );
    tabWidget->resize( 800, 600 );
    return tabWidget;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/splineeditor", "Spline Editor", "Editing & Interaction",
    "examples/gallery/2D/splineeditor/", QwtExampleFeature::Plot | QwtExampleFeature::Widgets,
    QwtExamples::Splineeditor::createPage, nullptr, nullptr, false )
