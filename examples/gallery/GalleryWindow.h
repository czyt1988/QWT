#ifndef QWT_GALLERY_WINDOW_H
#define QWT_GALLERY_WINDOW_H

/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include <QByteArray>
#include <QHash>
#include <QList>
#include <QMainWindow>

class QDockWidget;
class QLabel;
class QStackedWidget;
class QToolButton;
class QTreeWidget;
class QTreeWidgetItem;

/*!
  @brief Host window of the unified Qwt example browser

  The window contains a QDockWidget with a category tree and a lazy
  QStackedWidget for the example pages. Page registration data supplies the
  tree entries, titles and repository-relative source paths.
 */
class GalleryWindow : public QMainWindow
{
    Q_OBJECT

  public:
    explicit GalleryWindow( QWidget* parent = nullptr );
    ~GalleryWindow() override;

    bool initialize( bool screenshotMode, const QString& initialPageId, bool persistState );
    bool selectPage( const QString& id );

    QString currentPageId() const;
    QString currentSourcePath() const;
    QWidget* currentPage() const;

    int cachedPageCount() const;
    int heavyPageCount() const;
    int totalCreatedCount() const;
    int createdCount( const QString& id ) const;

    QDockWidget* navigatorDock() const;
    QTreeWidget* navigatorTree() const;

    static QString findSourceRoot();

    // Exercises tree switching, cache bounds, timer suspension and the dock
    // recovery action. Returns 0 when every check succeeded.
    int runSmokeTest();

  protected:
    bool eventFilter( QObject* watched, QEvent* event ) override;
    void closeEvent( QCloseEvent* event ) override;

  private Q_SLOTS:
    void onCurrentItemChanged( QTreeWidgetItem* current, QTreeWidgetItem* previous );
    void copySourcePath();
    void openSourceDirectory();

  private:
    void buildTree();
    void buildStatusBar();
    void buildMenus();
    void restoreUiState();
    void saveUiState();

    QWidget* createPage( const QByteArray& id );
    void showPage( const QByteArray& id );
    void deletePage( const QByteArray& id );
    void evictHeavyPages( int targetCount );
    void updateSourcePath();
    bool sourceDirectoryAvailable() const;

    static void stopChildTimers( QWidget* widget );
    static void resumeChildTimers( QWidget* widget );
    static bool isInHiddenWidget( const QObject* object );
    static int activeChildTimerCount( QWidget* widget );

    enum
    {
        HEAVY_CACHE_LIMIT = 1
    };

    QDockWidget* m_navigatorDock;
    QTreeWidget* m_tree;
    QStackedWidget* m_stack;
    QWidget* m_placeholder;
    QLabel* m_placeholderLabel;
    QLabel* m_sourcePathLabel;
    QToolButton* m_copySourceButton;
    QToolButton* m_openSourceButton;
    QAction* m_navigatorAction;

    QHash< QByteArray, QTreeWidgetItem* > m_treeItems;
    QHash< QByteArray, QWidget* > m_pages;
    QHash< QByteArray, int > m_createdCounts;
    QList< QByteArray > m_heavyOrder;

    QByteArray m_currentPageId;
    int m_totalCreated;
    bool m_screenshotMode;
    bool m_persistState;
};

#endif
