#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace FigureSurface3D
{

QWidget* createPage(QWidget* parent)
{
    return new MainWindow(parent);
}

}
}

QWT_EXAMPLE_PAGE(
    "3d/figuresurface3d", "Surface in Figure", "Plot Containers",
    "examples/gallery/3D/figureSurface3D/", QwtExampleFeature::Plot3D,
    QwtExamples::FigureSurface3D::createPage, nullptr, nullptr, true )
