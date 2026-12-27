#ifndef QWT_EXAMPLE_TOOLBAR_H
#define QWT_EXAMPLE_TOOLBAR_H

/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include <QSize>
#include <QString>

class QIcon;
class QToolBar;
class QToolButton;
class QWidget;

/*!
  @brief Shared presentation rules for the toolbars of the gallery pages

  Every toolbar of the gallery follows the same rules:

  - tool buttons are icon-only, the action text stays available as tooltip
    and accessible name;
  - the icon extent matches the height of a combo box of the same style, so
    icon buttons and the configuration widgets of a toolbar look balanced;
  - every icon button carries a descriptive tooltip.
 */
namespace QwtExampleUi
{
    //! Icon edge length matching the height of a combo box in the given context
    QSize controlIconSize( const QWidget* context = nullptr );

    //! Apply the shared toolbar rules to a toolbar and its widget buttons
    void polishToolBar( QToolBar* toolBar );

    //! Create an icon-only tool button with a tooltip and accessible name
    QToolButton* createToolButton( QToolBar* toolBar, const QIcon& icon,
        const QString& text, const QString& toolTip, bool checkable = false );

}

#endif
