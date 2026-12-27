#ifndef QWT_EXAMPLE_WINDOW_H
#define QWT_EXAMPLE_WINDOW_H

/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include <QList>
#include <QSize>
#include <QWidget>

class QDockWidget;
class QMenuBar;
class QShowEvent;
class QSplitter;
class QStatusBar;
class QToolBar;
class QVBoxLayout;

/*!
  @brief QMainWindow-like container for an embedded example page

  The class provides the small subset of the QMainWindow convenience API used
  by the examples: a central widget, toolbars, a status bar, a menu bar and
  dock widgets. Unlike QMainWindow, the result is a plain QWidget that can be
  placed into a QStackedWidget. Toolbars stay inside the page, and dock
  widgets become non-floating side panels of the page.
 */
class QwtExampleWindow : public QWidget
{
    Q_OBJECT

  public:
    explicit QwtExampleWindow( QWidget* parent = nullptr );

    void setCentralWidget( QWidget* widget );
    QWidget* centralWidget() const;

    QToolBar* addToolBar( const QString& title );
    void addToolBar( QToolBar* toolbar );
    void addToolBar( Qt::ToolBarArea area, QToolBar* toolbar );
    void addToolBarBreak( Qt::ToolBarArea area = Qt::TopToolBarArea );

    void addDockWidget( Qt::DockWidgetArea area, QDockWidget* dock );
    void removeDockWidget( QDockWidget* dock );

    QStatusBar* statusBar() const;
    QMenuBar* menuBar() const;

    void setToolButtonStyle( Qt::ToolButtonStyle style );
    Qt::ToolButtonStyle toolButtonStyle() const;

    void setIconSize( const QSize& size );
    QSize iconSize() const;

    // Move top-level menus into a toolbar and hide the embedded menu bar.
    void convertMenuBarToToolBar();

  protected:
    void showEvent( QShowEvent* event ) override;

  private:
    void polishToolBars();

    QVBoxLayout* m_layout;
    QSplitter* m_body;
    QWidget* m_centralWidget;
    QStatusBar* m_statusBar;
    QMenuBar* m_menuBar;
    QList< QDockWidget* > m_leftDocks;
    QList< QDockWidget* > m_rightDocks;
    Qt::ToolButtonStyle m_toolButtonStyle;
    QSize m_iconSize;
};

#endif
