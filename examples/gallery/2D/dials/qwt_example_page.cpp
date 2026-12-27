/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "CompassGrid.h"
#include "CockpitGrid.h"

#include <QTabWidget>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Dials
{

QWidget* createPage( QWidget* parent )
{
    QTabWidget* tabWidget = new QTabWidget( parent );
    tabWidget->addTab( new CompassGrid, "Compass" );
    tabWidget->addTab( new CockpitGrid, "Cockpit" );
    return tabWidget;
}

bool applyVariant( QWidget* page, const QString& variant )
{
    QTabWidget* tabWidget = qobject_cast< QTabWidget* >( page );
    if ( !tabWidget )
        return false;

    if ( variant == QLatin1String( "compass" ) )
        tabWidget->setCurrentIndex( 0 );
    else if ( variant == QLatin1String( "cockpit" ) )
        tabWidget->setCurrentIndex( 1 );
    else
        return false;

    return true;
}


}
}

QWT_EXAMPLE_PAGE(
    "2d/dials", "Dials", "Instruments & Controls",
    "examples/gallery/2D/dials/", QwtExampleFeature::Widgets,
    QwtExamples::Dials::createPage, QwtExamples::Dials::applyVariant, nullptr, false )
