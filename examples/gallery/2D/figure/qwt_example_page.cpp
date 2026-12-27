#include "MainWindow.h"
#include "../../common/qwt_example_page.h"

/**
 * @brief 创建一个寄生轴
 * @param figure
 */

namespace QwtExamples
{
namespace Figure
{

void createGrid32_parasitePlot(QwtFigure* figure);

QWidget* createPage(QWidget* parent)
{
    MainWindow* window = new MainWindow(parent);
    window->setWindowTitle("QwtFigure Layout Example with Log Scales");
    window->resize(1200, 800);
    return window;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/figure", "Figure Layout", "Data & Analysis",
    "examples/gallery/2D/figure/", QwtExampleFeature::Plot,
    QwtExamples::Figure::createPage, nullptr, nullptr, true )
