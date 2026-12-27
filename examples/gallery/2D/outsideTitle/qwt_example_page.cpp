#include "MainWindow.h"
#include <QDir>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace OutsideTitle
{

QWidget* createPage(QWidget* parent)
{
    return new MainWindow(parent);
}

bool runHeadless(QWidget* page, const QStringList& args, int* exitCode)
{
    MainWindow* window = qobject_cast<MainWindow*>(page);
    if (!window)
        return false;

    // Headless verification mode: write grabs and renderer exports into a
    // directory, then quit. Usage: outsideTitle --export <dir>
    const int exportIdx       = args.indexOf(QStringLiteral("--export"));
    if (exportIdx < 0)
        return false;

    const QString dir = (exportIdx + 1 < args.size())
        ? args.at(exportIdx + 1) : QStringLiteral(".");
    QDir().mkpath(dir);
    *exitCode = window->runSelfTest(dir) ? 0 : 1;
    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/outsidetitle", "Outside Axis Titles", "Core Plotting",
    "examples/gallery/2D/outsideTitle/", QwtExampleFeature::Plot,
    QwtExamples::OutsideTitle::createPage, nullptr, QwtExamples::OutsideTitle::runHeadless, false )
