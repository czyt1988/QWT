#include "MainWindow.h"

#include <QApplication>

#include <cstdio>
#include <cstdlib>

#include <QByteArray>
#include <QString>
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Colormap
{

namespace
{
    const QString kScreenshotOption = QStringLiteral("--screenshot");

    // Usage: colormap [--screenshot <directory>]
    //
    // In screenshot mode one PNG is written per preset ( plus overview.png
    // and colormap.png ) and the application exits without showing a window.
    QString screenshotDirectory(int argc, char* argv[])
    {
        for (int i = 1; i < argc; i++)
        {
            const QString argument = QString::fromLocal8Bit(argv[ i ]);

            if (argument.startsWith(kScreenshotOption + QLatin1Char('=')))
                return argument.mid(kScreenshotOption.size() + 1);

            if (argument == kScreenshotOption && i + 1 < argc)
                return QString::fromLocal8Bit(argv[ i + 1 ]);
        }

        return QString();
    }

    void printUsage()
    {
        printf("Usage: colormap [--screenshot <directory>]\n");
        printf("  Without arguments all 22 colormap presets are shown in a window.\n");
        printf("  With --screenshot <directory> one PNG per preset is written to <directory>.\n");
    }

    /**
        @brief Prepare the platform plugin for the screenshot mode
        @details The exported images are rendered by the paint engine of the
                 platform plugin, what also decides about the fonts of the
                 text: the offscreen plugin has no font database and falls
                 back to a box for every character. Therefore the platform
                 of the window system is used whenever there is one, and the
                 offscreen plugin only when there is none ( headless CI ),
                 where it is the only way to write the images at all.

                 An explicitly set QT_QPA_PLATFORM always wins.
     */
    void preparePlatformForScreenshotMode()
    {
        if (!qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
            return;

#if defined(Q_OS_WIN) || defined(Q_OS_MACOS)
        // A window system is always available on the desktop platforms
        return;
#else
        if (std::getenv("DISPLAY") == nullptr && std::getenv("WAYLAND_DISPLAY") == nullptr)
            qputenv("QT_QPA_PLATFORM", QByteArrayLiteral("offscreen"));
#endif
    }
}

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
    "examples/2D/colormap/", QwtExampleFeature::Plot,
    QwtExamples::Colormap::createPage, nullptr, QwtExamples::Colormap::runHeadless, false )
