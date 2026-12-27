#include <QDockWidget>
#include <QSurfaceFormat>

#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Qwtplot3d
{

QWidget* createPage(QWidget* parent)
{
    // Set high-DPI attributes for sharp rendering
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4); // 4x MSAA for smooth edges
    QSurfaceFormat::setDefaultFormat(format);

    return new MainWindow(parent);
}

bool applyVariant(QWidget* page, const QString& variant)
{
    // Screenshot variant without the settings dock: the plain 3D view,
    // matching the landscape layout of the historical simpleplot3D image
    if (variant != QLatin1String("plot"))
        return false;

    const QList<QDockWidget*> docks = page->findChildren<QDockWidget*>();
    for ( QDockWidget* dock : docks )
        dock->hide();
    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "3d/qwtplot3d", "3D Surface Plot", "3D Plotting",
    "examples/gallery/3D/qwtplot3d/", QwtExampleFeature::Plot3D,
    QwtExamples::Qwtplot3d::createPage, QwtExamples::Qwtplot3d::applyVariant, nullptr, true )
