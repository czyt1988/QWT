/******************************************************************************
 * Qwt 3D line plot example
 *
 * Renders a 3D helix (x = cos t, y = sin t, z = t) as a lit tube swept along
 * the polyline. Demonstrates Qwt3DLine with Tube / Lines / Dots styles,
 * per-vertex colormap coloring (by height), optional point markers, theme
 * integration, and lighting. A LineSettingsDock provides interactive controls
 * for all line properties and data regeneration.
 *****************************************************************************/

#include <QActionGroup>
#include <QComboBox>
#include <QIcon>
#include <QLabel>
#include "../../common/qwt_example_window.h"
#include <QMenu>
#include <QToolBar>

#include "LineSettingsDock.h"
#include "qwt3d_coordsys.h"
#include "qwt3d_line3d.h"
#include "qwt3d_plot.h"
#include "qwt3d_theme.h"
#include "qwt3d_types.h"
#include "../../common/qwt_example_page.h"

namespace QwtExamples
{
namespace Line3D
{

class LineWindow : public QwtExampleWindow
{
public:
    explicit LineWindow(QWidget* parent = nullptr)
        : QwtExampleWindow(parent)
    {
        setWindowTitle(QObject::tr( "Qwt3D Line Plot (3D helix)" ));
        resize(960, 720);

        m_plot = new Qwt3DPlot(this);
        setCentralWidget(m_plot);

        m_line = new Qwt3DLine();
        m_line->attach(m_plot);

        m_plot->setTitle(QObject::tr( "3D helix: (cos t, sin t, t)" ));
        m_plot->setTitleFont("Arial", 12, QFont::Bold);
        m_plot->setTitleColor(RGBA(0.1, 0.1, 0.1, 1.0));

        setupAxes();

        // Lighting
        m_plot->enableLighting(true);
        m_plot->illuminate(0);
        m_plot->setLightComponent(GL_DIFFUSE, 0.7, 0);
        m_plot->setLightComponent(GL_SPECULAR, 0.3, 0);
        m_plot->setShininess(32.0);
        m_plot->setLightRotation(20.0, 30.0, 0.0, 0);
        m_plot->setBackgroundColor(RGBA(1.0, 1.0, 1.0, 1.0));

        m_plot->enableMouse(true);
        m_plot->enableKeyboard(true);
        m_plot->showColorLegend(true);

        // Settings dock — provides line property controls and data regeneration
        m_dock = new LineSettingsDock(this);
        m_dock->setPlot(m_plot);
        m_dock->setLine(m_line);
        addDockWidget(Qt::LeftDockWidgetArea, m_dock);

        // Apply line properties and generate initial data from dock defaults
        m_dock->reapplyAll();

        resetView();
        createToolbar();
    }

private:
    void setupAxes()
    {
        auto* coords = m_plot->coordinates();
        for (unsigned i = 0; i < coords->axes.size(); ++i) {
            coords->axes[i].setMajors(5);
            coords->axes[i].setMinors(2);
        }
        coords->axes[X1].setLabelString("X");
        coords->axes[Y1].setLabelString("Y");
        coords->axes[Z1].setLabelString("Z");
        coords->setStyle(BOX);
    }

    void resetView()
    {
        m_plot->setRotation(40, 0, 20);
        m_plot->setViewportShift(0.0, -0.03);
        m_plot->setScale(1, 1, 1);
        m_plot->setZoom(0.85);
    }

    void createToolbar()
    {
        auto* tb = addToolBar(QObject::tr( "Controls" ));
        tb->setMovable(false);

        // Coord style menu (Box / Frame / None)
        auto* coordGroup = new QActionGroup(this);
        coordGroup->setExclusive(true);
        auto addCoord = [&](const QString& name, COORDSTYLE v, bool checked = false) {
            auto* a = coordGroup->addAction(name);
            a->setCheckable(true);
            a->setChecked(checked);
            a->setData(int(v));
        };
        addCoord(QObject::tr( "Box" ), BOX, true);
        addCoord(QObject::tr( "Frame" ), FRAME);
        addCoord(QObject::tr( "None" ), NOCOORD);
        auto* coordAction = tb->addAction(QObject::tr( "Coord Style" ));
        coordAction->setIcon(QIcon(QStringLiteral(":/icons/coord-style.svg")));
        coordAction->setToolTip(QObject::tr("Choose the coordinate system style: box, frame or none"));
        coordAction->setMenu(new QMenu(tb));
        for (auto* a : coordGroup->actions())
            coordAction->menu()->addAction(a);
        connect(coordGroup, &QActionGroup::triggered, this, [this](QAction* a) {
            m_plot->coordinates()->setStyle(static_cast<COORDSTYLE>(a->data().toInt()));
            m_plot->update();
        });

        tb->addSeparator();

        // Theme selector
        tb->addWidget(new QLabel(QObject::tr( "Theme:" )));
        m_themeCombo = new QComboBox();
        m_themeCombo->addItems(Qwt3DTheme::availablePresets());
        tb->addWidget(m_themeCombo);
        connect(m_themeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int idx) {
            m_plot->applyTheme(m_themeCombo->itemText(idx));
            m_dock->reapplyAll();
            m_plot->update();
        });

        tb->addSeparator();

        auto* lightAction = tb->addAction(QObject::tr( "Lighting" ));
        lightAction->setIcon(QIcon(QStringLiteral(":/icons/lighting.svg")));
        lightAction->setToolTip(QObject::tr("Toggle lighting"));
        lightAction->setCheckable(true);
        lightAction->setChecked(true);
        connect(lightAction, &QAction::toggled, this, [this](bool on) {
            m_plot->enableLighting(on);
            m_plot->update();
        });

        auto* legendAction = tb->addAction(QObject::tr( "Color Legend" ));
        legendAction->setIcon(QIcon(QStringLiteral(":/icons/legend.svg")));
        legendAction->setToolTip(QObject::tr("Show or hide the color legend"));
        legendAction->setCheckable(true);
        legendAction->setChecked(true);
        connect(legendAction, &QAction::toggled, this, [this](bool on) {
            m_plot->showColorLegend(on);
            m_plot->update();
        });

        tb->addSeparator();

        auto* resetAction = tb->addAction(QObject::tr( "Reset View" ), this, [this] { resetView(); });
        resetAction->setIcon(QIcon(QStringLiteral(":/icons/reset-view.svg")));
        resetAction->setToolTip(QObject::tr("Reset the view rotation, shift, scale and zoom"));
    }

    Qwt3DPlot* m_plot = nullptr;
    Qwt3DLine* m_line = nullptr;
    LineSettingsDock* m_dock = nullptr;
    QComboBox* m_themeCombo = nullptr;
};

QWidget* createPage(QWidget* parent)
{
    return new LineWindow(parent);
}

}
}

QWT_EXAMPLE_PAGE(
    "3d/line3d", "3D Line Plot", "3D Plotting",
    "examples/gallery/3D/line3D/", QwtExampleFeature::Plot3D,
    QwtExamples::Line3D::createPage, nullptr, nullptr, true )
