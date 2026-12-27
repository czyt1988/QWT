#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

// The screenshot variants select the interesting windows of the example:
// with 100,000 samples the downsampling is active at the full range, while
// a zoomed window can be below the filter threshold, where all methods fall
// back to painting every sample ( --screenshot <file> --variant <name> )

namespace QwtExamples
{
namespace Curvesmoothing
{

QWidget* createPage(QWidget* parent)
{
    MainWindow* window = new MainWindow(parent);
    window->resize(1400, 800);
    return window;
}

bool applyVariant(QWidget* page, const QString& variant)
{
    MainWindow* window = qobject_cast<MainWindow*>(page);
    if (!window)
        return false;

    if (variant == QLatin1String("zoom-hump"))
        window->zoomToSampleWindow(30000.0, 30000.0);
    else if (variant == QLatin1String("zoom-narrow-peak"))
        window->zoomToSampleWindow(15000.0, 1200.0);
    else if (variant == QLatin1String("zoom-dip"))
        window->zoomToSampleWindow(45000.0, 600.0);
    else if (variant == QLatin1String("no-downsampling"))
        window->setDownsampleMethod(MainWindow::DownsampleNone);
    else
        return false;

    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/curvesmoothing", "Curve Smoothing", "Data & Analysis",
    "examples/gallery/2D/curvesmoothing/", QwtExampleFeature::Plot,
    QwtExamples::Curvesmoothing::createPage, QwtExamples::Curvesmoothing::applyVariant, nullptr, true )
