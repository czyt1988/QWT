/******************************************************************************
 * Retained grid layout demo, entry point.
 *
 * See GridWindow.cpp for the description of the example and for the hooks used
 * by the screenshot variants.
 *****************************************************************************/

#include "GridWindow.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace FigureGrid
{

QWidget* createPage(QWidget* parent)
{
    GridWindow* window = new GridWindow(parent);
    window->setWindowTitle(QStringLiteral("QwtFigure retained grid layout example"));
    window->resize(1280, 820);
    return window;
}

bool applyVariant(QWidget* page, const QString& variant)
{
    GridWindow* window = qobject_cast<GridWindow*>(page);
    if (!window)
        return false;

    // Variants of the documentation screenshots ( see examples/screenshots-manifest.json )
    if (variant == QLatin1String("drag")) {
        // Two real drag sessions through the splitter: the column divider between
        // column 0 and 1, then the row divider between row 0 and 1
        window->dragDivider(0, 120);
        window->dragDivider(2, 26);
    }
    else if (variant == QLatin1String("preview")) {
        // A column divider drag that is still in progress: the screenshot shows
        // the virtual boundary line of the default preview mode, the members keep
        // the geometry they had before the drag
        window->holdDividerDrag(0, 120);
    }
    else if (variant == QLatin1String("live")) {
        // The same drag with the live refresh preview: the tracks are already
        // resized and the members are replotted while the mouse is still down
        window->setLiveDragPreview(true);
        window->holdDividerDrag(0, 120);
    }
    else if (variant == QLatin1String("spacing")) {
        // Wide gaps make the space between the tracks visible; the tracks stay
        // equal so every cell keeps enough room for its titles
        window->applyPreset(QStringLiteral("equal"));
        window->setGridSpacing(0.018, 0.018);
    }
    else if (variant == QLatin1String("reenter")) {
        // Exercises disableGrid() and the re-registration: the members freeze at
        // their geometry while the grid is gone, and a ratio change after the grid
        // was enabled again only moves them when their cells are registered again
        window->leaveGrid();
        window->reenterGrid();
        window->applyPreset(QStringLiteral("golden"));
        window->dragDivider(0, -60);
    }
    else if (variant == QLatin1String("noalign")) {
        // Switches the automatic plot area alignment off: every plot keeps the
        // insets its own labels/titles ask for, so the axis backbones no longer
        // line up with the neighbours of the same column/row
        window->setAxisAlignment(false);
    }
    else {
        return false;
    }

    return true;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/figuregrid", "Figure Grid", "Data & Analysis",
    "examples/gallery/2D/figureGrid/", QwtExampleFeature::Plot,
    QwtExamples::FigureGrid::createPage, QwtExamples::FigureGrid::applyVariant, nullptr, true )
