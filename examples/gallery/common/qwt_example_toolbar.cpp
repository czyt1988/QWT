/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "qwt_example_toolbar.h"

#include <QAction>
#include <QComboBox>
#include <QToolBar>
#include <QToolButton>

/*!
  @brief Return the icon size that matches the height of a combo box
  @param context Widget that supplies style and font, may be nullptr
  @return Square icon size in device independent pixels

  A probe combo box is polished with the same style and font as the toolbar,
  so the result follows the platform theme and the screen scaling without
  hard coded pixel values.
 */
QSize QwtExampleUi::controlIconSize( const QWidget* context )
{
    QComboBox probe;

    if ( context ) {
        probe.setFont( context->font() );
        if ( context->style() )
            probe.setStyle( context->style() );
        probe.setPalette( context->palette() );
    }

    probe.addItem( QStringLiteral( "..." ) );
    probe.ensurePolished();

    const int extent = qBound( 16, probe.sizeHint().height(), 64 );
    return QSize( extent, extent );
}

/*!
  @brief Apply the shared presentation rules to a toolbar
  @param toolBar Toolbar to unify, may be nullptr

  Widget based tool buttons ( added with QToolBar::addWidget() ) are not
  covered by QToolBar::setToolButtonStyle(), so they are updated explicitly.
 */
void QwtExampleUi::polishToolBar( QToolBar* toolBar )
{
    if ( !toolBar )
        return;

    const QSize iconSize = controlIconSize( toolBar );
    toolBar->setIconSize( iconSize );

    bool hasIconButtons = false;
    const QList< QAction* > actions = toolBar->actions();
    for ( QAction* action : actions ) {
        if ( action && !action->icon().isNull() ) {
            hasIconButtons = true;
            break;
        }
    }

    const QList< QToolButton* > buttons =
        toolBar->findChildren< QToolButton* >( QString(), Qt::FindDirectChildrenOnly );

    for ( QToolButton* button : buttons ) {
        if ( button->objectName() == QLatin1String( "qt_toolbar_ext_button" ) )
            continue;

        if ( button->icon().isNull() )
            continue;

        hasIconButtons = true;
        button->setIconSize( iconSize );
        button->setToolButtonStyle( Qt::ToolButtonIconOnly );
        if ( button->toolTip().isEmpty() )
            button->setToolTip( button->text() );
        if ( button->accessibleName().isEmpty() )
            button->setAccessibleName( button->text() );
    }

    // Toolbars made of text-only buttons ( for example converted menu bars )
    // keep their text style; only toolbars with icon buttons become icon-only.
    if ( hasIconButtons )
        toolBar->setToolButtonStyle( Qt::ToolButtonIconOnly );
}

/*!
  @brief Create an icon-only tool button following the toolbar rules
  @param toolBar Toolbar that owns the button and receives it
  @param icon Button icon
  @param text Short action text, used as accessible name and tooltip fallback
  @param toolTip Descriptive tooltip, falls back to text when empty
  @param checkable True for toggle buttons
 */
QToolButton* QwtExampleUi::createToolButton( QToolBar* toolBar, const QIcon& icon,
    const QString& text, const QString& toolTip, bool checkable )
{
    QToolButton* button = new QToolButton( toolBar );
    button->setIcon( icon );
    button->setText( text );
    button->setToolTip( toolTip.isEmpty() ? text : toolTip );
    button->setAccessibleName( text );
    button->setCheckable( checkable );
    button->setAutoRaise( true );
    button->setToolButtonStyle( Qt::ToolButtonIconOnly );
    button->setIconSize( controlIconSize( toolBar ) );

    if ( toolBar )
        toolBar->addWidget( button );

    return button;
}
