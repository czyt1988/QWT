#include "MainWindow.h"

#include <QApplication>

#include <QString>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Colormap
{

QWidget* createPage(QWidget* parent)
{
    MainWindow* window = new MainWindow(parent);
    window->resize(1500, 900);
    return window;
}

bool runHeadless(QWidget* page, const QStringList& args, int* exitCode)
{
    MainWindow* window = qobject_cast<MainWindow*>(page);
    if (!window)
        return false;

    const int index = args.indexOf("--colormap-export");
    if (index < 0)
        return false;

    const QString directory = (index + 1 < args.size())
        ? args.at(index + 1) : QStringLiteral("colormap_out");

    window->resize(1500, 900);
    QApplication::processEvents();
    *exitCode = window->exportScreenshots(directory) ? 0 : 1;
    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/colormap", "Color Maps", "Data & Analysis",
    "examples/gallery/2D/colormap/", QwtExampleFeature::Plot,
    QwtExamples::Colormap::createPage, nullptr, QwtExamples::Colormap::runHeadless, false )
