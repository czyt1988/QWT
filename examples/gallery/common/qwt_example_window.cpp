/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "qwt_example_window.h"
#include "qwt_example_toolbar.h"

#include <QAction>
#include <QDockWidget>
#include <QMenu>
#include <QMenuBar>
#include <QShowEvent>
#include <QSplitter>
#include <QStatusBar>
#include <QToolBar>
#include <QToolButton>
#include <QVBoxLayout>

/*!
  @brief Create an empty page window
 */
QwtExampleWindow::QwtExampleWindow( QWidget* parent )
    : QWidget( parent )
    , m_layout( new QVBoxLayout( this ) )
    , m_body( new QSplitter( Qt::Horizontal, this ) )
    , m_centralWidget( nullptr )
    , m_statusBar( nullptr )
    , m_menuBar( nullptr )
    , m_toolButtonStyle( Qt::ToolButtonIconOnly )
{
    m_layout->setContentsMargins( 0, 0, 0, 0 );
    m_layout->setSpacing( 0 );
    m_layout->addWidget( m_body, 1 );
}

/*!
  @brief Set the central widget of the page
 */
void QwtExampleWindow::setCentralWidget( QWidget* widget )
{
    if ( widget == m_centralWidget )
        return;

    if ( m_centralWidget ) {
        m_centralWidget->hide();
        delete m_centralWidget;
    }

    m_centralWidget = widget;
    if ( m_centralWidget ) {
        if ( m_centralWidget->parent() != m_body )
            m_centralWidget->setParent( m_body );

        const int index = m_leftDocks.size();
        m_body->insertWidget( index, m_centralWidget );
        m_body->setStretchFactor( index, 1 );
    }
}

/*!
  @brief Return the central widget of the page
 */
QWidget* QwtExampleWindow::centralWidget() const
{
    return m_centralWidget;
}

/*!
  @brief Create and add a toolbar inside the page
 */
QToolBar* QwtExampleWindow::addToolBar( const QString& title )
{
    QToolBar* toolbar = new QToolBar( title, this );
    toolbar->setObjectName( title );
    addToolBar( toolbar );
    return toolbar;
}

/*!
  @brief Add an existing toolbar inside the page
 */
void QwtExampleWindow::addToolBar( QToolBar* toolbar )
{
    if ( !toolbar )
        return;

    if ( toolbar->parent() != this )
        toolbar->setParent( this );

    QwtExampleUi::polishToolBar( toolbar );

    if ( m_iconSize.isValid() ) {
        toolbar->setIconSize( m_iconSize );
        const QList< QToolButton* > buttons =
            toolbar->findChildren< QToolButton* >( QString(), Qt::FindDirectChildrenOnly );
        for ( QToolButton* button : buttons )
            button->setIconSize( m_iconSize );
    }

    if ( m_toolButtonStyle != Qt::ToolButtonIconOnly )
        toolbar->setToolButtonStyle( m_toolButtonStyle );

    const int bodyIndex = m_layout->indexOf( m_body );
    m_layout->insertWidget( bodyIndex, toolbar );
}

/*!
  @brief Add an existing toolbar irrespective of its former area
 */
void QwtExampleWindow::addToolBar( Qt::ToolBarArea, QToolBar* toolbar )
{
    addToolBar( toolbar );
}

/*!
  @brief Kept for source compatibility with QMainWindow examples
 */
void QwtExampleWindow::addToolBarBreak( Qt::ToolBarArea )
{
}

/*!
  @brief Add a dock widget as a fixed side panel

  Floating is disabled because a floating dock would become an independent
  top-level window and could outlive a hidden gallery page.
 */
void QwtExampleWindow::addDockWidget( Qt::DockWidgetArea area, QDockWidget* dock )
{
    if ( !dock )
        return;

    dock->setFeatures( dock->features() & ~QDockWidget::DockWidgetFloatable );
    dock->setSizePolicy( QSizePolicy::Preferred, QSizePolicy::Ignored );
    dock->setMinimumHeight( 0 );
    if ( dock->parent() != m_body )
        dock->setParent( m_body );

    if ( area == Qt::LeftDockWidgetArea || area == Qt::TopDockWidgetArea ) {
        m_leftDocks += dock;
        const int index = m_leftDocks.size() - 1;
        m_body->insertWidget( index, dock );
        m_body->setStretchFactor( index, 0 );
    }
    else {
        m_rightDocks += dock;
        m_body->addWidget( dock );
        m_body->setStretchFactor( m_body->indexOf( dock ), 0 );
    }

    const int centralIndex = m_centralWidget ? m_body->indexOf( m_centralWidget ) : -1;
    if ( centralIndex >= 0 )
        m_body->setStretchFactor( centralIndex, 1 );
}

/*!
  @brief Remove a dock widget from the page
 */
void QwtExampleWindow::removeDockWidget( QDockWidget* dock )
{
    if ( !dock )
        return;

    m_leftDocks.removeAll( dock );
    m_rightDocks.removeAll( dock );
    dock->hide();
    dock->setParent( nullptr );
}

/*!
  @brief Create or return the page-local status bar
 */
QStatusBar* QwtExampleWindow::statusBar() const
{
    QwtExampleWindow* self = const_cast< QwtExampleWindow* >( this );

    if ( !self->m_statusBar ) {
        self->m_statusBar = new QStatusBar( self );
        self->m_statusBar->setSizeGripEnabled( false );
        self->m_layout->addWidget( self->m_statusBar );
    }

    return self->m_statusBar;
}

/*!
  @brief Create or return the embedded menu bar
 */
QMenuBar* QwtExampleWindow::menuBar() const
{
    QwtExampleWindow* self = const_cast< QwtExampleWindow* >( this );

    if ( !self->m_menuBar ) {
        self->m_menuBar = new QMenuBar( self );
        self->m_menuBar->setNativeMenuBar( false );
        self->m_layout->insertWidget( 0, self->m_menuBar );
    }

    return self->m_menuBar;
}

/*!
  @brief Set the tool button style for existing and future toolbars
 */
void QwtExampleWindow::setToolButtonStyle( Qt::ToolButtonStyle style )
{
    m_toolButtonStyle = style;

    const QList< QToolBar* > toolbars = findChildren< QToolBar* >( QString(), Qt::FindDirectChildrenOnly );
    for ( QToolBar* toolbar : toolbars )
        toolbar->setToolButtonStyle( style );
}

/*!
  @brief Return the tool button style of the page toolbars
 */
Qt::ToolButtonStyle QwtExampleWindow::toolButtonStyle() const
{
    return m_toolButtonStyle;
}

/*!
  @brief Set the icon size for existing and future toolbars
 */
void QwtExampleWindow::setIconSize( const QSize& size )
{
    if ( !size.isValid() )
        return;

    m_iconSize = size;

    const QList< QToolBar* > toolbars = findChildren< QToolBar* >( QString(), Qt::FindDirectChildrenOnly );
    for ( QToolBar* toolbar : toolbars )
        toolbar->setIconSize( size );
}

/*!
  @brief Polish toolbars that were not added through addToolBar()

  Pages with a designer UI file place their toolbar below a plain root widget,
  so it is only discovered once the page becomes part of the window hierarchy.
 */
void QwtExampleWindow::polishToolBars()
{
    const QList< QToolBar* > toolbars = findChildren< QToolBar* >();
    for ( QToolBar* toolbar : toolbars ) {
        QwtExampleUi::polishToolBar( toolbar );

        if ( m_iconSize.isValid() )
            toolbar->setIconSize( m_iconSize );
        if ( m_toolButtonStyle != Qt::ToolButtonIconOnly )
            toolbar->setToolButtonStyle( m_toolButtonStyle );
    }
}

/*!
  @brief Apply the shared toolbar presentation before a page becomes visible
 */
void QwtExampleWindow::showEvent( QShowEvent* event )
{
    polishToolBars();
    QWidget::showEvent( event );
}

/*!
  @brief Return the icon size requested for page toolbars
 */
QSize QwtExampleWindow::iconSize() const
{
    return m_iconSize;
}

/*!
  @brief Move the top-level menus of the embedded menu bar into a toolbar

  This keeps menu-only actions reachable without placing a menu bar into the
  middle of the gallery page.
 */
void QwtExampleWindow::convertMenuBarToToolBar()
{
    if ( !m_menuBar || m_menuBar->actions().isEmpty() )
        return;

    QToolBar* toolbar = new QToolBar( QStringLiteral( "Menus" ), this );
    toolbar->setToolButtonStyle( Qt::ToolButtonTextOnly );

    const QList< QAction* > actions = m_menuBar->actions();
    for ( QAction* action : actions ) {
        m_menuBar->removeAction( action );

        if ( QMenu* menu = action->menu() ) {
            menu->setParent( toolbar );
            toolbar->addAction( menu->menuAction() );
            menu->hide();
        }
        else {
            toolbar->addAction( action );
        }
    }

    m_menuBar->hide();
    const int bodyIndex = m_layout->indexOf( m_body );
    m_layout->insertWidget( bodyIndex, toolbar );
}
