#include <QSurfaceFormat>
#include <QTimer>

#include "MainWindow.h"
#include "../../common/qwt_example_page.h"


namespace QwtExamples
{
namespace Waterfall3D
{

QWidget* createPage(QWidget* parent)
{
    // Match the other 3D examples: 24 bit depth, 8 bit stencil, 4x MSAA
    QSurfaceFormat format;
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);

    MainWindow* window = new MainWindow(parent);

    const QStringList args = qwtExampleStartupArguments();
    const int capIdx = args.indexOf("--capacity");
    if (capIdx >= 0 && capIdx + 1 < args.size())
        window->setTraceCapacity(args.at(capIdx + 1).toInt());
    const int styleIdx = args.indexOf("--style");
    if (styleIdx >= 0 && styleIdx + 1 < args.size())
        window->setStyleIndex(args.at(styleIdx + 1).toInt());

    return window;
}

bool runHeadless(QWidget* page, const QStringList& args, int*)
{
    MainWindow* window = qobject_cast<MainWindow*>(page);
    if (!window)
        return false;

    const int selftestIdx = args.indexOf("--selftest");
    if (selftestIdx >= 0) {
        const QString dir = (selftestIdx + 1 < args.size())
            ? args.at(selftestIdx + 1) : QString();
        QTimer::singleShot(0, window, [window, dir]() { window->runSelfTest(dir); });
    }

    // Unattended fps benchmark: after the window has filled and the fps
    // meter settled, print one line "FPS: <value>" and exit.
    const int fpsIdx = args.indexOf("--fps");
    if (fpsIdx >= 0) {
        QTimer::singleShot(12000, window, [window]() {
            qInfo("FPS: %s", window->statusLine().toLatin1().constData());
            QCoreApplication::quit();
        });
    }

    return false;
}

}
}

QWT_EXAMPLE_PAGE(
    "3d/waterfall3d", "Live 3D Waterfall", "3D Plotting",
    "examples/gallery/3D/waterfall3D/", QwtExampleFeature::Plot3D,
    QwtExamples::Waterfall3D::createPage, nullptr, QwtExamples::Waterfall3D::runHeadless, true )
