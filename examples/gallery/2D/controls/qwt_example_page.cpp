/*****************************************************************************
 * Qwt Examples
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "SliderTab.h"
#include "WheelTab.h"
#include "KnobTab.h"
#include "DialTab.h"

#include <QTabWidget>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Controls
{

namespace
{
    class TabWidget : public QTabWidget
    {
      public:
        TabWidget()
        {
            SliderTab* sliderTab = new SliderTab();
            sliderTab->setAutoFillBackground( true );
            sliderTab->setPalette( QColor( "DimGray" ) );

            WheelTab* wheelTab = new WheelTab();
            wheelTab->setAutoFillBackground( true );
            wheelTab->setPalette( QColor( "Silver" ) );

            KnobTab* knobTab = new KnobTab();
            knobTab->setAutoFillBackground( true );
            knobTab->setPalette( Qt::darkGray );

            DialTab* dialTab = new DialTab();
            dialTab->setAutoFillBackground( true );
            dialTab->setPalette( Qt::darkGray );

            addTab( sliderTab, QObject::tr( "Slider" ) );
            addTab( wheelTab, QObject::tr( "Wheel/Thermo" ) );
            addTab( knobTab, QObject::tr( "Knob" ) );
            addTab( dialTab, QObject::tr( "Dial" ) );
        }
    };
}

QWidget* createPage( QWidget* parent )
{
    TabWidget* tabWidget = new TabWidget();
    tabWidget->setParent( parent );
    tabWidget->resize( 800, 600 );
    return tabWidget;
}

bool applyVariant( QWidget* page, const QString& variant )
{
    QTabWidget* tabWidget = qobject_cast< QTabWidget* >( page );
    if ( !tabWidget )
        return false;

    if ( variant == QLatin1String( "sliders" ) )
        tabWidget->setCurrentIndex( 0 );
    else if ( variant == QLatin1String( "wheel-thermo" ) )
        tabWidget->setCurrentIndex( 1 );
    else if ( variant == QLatin1String( "knob" ) )
        tabWidget->setCurrentIndex( 2 );
    else if ( variant == QLatin1String( "dial" ) )
        tabWidget->setCurrentIndex( 3 );
    else
        return false;

    return true;
}


}
}

QWT_EXAMPLE_PAGE(
    "2d/controls", "Controls", "Instruments & Controls",
    "examples/gallery/2D/controls/", QwtExampleFeature::Widgets,
    QwtExamples::Controls::createPage, QwtExamples::Controls::applyVariant, nullptr, false )
