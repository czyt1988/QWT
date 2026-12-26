#ifndef QWT_EXAMPLE_PAGE_H
#define QWT_EXAMPLE_PAGE_H

/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include <QByteArray>
#include <QFlags>
#include <QString>
#include <QStringList>
#include <QVector>

class QWidget;

/*!
  @brief Optional Qwt modules used by a gallery page

  The feature flags describe hard build requirements. A page is only
  registered and shown when all of its required features were compiled
  into the example browser.
 */
enum class QwtExampleFeature : unsigned int
{
    Plot = 1u << 0,
    Polar = 1u << 1,
    Widgets = 1u << 2,
    OpenGL = 1u << 3,
    Plot3D = 1u << 4,
    Svg = 1u << 5
};

Q_DECLARE_FLAGS( QwtExampleFeatures, QwtExampleFeature )
Q_DECLARE_OPERATORS_FOR_FLAGS( QwtExampleFeatures )

typedef QWidget* (*QwtExamplePageFactory)( QWidget* parent );
typedef bool (*QwtExampleVariantHandler)( QWidget* page, const QString& variant );
typedef bool (*QwtExampleHeadlessHandler)( QWidget* page, const QStringList& arguments, int* exitCode );

/*!
  @brief Description and factory of one example page

  The registration data is the single source for the category tree,
  the status bar source path and the lazy page creation.
 */
struct QwtExamplePageDefinition
{
    QByteArray id;
    QString title;
    QString category;
    QString sourcePath;
    QwtExampleFeatures requiredFeatures;
    QwtExamplePageFactory create;
    QwtExampleVariantHandler applyVariant;
    QwtExampleHeadlessHandler runHeadless;
    bool heavy;
};

/*!
  @brief Process-wide list of registered example pages

  Pages register themselves during static initialization. The registry is
  intentionally independent from the gallery window so that validation and
  command line modes can inspect it without creating any page.
 */
class QwtExamplePageRegistry
{
  public:
    static QwtExamplePageRegistry& instance();

    void add( const QwtExamplePageDefinition& definition );

    QVector< QwtExamplePageDefinition > pages() const;
    const QwtExamplePageDefinition* find( const QByteArray& id ) const;

    QwtExampleFeatures compiledFeatures() const;

    bool validate( QStringList* errors, const QString& sourceRoot = QString() ) const;
    bool validateStructure( QStringList* errors ) const;

  private:
    QwtExamplePageRegistry() = default;

    QVector< QwtExamplePageDefinition > m_pages;
    QStringList m_registrationErrors;
};

/*!
  @brief Helper used by the QWT_EXAMPLE_PAGE macro
 */
class QwtExamplePageRegistrar
{
  public:
    explicit QwtExamplePageRegistrar( const QwtExamplePageDefinition& definition );
};

// Store the unmodified process arguments before QApplication consumes options
// such as --style, which are also used by individual examples.
void qwtExampleSetStartupArguments( const QStringList& arguments );
QStringList qwtExampleStartupArguments();

/*!
  @brief Register an example page in a translation unit

  The first five arguments are parsed by the gallery CMakeLists.txt to decide
  whether a page can be compiled with the current feature configuration.
  Keep the feature expression a plain sequence of `QwtExampleFeature` values
  joined with `|` and avoid commas inside the arguments.

  @param id Stable, repository-unique identifier, for example "2d/sinusplot"
  @param title Human readable title shown in the category tree
  @param category Functional group, not the source directory
  @param sourcePath Repository-relative source directory with a trailing '/'
  @param features Required Qwt example feature flags
  @param create Factory returning the page widget
  @param variant Optional screenshot variant handler (may be nullptr)
  @param headless Optional page-specific headless command handler (may be nullptr)
  @param heavy True for pages with a large data set, threads or an OpenGL context
 */
#define QWT_EXAMPLE_PAGE( id, title, category, sourcePath, features, create, variant, headless, heavy ) \
    namespace \
    { \
        const QwtExamplePageRegistrar qwtExamplePageRegistrar( \
            QwtExamplePageDefinition{ \
                QByteArray( id ), QStringLiteral( title ), QStringLiteral( category ), \
                QStringLiteral( sourcePath ), QwtExampleFeatures( features ), \
                create, variant, headless, heavy } ); \
    }

#endif
