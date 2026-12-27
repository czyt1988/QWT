/*****************************************************************************
* Qwt Examples - Copyright (C) 2002 Uwe Rathmann
* This file may be used under the terms of the 3-clause BSD License
*****************************************************************************/

#include "Plot.h"

#include "../../common/qwt_example_window.h"
#include <QToolBar>
#include <QStatusBar>
#include <QToolButton>
#include <QComboBox>
#include <QIcon>
#include <QSlider>
#include <QLabel>
#include <QCheckBox>
#include <QVariant>

#include <QwtColorMapPreset>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Spectrogram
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
    Plot* plot = new Plot();
    plot->setContentsMargins( 0, 5, 0, 10 );

    setCentralWidget( plot );

#ifndef QT_NO_PRINTER
    QToolButton* btnPrint = new QToolButton();
    btnPrint->setText( QObject::tr( "Print" ) );
    btnPrint->setIcon( QIcon( ":/icons/print.svg" ) );
    btnPrint->setToolTip( QObject::tr( "Print the spectrogram" ) );
    connect( btnPrint, SIGNAL(clicked()), plot, SLOT(printPlot()) );
#endif

    QComboBox* mapBox = new QComboBox();
    mapBox->setSizePolicy( QSizePolicy::Fixed, QSizePolicy::Fixed );

    // Modern scientific colormap presets (stored as QString in itemData)
    for ( const QString& name : QwtColorMapPreset::availablePresets() )
        mapBox->addItem( name, name );

    mapBox->insertSeparator( mapBox->count() );

    // Classic Qwt colormap types (stored as int in itemData)
    mapBox->addItem( QObject::tr( "RGB" ), Plot::RGBMap );
    mapBox->addItem( QObject::tr( "Hue" ), Plot::HueMap );
    mapBox->addItem( QObject::tr( "Saturation" ), Plot::SaturationMap );
    mapBox->addItem( QObject::tr( "Value" ), Plot::ValueMap );
    mapBox->addItem( QObject::tr( "Sat.+Value" ), Plot::SVMap );
    mapBox->addItem( QObject::tr( "Alpha" ), Plot::AlphaMap );

    mapBox->setCurrentIndex( 0 );

    QObject::connect( mapBox, QOverload< int >::of( &QComboBox::currentIndexChanged ),
        plot, [mapBox, plot]( int ) {
            const QVariant data = mapBox->currentData();
            if ( data.userType() == QMetaType::QString )
                plot->setColorMapPreset( data.toString() );
            else
                plot->setColorMap( data.toInt() );
        } );


    QComboBox* colorTableBox = new QComboBox();
    colorTableBox->addItem( QObject::tr( "None" ) );
    colorTableBox->addItem( "256" );
    colorTableBox->addItem( "1024" );
    colorTableBox->addItem( "16384" );
    connect( colorTableBox, SIGNAL(currentIndexChanged(int)),
        plot, SLOT(setColorTableSize(int)) );

    QSlider* slider = new QSlider( Qt::Horizontal );
    slider->setRange( 0, 255 );
    slider->setValue( 255 );
    connect( slider, SIGNAL(valueChanged(int)), plot, SLOT(setAlpha(int)) );

    QCheckBox* btnSpectrogram = new QCheckBox( QObject::tr( "Spectrogram" ) );
    btnSpectrogram->setChecked( true );
    connect( btnSpectrogram, SIGNAL(toggled(bool)),
        plot, SLOT(showSpectrogram(bool)) );

    QCheckBox* btnContour = new QCheckBox( QObject::tr( "Contour" ) );
    btnContour->setObjectName( "contourCheckBox" );
    btnContour->setChecked( false );
    connect( btnContour, SIGNAL(toggled(bool)),
        plot, SLOT(showContour(bool)) );

    QToolBar* toolBar = new QToolBar();

#ifndef QT_NO_PRINTER
    toolBar->addWidget( btnPrint );
    toolBar->addSeparator();
#endif
    toolBar->addWidget( new QLabel(QObject::tr( "Color Map " ) ) );
    toolBar->addWidget( mapBox );

    toolBar->addWidget( new QLabel(QObject::tr( "Table " ) ) );
    toolBar->addWidget( colorTableBox );

    toolBar->addWidget( new QLabel( QObject::tr( " Opacity " ) ) );
    toolBar->addWidget( slider );

    toolBar->addWidget( new QLabel("   " ) );
    toolBar->addWidget( btnSpectrogram );
    toolBar->addWidget( btnContour );

    addToolBar( toolBar );

    connect( plot, SIGNAL(rendered(const QString&)),
        statusBar(), SLOT(showMessage(const QString&)),
        Qt::QueuedConnection );

}

QWidget* createPage( QWidget* parent )
{
    MainWindow* window = new MainWindow( parent );
    window->resize( 600, 400 );
    return window;
}

bool applyVariant( QWidget* page, const QString& variant )
{
    if ( variant != QLatin1String( "contour" ) )
        return false;

    QCheckBox* btnContour = page->findChild< QCheckBox* >( "contourCheckBox" );
    if ( !btnContour )
        return false;

    btnContour->setChecked( true );
    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/spectrogram", "Spectrogram", "Data & Analysis",
    "examples/gallery/2D/spectrogram/", QwtExampleFeature::Plot,
    QwtExamples::Spectrogram::createPage, QwtExamples::Spectrogram::applyVariant, nullptr, false )
