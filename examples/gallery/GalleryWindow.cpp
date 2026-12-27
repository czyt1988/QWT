/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "GalleryWindow.h"

#include "common/qwt_example_page.h"
#include "common/qwt_example_toolbar.h"

#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QDockWidget>
#include <QEvent>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QSettings>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>
#include <QTreeWidget>
#include <QUrl>
#include <QVBoxLayout>

#include <algorithm>

namespace
{
void pumpEvents( int milliseconds )
{
    QEventLoop loop;
    QTimer::singleShot( milliseconds, &loop, &QEventLoop::quit );
    loop.exec();
}

QString firstPageId( const QTreeWidget* tree )
{
    for ( int row = 0; row < tree->topLevelItemCount(); ++row ) {
        const QTreeWidgetItem* category = tree->topLevelItem( row );
        for ( int child = 0; child < category->childCount(); ++child ) {
            const QTreeWidgetItem* item = category->child( child );
            const QString id = item->data( 0, Qt::UserRole ).toString();
            if ( !id.isEmpty() )
                return id;
        }
    }

    return QString();
}

QString translatedPageText( const QString& text )
{
    if ( text.isEmpty() )
        return text;

    const QByteArray utf8 = text.toUtf8();
    return QCoreApplication::translate( "QwtExamplePages", utf8.constData() );
}

QStringList toolbarPresentationProblems( const QWidget* page )
{
    QStringList problems;
    if ( !page )
        return problems;

    const QList< QToolBar* > toolbars = page->findChildren< QToolBar* >();
    for ( const QToolBar* toolbar : toolbars ) {
        QList< const QAction* > iconActions;
        const QList< QAction* > actions = toolbar->actions();
        for ( const QAction* action : actions ) {
            if ( action && !action->icon().isNull() )
                iconActions += action;
        }

        QList< const QToolButton* > iconButtons;
        const QList< QToolButton* > buttons =
            toolbar->findChildren< QToolButton* >( QString(), Qt::FindDirectChildrenOnly );
        for ( const QToolButton* button : buttons ) {
            if ( button->objectName() == QLatin1String( "qt_toolbar_ext_button" ) )
                continue;

            if ( !button->icon().isNull() )
                iconButtons += button;
        }

        if ( iconActions.isEmpty() && iconButtons.isEmpty() )
            continue;

        if ( toolbar->toolButtonStyle() != Qt::ToolButtonIconOnly ) {
            problems += QStringLiteral(
                "Toolbar '%1' does not use the icon-only tool button style" )
                .arg( toolbar->objectName() );
        }

        for ( const QAction* action : iconActions ) {
            if ( action->toolTip().isEmpty() ) {
                problems += QStringLiteral( "Toolbar action '%1' has no tooltip" )
                    .arg( action->text() );
            }
        }

        for ( const QToolButton* button : iconButtons ) {
            if ( button->toolButtonStyle() != Qt::ToolButtonIconOnly ) {
                problems += QStringLiteral( "Tool button '%1' does not use the icon-only style" )
                    .arg( button->text() );
            }
            if ( button->toolTip().isEmpty() ) {
                problems += QStringLiteral( "Tool button '%1' has no tooltip" )
                    .arg( button->text() );
            }
            if ( button->iconSize() != toolbar->iconSize() ) {
                problems += QStringLiteral( "Tool button '%1' does not follow the toolbar icon size" )
                    .arg( button->text() );
            }
        }

        if ( !iconButtons.isEmpty() && toolbar->iconSize() != QwtExampleUi::controlIconSize( toolbar ) ) {
            problems += QStringLiteral( "Toolbar '%1' does not size its icons like a combo box" )
                .arg( toolbar->objectName() );
        }
    }

    return problems;
}
}

/*!
  @brief Create the gallery shell without creating an example page
 */
GalleryWindow::GalleryWindow( QWidget* parent )
    : QMainWindow( parent )
    , m_navigatorDock( nullptr )
    , m_tree( nullptr )
    , m_stack( nullptr )
    , m_placeholder( nullptr )
    , m_placeholderLabel( nullptr )
    , m_sourcePathLabel( nullptr )
    , m_copySourceButton( nullptr )
    , m_openSourceButton( nullptr )
    , m_navigatorAction( nullptr )
    , m_totalCreated( 0 )
    , m_screenshotMode( false )
    , m_persistState( true )
{
    setObjectName( QStringLiteral( "qwtExamplesWindow" ) );
    setWindowTitle( tr( "Qwt Examples" ) );
    resize( 1280, 820 );

    m_stack = new QStackedWidget( this );
    m_placeholder = new QWidget( m_stack );
    m_placeholderLabel = new QLabel(
        tr( "Select an example from the navigator." ), m_placeholder );
    m_placeholderLabel->setAlignment( Qt::AlignCenter );
    m_placeholderLabel->setWordWrap( true );

    QVBoxLayout* placeholderLayout = new QVBoxLayout( m_placeholder );
    placeholderLayout->addWidget( m_placeholderLabel, 1 );
    m_stack->addWidget( m_placeholder );
    setCentralWidget( m_stack );

    m_navigatorDock = new QDockWidget( tr( "Example Navigator" ), this );
    m_navigatorDock->setObjectName( QStringLiteral( "exampleNavigatorDock" ) );
    m_navigatorDock->setAllowedAreas( Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea );
    m_navigatorDock->setFeatures( QDockWidget::DockWidgetClosable
        | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable );

    m_tree = new QTreeWidget( m_navigatorDock );
    m_tree->setObjectName( QStringLiteral( "exampleNavigatorTree" ) );
    m_tree->setHeaderHidden( true );
    m_tree->setRootIsDecorated( true );
    m_tree->setUniformRowHeights( true );
    m_tree->setSelectionMode( QAbstractItemView::SingleSelection );
    m_tree->setSelectionBehavior( QAbstractItemView::SelectRows );
    m_tree->setExpandsOnDoubleClick( true );
    m_tree->setMinimumWidth( 210 );
    m_navigatorDock->setWidget( m_tree );
    addDockWidget( Qt::LeftDockWidgetArea, m_navigatorDock );

    buildTree();
    buildStatusBar();
    buildMenus();

    connect( m_tree, &QTreeWidget::currentItemChanged,
        this, &GalleryWindow::onCurrentItemChanged );

    qApp->installEventFilter( this );
}

/*!
  @brief Remove the application event filter and release cached pages
 */
GalleryWindow::~GalleryWindow()
{
    if ( qApp )
        qApp->removeEventFilter( this );

    const QList< QByteArray > ids = m_pages.keys();
    for ( const QByteArray& id : ids )
        deletePage( id );
}

/*!
  @brief Build the functional category tree from the page registry
 */
void GalleryWindow::buildTree()
{
    m_tree->clear();
    m_treeItems.clear();

    const QVector< QwtExamplePageDefinition > pages =
        QwtExamplePageRegistry::instance().pages();

    QMap< QString, QList< const QwtExamplePageDefinition* > > groups;
    for ( const QwtExamplePageDefinition& page : pages )
        groups[ translatedPageText( page.category ) ] += &page;

    for ( auto it = groups.constBegin(); it != groups.constEnd(); ++it ) {
        QList< const QwtExamplePageDefinition* > entries = it.value();
        std::sort( entries.begin(), entries.end(),
            []( const QwtExamplePageDefinition* a, const QwtExamplePageDefinition* b ) {
                return translatedPageText( a->title ).localeAwareCompare(
                    translatedPageText( b->title ) ) < 0;
            } );

        QTreeWidgetItem* category = new QTreeWidgetItem( m_tree, QStringList( it.key() ) );
        category->setFlags( category->flags() & ~Qt::ItemIsSelectable );
        category->setData( 0, Qt::UserRole + 1, it.key() );
        category->setExpanded( true );

        for ( const QwtExamplePageDefinition* page : entries ) {
            QTreeWidgetItem* item = new QTreeWidgetItem( category,
                QStringList( translatedPageText( page->title ) ) );
            item->setData( 0, Qt::UserRole, QString::fromLatin1( page->id ) );
            item->setToolTip( 0, page->sourcePath );
            m_treeItems.insert( page->id, item );
        }
    }
}

/*!
  @brief Create the persistent source-path controls in the status bar
 */
void GalleryWindow::buildStatusBar()
{
    QWidget* pathWidget = new QWidget( statusBar() );
    pathWidget->setObjectName( QStringLiteral( "sourcePathWidget" ) );

    QHBoxLayout* layout = new QHBoxLayout( pathWidget );
    layout->setContentsMargins( 0, 0, 0, 0 );
    layout->setSpacing( 6 );

    QLabel* prefix = new QLabel( tr( "Source:" ), pathWidget );
    m_sourcePathLabel = new QLabel( pathWidget );
    m_sourcePathLabel->setObjectName( QStringLiteral( "sourcePathLabel" ) );
    m_sourcePathLabel->setTextInteractionFlags(
        Qt::TextSelectableByMouse | Qt::TextSelectableByKeyboard );
    m_sourcePathLabel->setCursor( Qt::IBeamCursor );
    m_sourcePathLabel->setSizePolicy( QSizePolicy::Minimum, QSizePolicy::Preferred );
    m_sourcePathLabel->setToolTip(
        tr( "Repository-relative directory of the current example" ) );

    m_copySourceButton = new QToolButton( pathWidget );
    m_copySourceButton->setObjectName( QStringLiteral( "copySourcePathButton" ) );
    m_copySourceButton->setText( tr( "Copy" ) );
    m_copySourceButton->setAutoRaise( true );
    m_copySourceButton->setToolTip( tr( "Copy the source path" ) );

    m_openSourceButton = new QToolButton( pathWidget );
    m_openSourceButton->setObjectName( QStringLiteral( "openSourceDirectoryButton" ) );
    m_openSourceButton->setText( tr( "Open" ) );
    m_openSourceButton->setAutoRaise( true );
    m_openSourceButton->setToolTip( tr( "Open the source directory" ) );

    layout->addWidget( prefix );
    layout->addWidget( m_sourcePathLabel );
    layout->addWidget( m_copySourceButton );
    layout->addWidget( m_openSourceButton );

    statusBar()->addPermanentWidget( pathWidget );

    connect( m_copySourceButton, &QToolButton::clicked,
        this, &GalleryWindow::copySourcePath );
    connect( m_openSourceButton, &QToolButton::clicked,
        this, &GalleryWindow::openSourceDirectory );

    updateSourcePath();
}

/*!
  @brief Create the View menu with the dock recovery action
 */
void GalleryWindow::buildMenus()
{
    QMenu* viewMenu = menuBar()->addMenu( tr( "&View" ) );

    m_navigatorAction = m_navigatorDock->toggleViewAction();
    m_navigatorAction->setText( tr( "Example &Navigator" ) );
    viewMenu->addAction( m_navigatorAction );
    viewMenu->addSeparator();

    QAction* copyAction = viewMenu->addAction( tr( "&Copy Source Path" ) );
    connect( copyAction, &QAction::triggered, this, &GalleryWindow::copySourcePath );

    QAction* openAction = viewMenu->addAction( tr( "&Open Source Directory" ) );
    connect( openAction, &QAction::triggered, this, &GalleryWindow::openSourceDirectory );
}

/*!
  @brief Restore the main window layout and the tree expansion from QSettings
 */
void GalleryWindow::restoreUiState()
{
    QSettings settings;

    const QByteArray geometry = settings.value( QStringLiteral( "window/geometry" ) ).toByteArray();
    if ( !geometry.isEmpty() )
        restoreGeometry( geometry );

    const QByteArray state = settings.value( QStringLiteral( "window/state" ) ).toByteArray();
    if ( !state.isEmpty() )
        QMainWindow::restoreState( state );

    if ( settings.contains( QStringLiteral( "navigator/expandedCategories" ) ) ) {
        const QStringList expanded =
            settings.value( QStringLiteral( "navigator/expandedCategories" ) ).toStringList();

        for ( int row = 0; row < m_tree->topLevelItemCount(); ++row ) {
            QTreeWidgetItem* item = m_tree->topLevelItem( row );
            const QString category = item->data( 0, Qt::UserRole + 1 ).toString();
            item->setExpanded( expanded.contains( category ) );
        }
    }
}

/*!
  @brief Save the main window layout and the tree expansion to QSettings
 */
void GalleryWindow::saveUiState()
{
    QSettings settings;
    settings.setValue( QStringLiteral( "window/geometry" ), saveGeometry() );
    settings.setValue( QStringLiteral( "window/state" ), QMainWindow::saveState() );

    QStringList expanded;
    for ( int row = 0; row < m_tree->topLevelItemCount(); ++row ) {
        const QTreeWidgetItem* item = m_tree->topLevelItem( row );
        if ( item->isExpanded() )
            expanded += item->data( 0, Qt::UserRole + 1 ).toString();
    }
    settings.setValue( QStringLiteral( "navigator/expandedCategories" ), expanded );

    if ( !m_currentPageId.isEmpty() ) {
        settings.setValue( QStringLiteral( "navigator/currentPage" ),
            QString::fromLatin1( m_currentPageId ) );
    }
}

/*!
  @brief Initialize the window for a normal, screenshot or test run
  @param screenshotMode Hide the gallery shell around the page
  @param initialPageId Page to show, or an empty string to restore the last page
  @param persistState Restore and save window state through QSettings
  @return False when an explicitly requested page does not exist
 */
bool GalleryWindow::initialize( bool screenshotMode, const QString& initialPageId, bool persistState )
{
    m_screenshotMode = screenshotMode;
    m_persistState = persistState && !screenshotMode;

    QString pageId = initialPageId;

    if ( m_persistState ) {
        restoreUiState();

        if ( pageId.isEmpty() ) {
            QSettings settings;
            pageId = settings.value( QStringLiteral( "navigator/currentPage" ) ).toString();
        }
    }

    if ( m_screenshotMode ) {
        m_navigatorDock->hide();
        menuBar()->hide();
        statusBar()->hide();
    }

    if ( !pageId.isEmpty() ) {
        if ( !QwtExamplePageRegistry::instance().find( pageId.toLatin1() ) )
            return false;

        if ( !selectPage( pageId ) )
            return false;
    }
    else {
        const QString first = firstPageId( m_tree );
        if ( !first.isEmpty() )
            selectPage( first );
    }

    if ( m_screenshotMode && currentPage() ) {
        const QSize pageSize = currentPage()->size();
        if ( pageSize.width() > 0 && pageSize.height() > 0 )
            resize( pageSize );
    }

    return true;
}

/*!
  @brief Select and lazily create a page
  */
bool GalleryWindow::selectPage( const QString& id )
{
    const QByteArray key = id.toLatin1();
    if ( !QwtExamplePageRegistry::instance().find( key ) )
        return false;

    QTreeWidgetItem* item = m_treeItems.value( key, nullptr );
    if ( item && m_tree->currentItem() != item ) {
        QSignalBlocker blocker( m_tree );
        m_tree->setCurrentItem( item );
        m_tree->scrollToItem( item );
    }

    showPage( key );
    return m_currentPageId == key && m_pages.contains( key );
}

/*!
  @brief Create a page on first use and put it into the stack
 */
QWidget* GalleryWindow::createPage( const QByteArray& id )
{
    const QwtExamplePageDefinition* definition =
        QwtExamplePageRegistry::instance().find( id );
    if ( !definition || !definition->create )
        return nullptr;

    QWidget* page = definition->create( m_stack );
    if ( !page )
        return nullptr;

    page->setObjectName( QStringLiteral( "qwtExamplePage_" )
        + QString::fromLatin1( id ).replace( QLatin1Char( '/' ), QLatin1Char( '_' ) ) );
    m_stack->addWidget( page );
    m_pages.insert( id, page );
    m_createdCounts[ id ] = m_createdCounts.value( id, 0 ) + 1;
    ++m_totalCreated;

    return page;
}

/*!
  @brief Delete a cached page and release its timers, threads and GL context
 */
void GalleryWindow::deletePage( const QByteArray& id )
{
    QWidget* page = m_pages.take( id );
    if ( !page )
        return;

    if ( m_stack->currentWidget() == page ) {
        m_stack->setCurrentWidget( m_placeholder );
        m_currentPageId.clear();
    }

    stopChildTimers( page );
    page->hide();
    m_stack->removeWidget( page );
    m_heavyOrder.removeAll( id );
    delete page;
}

/*!
  @brief Evict least recently used heavy pages until targetCount remain
 */
void GalleryWindow::evictHeavyPages( int targetCount )
{
    while ( heavyPageCount() > targetCount && !m_heavyOrder.isEmpty() ) {
        const QByteArray victim = m_heavyOrder.takeFirst();
        if ( victim == m_currentPageId )
            m_stack->setCurrentWidget( m_placeholder );
        deletePage( victim );
    }
}

/*!
  @brief Show a registered page, creating it on first use
 */
void GalleryWindow::showPage( const QByteArray& id )
{
    const QwtExamplePageDefinition* definition =
        QwtExamplePageRegistry::instance().find( id );
    if ( !definition )
        return;

    if ( m_currentPageId == id
        && m_stack->currentWidget()
        && m_stack->currentWidget() != m_placeholder ) {
        return;
    }

    QWidget* page = m_pages.value( id, nullptr );

    if ( !page ) {
        if ( definition->heavy && heavyPageCount() >= HEAVY_CACHE_LIMIT )
            evictHeavyPages( HEAVY_CACHE_LIMIT - 1 );

        page = createPage( id );
        if ( !page ) {
            qWarning( "Could not create example page: %s", id.constData() );
            return;
        }
    }

    QWidget* previous = m_stack->currentWidget();
    if ( previous && previous != m_placeholder && previous != page )
        stopChildTimers( previous );

    m_currentPageId = id;
    if ( definition->heavy ) {
        m_heavyOrder.removeAll( id );
        m_heavyOrder += id;
    }

    m_stack->setCurrentWidget( page );
    updateSourcePath();
}

/*!
  @brief Synchronize the category tree selection with a page switch
 */
void GalleryWindow::onCurrentItemChanged( QTreeWidgetItem* current, QTreeWidgetItem* )
{
    if ( !current )
        return;

    const QString id = current->data( 0, Qt::UserRole ).toString();
    if ( id.isEmpty() )
        return;

    const QByteArray key = id.toLatin1();
    if ( key != m_currentPageId )
        showPage( key );
}

/*!
  @brief Update the source path controls for the current page
 */
void GalleryWindow::updateSourcePath()
{
    const QwtExamplePageDefinition* page =
        QwtExamplePageRegistry::instance().find( m_currentPageId );
    const QString path = page ? page->sourcePath : QString();

    m_sourcePathLabel->setText( path );
    m_sourcePathLabel->setMinimumWidth( path.isEmpty()
        ? 0 : m_sourcePathLabel->fontMetrics().horizontalAdvance( path ) + 6 );
    m_copySourceButton->setEnabled( !path.isEmpty() );

    const bool sourceAvailable = !path.isEmpty() && sourceDirectoryAvailable();
    m_openSourceButton->setEnabled( sourceAvailable );
    m_openSourceButton->setToolTip( sourceAvailable
        ? tr( "Open the source directory" )
        : tr( "The source directory is not available on this machine" ) );
}

/*!
  @brief Return whether the current source path exists in the source checkout
 */
bool GalleryWindow::sourceDirectoryAvailable() const
{
    const QwtExamplePageDefinition* page =
        QwtExamplePageRegistry::instance().find( m_currentPageId );
    if ( !page )
        return false;

    const QString root = findSourceRoot();
    return !root.isEmpty() && QDir( root ).exists( page->sourcePath );
}

/*!
  @brief Find the repository root that owns the example sources
  @return Absolute source root, or an empty string when no checkout is present
 */
QString GalleryWindow::findSourceRoot()
{
    const QString environmentRoot = qEnvironmentVariable( "QWT_SOURCE_ROOT" );
    if ( !environmentRoot.isEmpty()
        && QDir( environmentRoot ).exists( QStringLiteral( "examples" ) ) ) {
        return QDir( environmentRoot ).absolutePath();
    }

    QStringList starts;
    starts += QDir::currentPath();
    starts += QCoreApplication::applicationDirPath();

    for ( const QString& start : starts ) {
        QDir directory( start );
        for ( int depth = 0; depth < 16; ++depth ) {
            if ( directory.exists( QStringLiteral( "examples/screenshots-manifest.json" ) ) )
                return directory.absolutePath();
            if ( !directory.cdUp() )
                break;
        }
    }

    return QString();
}

/*!
  @brief Copy the repository-relative source path of the current page
 */
void GalleryWindow::copySourcePath()
{
    const QString path = currentSourcePath();
    if ( path.isEmpty() )
        return;

    QApplication::clipboard()->setText( path );
    statusBar()->showMessage( tr( "Copied: %1" ).arg( path ), 2000 );
}

/*!
  @brief Open the source directory in the desktop file manager
 */
void GalleryWindow::openSourceDirectory()
{
    const QString path = currentSourcePath();
    const QString root = findSourceRoot();
    if ( path.isEmpty() || root.isEmpty() )
        return;

    const QString directory = QDir( root ).filePath( path );
    if ( !QDir( directory ).exists() ) {
        updateSourcePath();
        return;
    }

    QDesktopServices::openUrl( QUrl::fromLocalFile( directory ) );
}

/*!
  @brief Return the id of the current page
 */
QString GalleryWindow::currentPageId() const
{
    return QString::fromLatin1( m_currentPageId );
}

/*!
  @brief Return the repository-relative source path of the current page
 */
QString GalleryWindow::currentSourcePath() const
{
    const QwtExamplePageDefinition* page =
        QwtExamplePageRegistry::instance().find( m_currentPageId );
    return page ? page->sourcePath : QString();
}

/*!
  @brief Return the currently displayed page widget
 */
QWidget* GalleryWindow::currentPage() const
{
    if ( m_currentPageId.isEmpty() )
        return nullptr;

    return m_pages.value( m_currentPageId, nullptr );
}

/*!
  @brief Return the number of cached pages
 */
int GalleryWindow::cachedPageCount() const
{
    return m_pages.size();
}

/*!
  @brief Return the number of cached pages marked as heavy
 */
int GalleryWindow::heavyPageCount() const
{
    int count = 0;

    for ( auto it = m_pages.constBegin(); it != m_pages.constEnd(); ++it ) {
        const QwtExamplePageDefinition* page =
            QwtExamplePageRegistry::instance().find( it.key() );
        if ( page && page->heavy )
            ++count;
    }

    return count;
}

/*!
  @brief Return how many pages have been created since startup
 */
int GalleryWindow::totalCreatedCount() const
{
    return m_totalCreated;
}

/*!
  @brief Return how often one page has been created since startup
 */
int GalleryWindow::createdCount( const QString& id ) const
{
    return m_createdCounts.value( id.toLatin1(), 0 );
}

/*!
  @brief Return the example navigator dock
 */
QDockWidget* GalleryWindow::navigatorDock() const
{
    return m_navigatorDock;
}

/*!
  @brief Return the category tree of the navigator
 */
QTreeWidget* GalleryWindow::navigatorTree() const
{
    return m_tree;
}

/*!
  @brief Stop all active QTimer children before hiding or destroying a widget
 */
void GalleryWindow::stopChildTimers( QWidget* widget )
{
    if ( !widget )
        return;

    const QList< QTimer* > timers = widget->findChildren< QTimer* >();
    for ( QTimer* timer : timers ) {
        if ( timer->isActive()
            && !timer->property( "_qwt_gallery_timer_paused" ).toBool() ) {
            timer->setProperty( "_qwt_gallery_timer_paused", true );
            timer->stop();
        }
    }
}

/*!
  @brief Restart QTimer children that were paused when their widget was hidden
 */
void GalleryWindow::resumeChildTimers( QWidget* widget )
{
    if ( !widget )
        return;

    const QList< QTimer* > timers = widget->findChildren< QTimer* >();
    for ( QTimer* timer : timers ) {
        if ( timer->property( "_qwt_gallery_timer_paused" ).toBool() ) {
            timer->setProperty( "_qwt_gallery_timer_paused", false );
            if ( !timer->isActive() )
                timer->start();
        }
    }
}

/*!
  @brief Check whether an object is inside a hidden widget
 */
bool GalleryWindow::isInHiddenWidget( const QObject* object )
{
    for ( const QObject* current = object; current; current = current->parent() ) {
        if ( current->isWidgetType() ) {
            const QWidget* widget = static_cast< const QWidget* >( current );
            if ( !widget->isVisible() )
                return true;
        }
    }

    return false;
}

/*!
  @brief Count active QTimer descendants used by the smoke test
 */
int GalleryWindow::activeChildTimerCount( QWidget* widget )
{
    int count = 0;

    const QList< QTimer* > timers = widget->findChildren< QTimer* >();
    for ( const QTimer* timer : timers ) {
        if ( timer->isActive() )
            ++count;
    }

    return count;
}

/*!
  @brief Pause timers on hide, restore them on show and suppress stray timer events
 */
bool GalleryWindow::eventFilter( QObject* watched, QEvent* event )
{
    if ( event->type() == QEvent::Hide && watched->isWidgetType() ) {
        stopChildTimers( static_cast< QWidget* >( watched ) );
    }
    else if ( event->type() == QEvent::Show && watched->isWidgetType() ) {
        QWidget* widget = static_cast< QWidget* >( watched );
        if ( widget->isVisible() )
            resumeChildTimers( widget );
    }
    else if ( event->type() == QEvent::Timer && isInHiddenWidget( watched ) ) {
        if ( QTimer* timer = qobject_cast< QTimer* >( watched ) ) {
            if ( timer->isActive()
                && !timer->property( "_qwt_gallery_timer_paused" ).toBool() ) {
                timer->setProperty( "_qwt_gallery_timer_paused", true );
                timer->stop();
            }
        }

        return true;
    }

    return QMainWindow::eventFilter( watched, event );
}

/*!
  @brief Save the window layout when the gallery is closed
 */
void GalleryWindow::closeEvent( QCloseEvent* event )
{
    if ( m_persistState )
        saveUiState();

    QMainWindow::closeEvent( event );
}

/*!
  @brief Run built-in smoke checks without changing persisted user state
  @return 0 on success, non-zero when a check failed
 */
int GalleryWindow::runSmokeTest()
{
    const QwtExamplePageRegistry& registry = QwtExamplePageRegistry::instance();
    QStringList errors;
    if ( !registry.validateStructure( &errors ) ) {
        for ( const QString& error : errors )
            qCritical( "Page registry: %s", qPrintable( error ) );
        return 1;
    }

    const QVector< QwtExamplePageDefinition > pages = registry.pages();
    if ( pages.isEmpty() ) {
        qCritical( "No example pages are registered in this build." );
        return 1;
    }

    if ( cachedPageCount() != 1 ) {
        qCritical( "Expected one lazily created page after startup, got %d.", cachedPageCount() );
        return 1;
    }

    int failures = 0;

    for ( const QwtExamplePageDefinition& page : pages ) {
        const QString id = QString::fromLatin1( page.id );
        if ( !selectPage( id ) ) {
            qCritical( "Could not select page '%s'.", qPrintable( id ) );
            ++failures;
            continue;
        }

        pumpEvents( page.heavy ? 180 : 60 );

        if ( currentPageId() != id || !currentPage() ) {
            qCritical( "Wrong current page after selecting '%s'.", qPrintable( id ) );
            ++failures;
            continue;
        }

        const QStringList toolbarProblems = toolbarPresentationProblems( currentPage() );
        for ( const QString& problem : toolbarProblems ) {
            qCritical( "Toolbar presentation check failed on page '%s': %s",
                qPrintable( id ), qPrintable( problem ) );
            ++failures;
        }

        if ( currentSourcePath() != page.sourcePath
            || m_sourcePathLabel->text() != page.sourcePath ) {
            qCritical( "Source path mismatch for page '%s': '%s'.",
                qPrintable( id ), qPrintable( m_sourcePathLabel->text() ) );
            ++failures;
        }

        if ( heavyPageCount() > HEAVY_CACHE_LIMIT ) {
            qCritical( "Heavy page cache exceeded the limit after selecting '%s'.",
                qPrintable( id ) );
            ++failures;
        }

        for ( auto it = m_pages.constBegin(); it != m_pages.constEnd(); ++it ) {
            if ( it.value() == currentPage() )
                continue;

            if ( activeChildTimerCount( it.value() ) != 0 ) {
                qCritical( "A hidden cached page still has active timers after selecting '%s': %s",
                    qPrintable( id ), it.key().constData() );
                ++failures;
            }
        }
    }

    QList< QString > heavyIds;
    for ( const QwtExamplePageDefinition& page : pages ) {
        if ( page.heavy )
            heavyIds += QString::fromLatin1( page.id );
    }

    if ( heavyIds.size() >= 2 ) {
        const QString first = heavyIds.at( 0 );
        const QString second = heavyIds.at( 1 );
        for ( int cycle = 0; cycle < 2; ++cycle ) {
            selectPage( first );
            pumpEvents( 160 );
            selectPage( second );
            pumpEvents( 160 );

            if ( heavyPageCount() > HEAVY_CACHE_LIMIT ) {
                qCritical( "Heavy page cache grew during repeated switching." );
                ++failures;
                break;
            }
        }
    }

    m_navigatorDock->close();
    pumpEvents( 30 );
    if ( m_navigatorDock->isVisible() || m_navigatorAction->isChecked() ) {
        qCritical( "The navigator dock did not close." );
        ++failures;
    }

    m_navigatorAction->trigger();
    pumpEvents( 30 );
    if ( !m_navigatorDock->isVisible() || !m_navigatorAction->isChecked() ) {
        qCritical( "The navigator dock could not be restored from the View menu action." );
        ++failures;
    }

    if ( failures == 0 ) {
        qInfo( "Gallery smoke test passed: %d pages, %d created, %d heavy cached.",
            pages.size(), totalCreatedCount(), heavyPageCount() );
    }

    return failures == 0 ? 0 : 1;
}
