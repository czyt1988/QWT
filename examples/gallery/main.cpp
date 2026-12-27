/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "GalleryWindow.h"

#include "common/qwt_example_page.h"
#include "common/qwt_example_screenshot.h"

#include <QApplication>
#include <QCoreApplication>
#include <QFileInfo>
#include <QLocale>
#include <QTextStream>
#include <QTimer>
#include <QTranslator>

namespace
{
QString optionValue( const QStringList& arguments, const QString& option )
{
    for ( int index = 1; index < arguments.size(); ++index ) {
        const QString& argument = arguments.at( index );
        if ( argument == option && index + 1 < arguments.size() )
            return arguments.at( index + 1 );

        const QString prefix = option + QLatin1Char( '=' );
        if ( argument.startsWith( prefix ) )
            return argument.mid( prefix.size() );
    }

    return QString();
}

void printUsage()
{
    QTextStream out( stdout );
    out << "Usage: qwt_examples [options]\n\n";
    out << "Options:\n";
    out << "  --page <id>              Show an example page, for example 2d/sinusplot\n";
    out << "  --list-pages             Print the registered page ids and exit\n";
    out << "  --validate-pages         Validate page metadata and source paths\n";
    out << "  --source-root <dir>      Repository root used by --validate-pages\n";
    out << "  --smoke-test             Cycle all pages and run gallery self checks\n\n";
    out << "Screenshot protocol (requires --page):\n";
    out << "  --screenshot <file.png>  Save the page without the gallery chrome and exit\n";
    out << "  --screenshot-delay <ms>  Wait before taking the screenshot\n";
    out << "  --size <WxH>             Resize the window before taking the screenshot\n";
    out << "  --variant <name>         Select a page-specific visual variant\n";
    out << "  --language <code>        Override the UI language (en, zh_CN);\n";
    out << "                           defaults to the operating system locale\n";
}

QString findValidationSourceRoot( const QStringList& arguments )
{
    const QString explicitRoot = optionValue( arguments, QStringLiteral( "--source-root" ) );
    if ( !explicitRoot.isEmpty() ) {
        const QFileInfo info( explicitRoot );
        return info.exists() ? info.absoluteFilePath() : QString();
    }

    return GalleryWindow::findSourceRoot();
}

QString defaultGalleryLanguage()
{
    return QLocale::system().language() == QLocale::Chinese
        ? QStringLiteral( "zh_CN" ) : QStringLiteral( "en" );
}

bool installGalleryTranslator( QApplication& app, const QStringList& arguments )
{
    const QString requested = optionValue( arguments, QStringLiteral( "--language" ) );
    const QString language = requested.isEmpty() ? defaultGalleryLanguage() : requested;

    if ( language.compare( QLatin1String( "zh_CN" ), Qt::CaseInsensitive ) != 0
        && language.compare( QLatin1String( "zh" ), Qt::CaseInsensitive ) != 0 ) {
        return false;
    }

    QTranslator* translator = new QTranslator( &app );
    if ( !translator->load( QStringLiteral( ":/i18n/qwt_examples_zh_CN.qm" ) ) ) {
        delete translator;
        return false;
    }

    app.installTranslator( translator );
    return true;
}
}

int main( int argc, char* argv[] )
{
    QStringList arguments;
    arguments.reserve( argc );
    for ( int index = 0; index < argc; ++index )
        arguments += QString::fromLocal8Bit( argv[ index ] );

    qwtExampleSetStartupArguments( arguments );

    if ( arguments.contains( QStringLiteral( "--help" ) )
        || arguments.contains( QStringLiteral( "-h" ) ) ) {
        printUsage();
        return 0;
    }

    const bool listPages = arguments.contains( QStringLiteral( "--list-pages" ) );
    const bool validatePages = arguments.contains( QStringLiteral( "--validate-pages" ) );

    if ( listPages || validatePages ) {
        QCoreApplication app( argc, argv );

        QwtExamplePageRegistry& registry = QwtExamplePageRegistry::instance();

        if ( listPages ) {
            QTextStream out( stdout );
            const QVector< QwtExamplePageDefinition > pages = registry.pages();
            for ( const QwtExamplePageDefinition& page : pages ) {
                out << page.id << '\t' << page.category << '\t'
                    << page.title << '\t' << page.sourcePath << '\n';
            }
        }

        if ( validatePages ) {
            const QString sourceRoot = findValidationSourceRoot( arguments );
            QStringList errors;

            if ( sourceRoot.isEmpty() ) {
                errors += QStringLiteral(
                    "Could not locate the repository root. Pass --source-root <dir>." );
            }

            if ( !registry.validate( &errors, sourceRoot ) )
            {
                QTextStream err( stderr );
                for ( const QString& error : errors )
                    err << "ERROR: " << error << '\n';
                return 1;
            }

            QTextStream out( stdout );
            out << "Validated " << registry.pages().size() << " example pages.\n";
        }

        return 0;
    }

    QCoreApplication::setOrganizationName( QStringLiteral( "Qwt" ) );
    QCoreApplication::setApplicationName( QStringLiteral( "qwt_examples" ) );

    QApplication app( argc, argv );
    installGalleryTranslator( app, arguments );

    QwtExamplePageRegistry& registry = QwtExamplePageRegistry::instance();
    QStringList errors;
    if ( !registry.validateStructure( &errors ) ) {
        for ( const QString& error : errors )
            qCritical( "Invalid example page registration: %s", qPrintable( error ) );
        return 2;
    }

    const bool screenshotMode = arguments.contains( QStringLiteral( "--screenshot" ) );
    const bool smokeTest = arguments.contains( QStringLiteral( "--smoke-test" ) );
    const QString requestedPage = optionValue( arguments, QStringLiteral( "--page" ) );

    if ( screenshotMode && requestedPage.isEmpty() ) {
        qCritical( "--screenshot requires --page <id>." );
        return 2;
    }

    GalleryWindow window;
    const bool persistState = !screenshotMode && !smokeTest;

    if ( !window.initialize( screenshotMode, requestedPage, persistState ) ) {
        if ( !requestedPage.isEmpty() ) {
            qCritical( "Unknown or unavailable example page: %s", qPrintable( requestedPage ) );
        }
        else {
            qCritical( "The example page could not be created." );
        }
        return 2;
    }

    if ( screenshotMode ) {
        window.show();

        QwtExampleScreenshot::start( &window,
            [&window]( const QString& variant )
            {
                QWidget* page = window.currentPage();
                const QwtExamplePageDefinition* definition =
                    QwtExamplePageRegistry::instance().find(
                        window.currentPageId().toLatin1() );

                if ( !page || !definition || !definition->applyVariant
                    || !definition->applyVariant( page, variant ) ) {
                    qWarning( "Unknown screenshot variant: %s", qPrintable( variant ) );
                }
            } );

        return app.exec();
    }

    window.show();

    const QwtExamplePageDefinition* currentDefinition =
        registry.find( window.currentPageId().toLatin1() );

    if ( currentDefinition && currentDefinition->runHeadless && window.currentPage() ) {
        int exitCode = -1;
        if ( currentDefinition->runHeadless( window.currentPage(), arguments, &exitCode ) )
            return exitCode;
    }

    if ( smokeTest ) {
        QTimer::singleShot( 0, &window,
            [&window]()
            {
                QCoreApplication::exit( window.runSmokeTest() );
            } );
    }

    return app.exec();
}
