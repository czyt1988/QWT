/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "qwt_example_page.h"

#include <QDir>
#include <QRegularExpression>

namespace
{
QStringList& startupArguments()
{
    static QStringList arguments;
    return arguments;
}

bool isSourcePathValid( const QString& sourcePath )
{
    if ( sourcePath.isEmpty() || QDir::isAbsolutePath( sourcePath ) )
        return false;

    if ( !sourcePath.startsWith( QLatin1String( "examples/" ) )
        || !sourcePath.endsWith( QLatin1Char( '/' ) ) )
        return false;

    if ( sourcePath.contains( QLatin1Char( '\\' ) )
        || sourcePath.contains( QLatin1String( "/../" ) )
        || sourcePath.contains( QLatin1String( "/./" ) ) )
        return false;

    return true;
}

bool isIdValid( const QByteArray& id )
{
    static const QRegularExpression expression(
        QStringLiteral( "^[a-z0-9_]+(?:/[a-z0-9_]+)+$" ) );

    return expression.match( QString::fromLatin1( id ) ).hasMatch();
}
}

/*!
  @brief Remember the unmodified command line before QApplication parses it
 */
void qwtExampleSetStartupArguments( const QStringList& arguments )
{
    startupArguments() = arguments;
}

/*!
  @brief Return the unmodified arguments passed to the gallery process
 */
QStringList qwtExampleStartupArguments()
{
    return startupArguments();
}

/*!
  @brief Return the singleton registry
 */
QwtExamplePageRegistry& QwtExamplePageRegistry::instance()
{
    static QwtExamplePageRegistry registry;
    return registry;
}

/*!
  @brief Return the Qwt example features that were compiled into this binary
 */
QwtExampleFeatures QwtExamplePageRegistry::compiledFeatures() const
{
    QwtExampleFeatures features;

#if defined( QWT_EXAMPLE_FEATURE_PLOT ) && QWT_EXAMPLE_FEATURE_PLOT
    features |= QwtExampleFeature::Plot;
#endif
#if defined( QWT_EXAMPLE_FEATURE_POLAR ) && QWT_EXAMPLE_FEATURE_POLAR
    features |= QwtExampleFeature::Polar;
#endif
#if defined( QWT_EXAMPLE_FEATURE_WIDGETS ) && QWT_EXAMPLE_FEATURE_WIDGETS
    features |= QwtExampleFeature::Widgets;
#endif
#if defined( QWT_EXAMPLE_FEATURE_OPENGL ) && QWT_EXAMPLE_FEATURE_OPENGL
    features |= QwtExampleFeature::OpenGL;
#endif
#if defined( QWT_EXAMPLE_FEATURE_PLOT3D ) && QWT_EXAMPLE_FEATURE_PLOT3D
    features |= QwtExampleFeature::Plot3D;
#endif
#if defined( QWT_EXAMPLE_FEATURE_SVG ) && QWT_EXAMPLE_FEATURE_SVG
    features |= QwtExampleFeature::Svg;
#endif

    return features;
}

/*!
  @brief Add a page definition

  Invalid or duplicate definitions are remembered and reported by validate().
  They are not visible in the category tree.
 */
void QwtExamplePageRegistry::add( const QwtExamplePageDefinition& definition )
{
    const QString label = QString::fromLatin1( definition.id );

    if ( definition.id.isEmpty() ) {
        m_registrationErrors += QStringLiteral( "A page registration has an empty id." );
        return;
    }

    if ( find( definition.id ) ) {
        m_registrationErrors += QStringLiteral( "Duplicate page id: %1" ).arg( label );
        return;
    }

    const QwtExampleFeatures missing =
        definition.requiredFeatures & ~compiledFeatures();

    if ( missing ) {
        m_registrationErrors += QStringLiteral(
            "Page '%1' requires features that are not available in this build." ).arg( label );
        return;
    }

    m_pages += definition;
}

/*!
  @brief Return all registered pages in registration order
 */
QVector< QwtExamplePageDefinition > QwtExamplePageRegistry::pages() const
{
    return m_pages;
}

/*!
  @brief Find a page by its stable id
  @return Pointer to the registered page, or nullptr when unknown
 */
const QwtExamplePageDefinition* QwtExamplePageRegistry::find( const QByteArray& id ) const
{
    for ( const QwtExamplePageDefinition& page : m_pages ) {
        if ( page.id == id )
            return &page;
    }

    return nullptr;
}

/*!
  @brief Validate page metadata without requiring a source checkout
 */
bool QwtExamplePageRegistry::validateStructure( QStringList* errors ) const
{
    QStringList messages = m_registrationErrors;

    for ( const QwtExamplePageDefinition& page : m_pages ) {
        const QString label = QString::fromLatin1( page.id );

        if ( !isIdValid( page.id ) )
            messages += QStringLiteral( "Invalid page id: %1" ).arg( label );
        if ( page.title.trimmed().isEmpty() )
            messages += QStringLiteral( "Page '%1' has no title." ).arg( label );
        if ( page.category.trimmed().isEmpty() )
            messages += QStringLiteral( "Page '%1' has no category." ).arg( label );
        if ( !isSourcePathValid( page.sourcePath ) ) {
            messages += QStringLiteral(
                "Page '%1' has an invalid source path: %2" ).arg( label, page.sourcePath );
        }
        if ( page.create == nullptr )
            messages += QStringLiteral( "Page '%1' has no factory." ).arg( label );
        if ( ( page.requiredFeatures & ~compiledFeatures() ) != 0u ) {
            messages += QStringLiteral(
                "Page '%1' requires a feature that is not compiled in." ).arg( label );
        }
    }

    if ( errors )
        *errors = messages;

    return messages.isEmpty();
}

/*!
  @brief Validate metadata and, optionally, the source directories
  @param[out] errors Human readable validation errors
  @param sourceRoot Repository root used to check sourcePath entries
 */
bool QwtExamplePageRegistry::validate( QStringList* errors, const QString& sourceRoot ) const
{
    QStringList messages;
    validateStructure( &messages );

    if ( !sourceRoot.isEmpty() ) {
        const QDir root( sourceRoot );
        for ( const QwtExamplePageDefinition& page : m_pages ) {
            if ( !isSourcePathValid( page.sourcePath ) )
                continue;

            if ( !root.exists( page.sourcePath ) ) {
                messages += QStringLiteral(
                    "Source directory for page '%1' does not exist: %2" )
                    .arg( QString::fromLatin1( page.id ), page.sourcePath );
            }
        }
    }

    if ( errors )
        *errors = messages;

    return messages.isEmpty();
}

/*!
  @brief Register a page during static initialization
 */
QwtExamplePageRegistrar::QwtExamplePageRegistrar( const QwtExamplePageDefinition& definition )
{
    QwtExamplePageRegistry::instance().add( definition );
}
