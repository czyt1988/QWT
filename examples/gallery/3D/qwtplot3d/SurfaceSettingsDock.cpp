#include "SurfaceSettingsDock.h"

#include <QCheckBox>
#include <QColorDialog>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QScrollArea>
#include <QSlider>
#include <QSpinBox>
#include <QTabWidget>
#include <QVBoxLayout>

#include "qwt3d_axis.h"
#include "qwt3d_colormap_color.h"
#include "qwt3d_colorlegend.h"
#include "qwt3d_coordsys.h"
#include "qwt3d_enrichment_std.h"
#include "qwt3d_plot.h"
#include "qwt3d_surface.h"
#include "qwt3d_theme.h"
#include "qwt3d_types.h"

#include "qwt_colormap_preset.h"

// ---------------------------------------------------------------------------
// Color conversion helpers
// ---------------------------------------------------------------------------

namespace QwtExamples
{
namespace Qwtplot3d
{

static QColor rgbaToQColor(const RGBA& rgba)
{
    return QColor(qRound(rgba.r * 255), qRound(rgba.g * 255), qRound(rgba.b * 255), qRound(rgba.a * 255));
}

static RGBA qColorToRGBA(const QColor& c)
{
    return RGBA(c.redF(), c.greenF(), c.blueF(), c.alphaF());
}

static void styleColorButton(QPushButton* btn, const QColor& color)
{
    btn->setStyleSheet(QString("background-color: %1; border: 1px solid #888; min-height: 20px;")
                                .arg(color.name()));
}

// ---------------------------------------------------------------------------
// Axis name lookup
// ---------------------------------------------------------------------------
static const char* s_axisNames[] = {
    "X1", "Y1", "Z1", "X2", "X3", "X4", "Y4", "Y3", "Y2", "Z2", "Z4", "Z3"
};

QString SurfaceSettingsDock::axisName(int axis)
{
    if (axis >= 0 && axis < 12)
        return QString::fromLatin1(s_axisNames[axis]);
    return QStringLiteral("?");
}

// ---------------------------------------------------------------------------
// Constructor / Destructor
// ---------------------------------------------------------------------------
SurfaceSettingsDock::SurfaceSettingsDock(QWidget* parent)
    : QDockWidget(QObject::tr( "3D Settings" ), parent)
{
    setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);

    m_tabs = new QTabWidget(this);
    m_tabs->addTab(createSurfaceTab(), QObject::tr( "Surface" ));
    m_tabs->addTab(createAxesTab(), QObject::tr( "Axes" ));
    m_tabs->addTab(createLegendTab(), QObject::tr( "Legend" ));
    m_tabs->addTab(createViewLightTab(), QObject::tr( "View & Light" ));
    m_tabs->addTab(createEnrichmentsTab(), QObject::tr( "Enrichments" ));

    QScrollArea* scroll = new QScrollArea(this);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidgetResizable(true);
    scroll->setWidget(m_tabs);
    setWidget(scroll);
}

SurfaceSettingsDock::~SurfaceSettingsDock()
{
    // m_colorFunctor is owned by the surface; enrichments are owned by the surface too
}

// ---------------------------------------------------------------------------
// Set plot/surface
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::setPlot(Qwt3DPlot* plot)
{
    m_plot = plot;
}

void SurfaceSettingsDock::setSurface(Qwt3DSurface* surface)
{
    m_surface = surface;

    if (m_surface && m_plot) {
        // Create and attach the color functor
        m_colorFunctor = new Qwt3DColorMapColor(QStringLiteral("viridis"), 256);
        m_surface->setDataColor(m_colorFunctor);
    }
}

// ---------------------------------------------------------------------------
// Re-apply all settings (call after data switch)
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::reapplyAll()
{
    if (!m_plot || !m_surface)
        return;

    // Surface tab
    onPlotStyleChanged(m_plotStyleCombo->currentIndex());
    onFloorStyleChanged(m_floorStyleCombo->currentIndex());
    onShadingChanged(m_shadingCombo->currentIndex());
    applyMeshColor();
    onMeshLineWidth(m_meshLineWidthSpin->value());
    onSmoothMesh(m_smoothMeshCheck->isChecked());
    onIsolines(m_isolinesSpin->value());
    onPolygonOffset(m_polygonOffsetSpin->value());
    onResolution(m_resolutionSpin->value());
    onShowNormals(m_showNormalsCheck->isChecked());
    onNormalLength(m_normalLengthSpin->value());
    onNormalQuality(m_normalQualitySpin->value());

    // Rebuild color functor with current preset.
    // applyTheme() replaces the surface's color functor (destroying the old one),
    // so m_colorFunctor may be a dangling pointer — always create a fresh one.
    m_colorFunctor = new Qwt3DColorMapColor(m_colorPresetCombo->currentText(), 256);
    m_surface->setDataColor(m_colorFunctor);
    onColorAlpha(m_colorAlphaSlider->value());

    // Axes tab
    loadAxisValues();
    applyAxesColor();
    applyGridLinesColor();
    onAutoDecoration(m_autoDecorationCheck->isChecked());
    onTickPositionChanged(m_tickPositionCombo->currentIndex());
    onLineSmooth(m_lineSmoothCheck->isChecked());
    onGridSideToggled();

    // Interior grid
    applyInteriorGridLinesColor();
    onInteriorGridMajorWidth(m_interiorGridMajWidthSpin->value());
    onInteriorGridMinorWidth(m_interiorGridMinWidthSpin->value());
    onInteriorGridSideToggled();

    // Legend tab
    syncLegendLimitsToData();
    onLegendPositionChanged(m_legendPositionCombo->currentIndex());
    onLegendOrientationChanged(m_legendOrientationCombo->currentIndex());
    onLegendScalePositionChanged(m_legendScalePosCombo->currentIndex());
    onLegendDrawScale(m_legendDrawScaleCheck->isChecked());
    onLegendDrawNumbers(m_legendDrawNumbersCheck->isChecked());
    onLegendAutoScale(m_legendAutoScaleCheck->isChecked());
    onLegendMajors(m_legendMajorsSpin->value());
    onLegendMinors(m_legendMinorsSpin->value());
    onLegendTitleChanged(m_legendTitleEdit->text());
    onLegendLimitStart(m_legendLimitStartSpin->value());

    // View & Light tab
    onRotationChanged();
    onShiftChanged();
    onViewportShiftChanged();
    onScaleChanged();
    onZoomChanged(m_zoomSpin->value());
    onAspectRatioChanged(m_aspectRatioCombo->currentIndex());
    applyBackgroundColor();
    onLightingEnabled(m_lightingCheck->isChecked());
    onLightRotationChanged();
    onLightShiftChanged();
    onShininess(m_shininessSpin->value());
    onTitleChanged(m_titleEdit->text());
    applyTitleColor();
    onTitlePositionChanged();

    updatePlot();
}

// ---------------------------------------------------------------------------
// Sync UI controls from a theme (call before reapplyAll after a theme switch)
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::syncFromTheme(const Qwt3DTheme& theme)
{
    if (!m_plot || !m_surface)
        return;

    // --- Surface tab ---
    // Map PLOTSTYLE enum to combo index (combo order differs from enum order)
    m_plotStyleCombo->blockSignals(true);
    switch (theme.plotStyle()) {
    case WIREFRAME:  m_plotStyleCombo->setCurrentIndex(0); break;
    case FILLED:     m_plotStyleCombo->setCurrentIndex(1); break;
    case FILLEDMESH: m_plotStyleCombo->setCurrentIndex(2); break;
    case HIDDENLINE: m_plotStyleCombo->setCurrentIndex(3); break;
    case QWT3D_POINTS: m_plotStyleCombo->setCurrentIndex(4); break;
    default: break;
    }
    m_plotStyleCombo->blockSignals(false);

    m_shadingCombo->blockSignals(true);
    m_shadingCombo->setCurrentIndex(theme.shading() == FLAT ? 0 : 1);
    m_shadingCombo->blockSignals(false);

    setColorButton(m_meshColorBtn, rgbaToQColor(theme.meshColor()));

    m_meshLineWidthSpin->blockSignals(true);
    m_meshLineWidthSpin->setValue(theme.meshLineWidth());
    m_meshLineWidthSpin->blockSignals(false);

    m_smoothMeshCheck->blockSignals(true);
    m_smoothMeshCheck->setChecked(theme.smoothMesh());
    m_smoothMeshCheck->blockSignals(false);

    m_colorPresetCombo->blockSignals(true);
    m_colorPresetCombo->setCurrentText(theme.dataColorPreset());
    m_colorPresetCombo->blockSignals(false);

    // --- Axes tab ---
    setColorButton(m_axesColorBtn, rgbaToQColor(theme.axesColor()));
    setColorButton(m_gridLinesColorBtn, rgbaToQColor(theme.gridLinesColor()));
    setColorButton(m_interiorGridLinesColorBtn, rgbaToQColor(theme.interiorGridLinesColor()));

    m_interiorGridMajWidthSpin->blockSignals(true);
    m_interiorGridMinWidthSpin->blockSignals(true);
    m_interiorGridMajWidthSpin->setValue(theme.interiorGridMajorWidth());
    m_interiorGridMinWidthSpin->setValue(theme.interiorGridMinorWidth());
    m_interiorGridMajWidthSpin->blockSignals(false);
    m_interiorGridMinWidthSpin->blockSignals(false);

    // --- View & Light tab ---
    setColorButton(m_bgColorBtn, rgbaToQColor(theme.backgroundColor()));

    m_lightingCheck->blockSignals(true);
    m_lightingCheck->setChecked(theme.lightingPreset() != Qwt3DTheme::NoLighting);
    m_lightingCheck->blockSignals(false);

    // Light rotation is set inside Qwt3DTheme::apply() directly on the plot,
    // so read the effective values back from the plot.
    m_lightRotXSpin->blockSignals(true);
    m_lightRotYSpin->blockSignals(true);
    m_lightRotZSpin->blockSignals(true);
    m_lightRotXSpin->setValue(m_plot->xLightRotation(0));
    m_lightRotYSpin->setValue(m_plot->yLightRotation(0));
    m_lightRotZSpin->setValue(m_plot->zLightRotation(0));
    m_lightRotXSpin->blockSignals(false);
    m_lightRotYSpin->blockSignals(false);
    m_lightRotZSpin->blockSignals(false);

    m_shininessSpin->blockSignals(true);
    m_shininessSpin->setValue(theme.shininess());
    m_shininessSpin->blockSignals(false);

    setColorButton(m_titleColorBtn, rgbaToQColor(theme.titleColor()));
}

// ---------------------------------------------------------------------------
// Tab 1: Surface
// ---------------------------------------------------------------------------
QWidget* SurfaceSettingsDock::createSurfaceTab()
{
    auto* w = new QWidget;
    auto* form = new QFormLayout(w);

    m_plotStyleCombo = new QComboBox;
    m_plotStyleCombo->addItems({QObject::tr( "Wireframe" ), QObject::tr( "Filled" ),
                                QObject::tr( "FilledMesh" ), QObject::tr( "HiddenLine" ),
                                QObject::tr( "Points" )});
    m_plotStyleCombo->setCurrentIndex(2); // FILLEDMESH
    connect(m_plotStyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onPlotStyleChanged);
    form->addRow(QObject::tr( "Plot Style:" ), m_plotStyleCombo);

    m_floorStyleCombo = new QComboBox;
    m_floorStyleCombo->addItems({QObject::tr( "No Floor" ), QObject::tr( "Floor Iso" ),
                                 QObject::tr( "Floor Data" )});
    m_floorStyleCombo->setCurrentIndex(1); // FLOORISO
    connect(m_floorStyleCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onFloorStyleChanged);
    form->addRow(QObject::tr( "Floor Style:" ), m_floorStyleCombo);

    m_shadingCombo = new QComboBox;
    m_shadingCombo->addItems({QObject::tr( "Flat" ), QObject::tr( "Gouraud" )});
    m_shadingCombo->setCurrentIndex(1); // GOURAUD
    connect(m_shadingCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onShadingChanged);
    form->addRow(QObject::tr( "Shading:" ), m_shadingCombo);

    // --- Mesh properties ---
    auto* meshGroup = new QGroupBox(QObject::tr( "Mesh" ));
    auto* meshForm = new QFormLayout(meshGroup);

    m_meshColorBtn = new QPushButton(QObject::tr( "Choose..." ));
    styleColorButton(m_meshColorBtn, QColor(0, 0, 0));
    connect(m_meshColorBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onMeshColor);
    meshForm->addRow(QObject::tr( "Mesh Color:" ), m_meshColorBtn);

    m_meshLineWidthSpin = new QDoubleSpinBox;
    m_meshLineWidthSpin->setRange(0.1, 5.0);
    m_meshLineWidthSpin->setSingleStep(0.1);
    m_meshLineWidthSpin->setValue(0.5);
    connect(m_meshLineWidthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onMeshLineWidth);
    meshForm->addRow(QObject::tr( "Line Width:" ), m_meshLineWidthSpin);

    m_smoothMeshCheck = new QCheckBox(QObject::tr( "Smooth" ));
    connect(m_smoothMeshCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onSmoothMesh);
    meshForm->addRow(QString(), m_smoothMeshCheck);

    m_isolinesSpin = new QSpinBox;
    m_isolinesSpin->setRange(0, 50);
    m_isolinesSpin->setValue(10);
    connect(m_isolinesSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onIsolines);
    meshForm->addRow(QObject::tr( "Isolines:" ), m_isolinesSpin);

    m_polygonOffsetSpin = new QDoubleSpinBox;
    m_polygonOffsetSpin->setRange(0.0, 2.0);
    m_polygonOffsetSpin->setSingleStep(0.1);
    m_polygonOffsetSpin->setValue(0.8);
    connect(m_polygonOffsetSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onPolygonOffset);
    meshForm->addRow(QObject::tr( "Polygon Offset:" ), m_polygonOffsetSpin);

    form->addRow(meshGroup);

    // --- Data color ---
    auto* colorGroup = new QGroupBox(QObject::tr( "Data Color" ));
    auto* colorForm = new QFormLayout(colorGroup);

    m_colorPresetCombo = new QComboBox;
    m_colorPresetCombo->addItems(QwtColorMapPreset::availablePresets());
    m_colorPresetCombo->setCurrentText(QStringLiteral("viridis"));
    connect(m_colorPresetCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onColorPresetChanged);
    colorForm->addRow(QObject::tr( "Preset:" ), m_colorPresetCombo);

    auto* alphaLayout = new QHBoxLayout;
    m_colorAlphaSlider = new QSlider(Qt::Horizontal);
    m_colorAlphaSlider->setRange(0, 255);
    m_colorAlphaSlider->setValue(255);
    connect(m_colorAlphaSlider, &QSlider::valueChanged, this, &SurfaceSettingsDock::onColorAlpha);
    alphaLayout->addWidget(m_colorAlphaSlider);
    colorForm->addRow(QObject::tr( "Alpha:" ), alphaLayout);

    form->addRow(colorGroup);

    // --- Resolution ---
    m_resolutionSpin = new QSpinBox;
    m_resolutionSpin->setRange(1, 20);
    m_resolutionSpin->setValue(1);
    connect(m_resolutionSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onResolution);
    form->addRow(QObject::tr( "Resolution:" ), m_resolutionSpin);

    // --- Normals ---
    auto* normalsGroup = new QGroupBox(QObject::tr( "Normals" ));
    auto* normalsForm = new QFormLayout(normalsGroup);

    m_showNormalsCheck = new QCheckBox(QObject::tr( "Show" ));
    connect(m_showNormalsCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onShowNormals);
    normalsForm->addRow(QString(), m_showNormalsCheck);

    m_normalLengthSpin = new QDoubleSpinBox;
    m_normalLengthSpin->setRange(0.0, 1.0);
    m_normalLengthSpin->setSingleStep(0.05);
    m_normalLengthSpin->setValue(0.1);
    connect(m_normalLengthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onNormalLength);
    normalsForm->addRow(QObject::tr( "Length:" ), m_normalLengthSpin);

    m_normalQualitySpin = new QSpinBox;
    m_normalQualitySpin->setRange(3, 20);
    m_normalQualitySpin->setValue(3);
    connect(m_normalQualitySpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onNormalQuality);
    normalsForm->addRow(QObject::tr( "Quality:" ), m_normalQualitySpin);

    form->addRow(normalsGroup);

    return w;
}

// ---------------------------------------------------------------------------
// Tab 2: Axes
// ---------------------------------------------------------------------------
QWidget* SurfaceSettingsDock::createAxesTab()
{
    auto* w = new QWidget;
    auto* form = new QFormLayout(w);

    // --- Per-axis section ---
    auto* axisGroup = new QGroupBox(QObject::tr( "Individual Axis" ));
    auto* axisForm = new QFormLayout(axisGroup);

    m_axisSelector = new QComboBox;
    for (int i = 0; i < 12; ++i)
        m_axisSelector->addItem(axisName(i));
    m_axisSelector->setCurrentIndex(2); // Z1
    connect(m_axisSelector, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onAxisSelectionChanged);
    axisForm->addRow(QObject::tr( "Axis:" ), m_axisSelector);

    m_axisLabelEdit = new QLineEdit;
    connect(m_axisLabelEdit, &QLineEdit::textChanged, this, &SurfaceSettingsDock::onAxisLabelChanged);
    axisForm->addRow(QObject::tr( "Label:" ), m_axisLabelEdit);

    m_axisMajorsSpin = new QSpinBox;
    m_axisMajorsSpin->setRange(1, 20);
    m_axisMajorsSpin->setValue(5);
    connect(m_axisMajorsSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onAxisMajors);
    axisForm->addRow(QObject::tr( "Majors:" ), m_axisMajorsSpin);

    m_axisMinorsSpin = new QSpinBox;
    m_axisMinorsSpin->setRange(0, 20);
    m_axisMinorsSpin->setValue(4);
    connect(m_axisMinorsSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onAxisMinors);
    axisForm->addRow(QObject::tr( "Minors:" ), m_axisMinorsSpin);

    m_axisNumbersCheck = new QCheckBox(QObject::tr( "Show Numbers" ));
    m_axisNumbersCheck->setChecked(true);
    connect(m_axisNumbersCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onAxisNumbers);
    axisForm->addRow(QString(), m_axisNumbersCheck);

    m_axisScalingCheck = new QCheckBox(QObject::tr( "Show Scale" ));
    m_axisScalingCheck->setChecked(true);
    connect(m_axisScalingCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onAxisScaling);
    axisForm->addRow(QString(), m_axisScalingCheck);

    m_axisAutoScaleCheck = new QCheckBox(QObject::tr( "Auto Scale" ));
    m_axisAutoScaleCheck->setChecked(true);
    connect(m_axisAutoScaleCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onAxisAutoScale);
    axisForm->addRow(QString(), m_axisAutoScaleCheck);

    m_axisScaleTypeCombo = new QComboBox;
    m_axisScaleTypeCombo->addItems({QObject::tr( "Linear" ), QObject::tr( "Log10" )});
    connect(m_axisScaleTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onAxisScaleTypeChanged);
    axisForm->addRow(QObject::tr( "Scale Type:" ), m_axisScaleTypeCombo);

    m_axisLineWidthSpin = new QDoubleSpinBox;
    m_axisLineWidthSpin->setRange(0.1, 10.0);
    m_axisLineWidthSpin->setSingleStep(0.1);
    m_axisLineWidthSpin->setValue(1.0);
    connect(m_axisLineWidthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onAxisLineWidth);
    axisForm->addRow(QObject::tr( "Line Width:" ), m_axisLineWidthSpin);

    m_axisTicMajorSpin = new QDoubleSpinBox;
    m_axisTicMajorSpin->setRange(0.0, 1.0);
    m_axisTicMajorSpin->setSingleStep(0.01);
    m_axisTicMajorSpin->setValue(0.03);
    connect(m_axisTicMajorSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onAxisTicMajor);
    axisForm->addRow(QObject::tr( "Tic Major:" ), m_axisTicMajorSpin);

    m_axisTicMinorSpin = new QDoubleSpinBox;
    m_axisTicMinorSpin->setRange(0.0, 1.0);
    m_axisTicMinorSpin->setSingleStep(0.01);
    m_axisTicMinorSpin->setValue(0.015);
    connect(m_axisTicMinorSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onAxisTicMinor);
    axisForm->addRow(QObject::tr( "Tic Minor:" ), m_axisTicMinorSpin);

    m_axisSymmetricTicsCheck = new QCheckBox(QObject::tr( "Symmetric Tics" ));
    connect(m_axisSymmetricTicsCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onAxisSymmetricTics);
    axisForm->addRow(QString(), m_axisSymmetricTicsCheck);

    form->addRow(axisGroup);

    // --- Common section ---
    auto* commonGroup = new QGroupBox(QObject::tr( "Common (All Axes)" ));
    auto* commonForm = new QFormLayout(commonGroup);

    m_axesColorBtn = new QPushButton(QObject::tr( "Choose..." ));
    styleColorButton(m_axesColorBtn, QColor(80, 80, 80));
    connect(m_axesColorBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onAxesColor);
    commonForm->addRow(QObject::tr( "Axes Color:" ), m_axesColorBtn);

    m_gridLinesColorBtn = new QPushButton(QObject::tr( "Choose..." ));
    styleColorButton(m_gridLinesColorBtn, QColor(200, 200, 200));
    connect(m_gridLinesColorBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onGridLinesColor);
    commonForm->addRow(QObject::tr( "Grid Color:" ), m_gridLinesColorBtn);

    auto* gridSidesLayout = new QVBoxLayout;
    const QString sideNames[] = {QObject::tr( "Left" ), QObject::tr( "Right" ), QObject::tr( "Ceil" ), QObject::tr( "Floor" ), QObject::tr( "Front" ), QObject::tr( "Back" )};
    for (int i = 0; i < 6; ++i) {
        m_gridSideChecks[i] = new QCheckBox(sideNames[i]);
        connect(m_gridSideChecks[i], &QCheckBox::toggled, this, &SurfaceSettingsDock::onGridSideToggled);
        gridSidesLayout->addWidget(m_gridSideChecks[i]);
    }
    commonForm->addRow(QObject::tr( "Grid Sides:" ), gridSidesLayout);

    m_gridMajorsCheck = new QCheckBox(QObject::tr( "Major Grid Lines" ));
    connect(m_gridMajorsCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onGridMajorsToggled);
    commonForm->addRow(QString(), m_gridMajorsCheck);

    m_gridMinorsCheck = new QCheckBox(QObject::tr( "Minor Grid Lines" ));
    connect(m_gridMinorsCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onGridMinorsToggled);
    commonForm->addRow(QString(), m_gridMinorsCheck);

    // --- Interior grid section ---
    auto* interiorGroup = new QGroupBox(QObject::tr( "Interior Grid" ));
    auto* interiorForm = new QFormLayout(interiorGroup);

    auto* interiorSidesLayout = new QVBoxLayout;
    const QString interiorSideNames[] = {QObject::tr( "X Inner" ), QObject::tr( "Y Inner" ), QObject::tr( "Z Inner" )};
    for (int i = 0; i < 3; ++i) {
        m_interiorGridSideChecks[i] = new QCheckBox(interiorSideNames[i]);
        connect(m_interiorGridSideChecks[i], &QCheckBox::toggled, this, &SurfaceSettingsDock::onInteriorGridSideToggled);
        interiorSidesLayout->addWidget(m_interiorGridSideChecks[i]);
    }
    interiorForm->addRow(QObject::tr( "Directions:" ), interiorSidesLayout);

    m_interiorGridMajorsCheck = new QCheckBox(QObject::tr( "Major" ));
    connect(m_interiorGridMajorsCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onInteriorGridMajorsToggled);
    interiorForm->addRow(QString(), m_interiorGridMajorsCheck);

    m_interiorGridMinorsCheck = new QCheckBox(QObject::tr( "Minor" ));
    connect(m_interiorGridMinorsCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onInteriorGridMinorsToggled);
    interiorForm->addRow(QString(), m_interiorGridMinorsCheck);

    m_interiorGridLinesColorBtn = new QPushButton(QObject::tr( "Choose..." ));
    styleColorButton(m_interiorGridLinesColorBtn, QColor(153, 153, 153, 128));
    connect(m_interiorGridLinesColorBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onInteriorGridLinesColor);
    interiorForm->addRow(QObject::tr( "Color:" ), m_interiorGridLinesColorBtn);

    m_interiorGridMajWidthSpin = new QDoubleSpinBox;
    m_interiorGridMajWidthSpin->setRange(0.1, 5.0);
    m_interiorGridMajWidthSpin->setSingleStep(0.1);
    m_interiorGridMajWidthSpin->setValue(0.5);
    connect(m_interiorGridMajWidthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onInteriorGridMajorWidth);
    interiorForm->addRow(QObject::tr( "Major Width:" ), m_interiorGridMajWidthSpin);

    m_interiorGridMinWidthSpin = new QDoubleSpinBox;
    m_interiorGridMinWidthSpin->setRange(0.1, 5.0);
    m_interiorGridMinWidthSpin->setSingleStep(0.1);
    m_interiorGridMinWidthSpin->setValue(0.3);
    connect(m_interiorGridMinWidthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onInteriorGridMinorWidth);
    interiorForm->addRow(QObject::tr( "Minor Width:" ), m_interiorGridMinWidthSpin);

    form->addRow(interiorGroup);

    m_autoDecorationCheck = new QCheckBox(QObject::tr( "Auto Decoration" ));
    m_autoDecorationCheck->setChecked(true);
    connect(m_autoDecorationCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onAutoDecoration);
    commonForm->addRow(QString(), m_autoDecorationCheck);

    m_tickPositionCombo = new QComboBox;
    m_tickPositionCombo->addItems({QObject::tr( "Bottom" ), QObject::tr( "Top" )});
    connect(m_tickPositionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onTickPositionChanged);
    commonForm->addRow(QObject::tr( "Tick Position:" ), m_tickPositionCombo);

    m_lineSmoothCheck = new QCheckBox(QObject::tr( "Smooth Lines" ));
    m_lineSmoothCheck->setChecked(true);
    connect(m_lineSmoothCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onLineSmooth);
    commonForm->addRow(QString(), m_lineSmoothCheck);

    form->addRow(commonGroup);

    return w;
}

// ---------------------------------------------------------------------------
// Tab 3: Legend
// ---------------------------------------------------------------------------
QWidget* SurfaceSettingsDock::createLegendTab()
{
    auto* w = new QWidget;
    auto* form = new QFormLayout(w);

    m_legendPositionCombo = new QComboBox;
    m_legendPositionCombo->addItems({
        QObject::tr( "Top-Left" ), QObject::tr( "Top-Center" ), QObject::tr( "Top-Right" ),
        QObject::tr( "Left-Center" ), QObject::tr( "Center" ), QObject::tr( "Right-Center" ),
        QObject::tr( "Bottom-Left" ), QObject::tr( "Bottom-Center" ), QObject::tr( "Bottom-Right" )
    });
    m_legendPositionCombo->setCurrentIndex(4); // Center
    connect(m_legendPositionCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onLegendPositionChanged);
    form->addRow(QObject::tr( "Position:" ), m_legendPositionCombo);

    m_legendOrientationCombo = new QComboBox;
    m_legendOrientationCombo->addItems({QObject::tr( "Bottom-Top" ), QObject::tr( "Left-Right" )});
    connect(m_legendOrientationCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onLegendOrientationChanged);
    form->addRow(QObject::tr( "Orientation:" ), m_legendOrientationCombo);

    m_legendScalePosCombo = new QComboBox;
    connect(m_legendScalePosCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onLegendScalePositionChanged);
    updateLegendScalePosCombo();
    form->addRow(QObject::tr( "Scale Position:" ), m_legendScalePosCombo);

    m_legendDrawScaleCheck = new QCheckBox(QObject::tr( "Draw Scale" ));
    m_legendDrawScaleCheck->setChecked(true);
    connect(m_legendDrawScaleCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onLegendDrawScale);
    form->addRow(QString(), m_legendDrawScaleCheck);

    m_legendDrawNumbersCheck = new QCheckBox(QObject::tr( "Draw Numbers" ));
    m_legendDrawNumbersCheck->setChecked(true);
    connect(m_legendDrawNumbersCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onLegendDrawNumbers);
    form->addRow(QString(), m_legendDrawNumbersCheck);

    m_legendAutoScaleCheck = new QCheckBox(QObject::tr( "Auto Scale" ));
    m_legendAutoScaleCheck->setChecked(true);
    connect(m_legendAutoScaleCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onLegendAutoScale);
    form->addRow(QString(), m_legendAutoScaleCheck);

    m_legendMajorsSpin = new QSpinBox;
    m_legendMajorsSpin->setRange(1, 20);
    m_legendMajorsSpin->setValue(5);
    connect(m_legendMajorsSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onLegendMajors);
    form->addRow(QObject::tr( "Majors:" ), m_legendMajorsSpin);

    m_legendMinorsSpin = new QSpinBox;
    m_legendMinorsSpin->setRange(0, 20);
    m_legendMinorsSpin->setValue(4);
    connect(m_legendMinorsSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onLegendMinors);
    form->addRow(QObject::tr( "Minors:" ), m_legendMinorsSpin);

    m_legendTitleEdit = new QLineEdit;
    connect(m_legendTitleEdit, &QLineEdit::textChanged, this, &SurfaceSettingsDock::onLegendTitleChanged);
    form->addRow(QStringLiteral("Title:"), m_legendTitleEdit);

    auto* limitsLayout = new QHBoxLayout;
    m_legendLimitStartSpin = new QDoubleSpinBox;
    m_legendLimitStartSpin->setRange(-1000, 1000);
    m_legendLimitStartSpin->setDecimals(3);
    m_legendLimitStopSpin = new QDoubleSpinBox;
    m_legendLimitStopSpin->setRange(-1000, 1000);
    m_legendLimitStopSpin->setDecimals(3);
    connect(m_legendLimitStartSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onLegendLimitStart);
    connect(m_legendLimitStopSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onLegendLimitStop);
    limitsLayout->addWidget(m_legendLimitStartSpin);
    limitsLayout->addWidget(new QLabel(QStringLiteral("..")));
    limitsLayout->addWidget(m_legendLimitStopSpin);
    form->addRow(QObject::tr( "Limits:" ), limitsLayout);

    return w;
}

// ---------------------------------------------------------------------------
// Tab 4: View & Light
// ---------------------------------------------------------------------------
QWidget* SurfaceSettingsDock::createViewLightTab()
{
    auto* w = new QWidget;
    auto* form = new QFormLayout(w);

    // --- View ---
    auto* viewGroup = new QGroupBox(QObject::tr( "View" ));
    auto* viewForm = new QFormLayout(viewGroup);

    auto* rotLayout = new QHBoxLayout;
    m_rotXSpin = new QDoubleSpinBox; m_rotXSpin->setRange(-360, 360); m_rotXSpin->setValue(30);
    m_rotYSpin = new QDoubleSpinBox; m_rotYSpin->setRange(-360, 360); m_rotYSpin->setValue(0);
    m_rotZSpin = new QDoubleSpinBox; m_rotZSpin->setRange(-360, 360); m_rotZSpin->setValue(15);
    rotLayout->addWidget(new QLabel("X")); rotLayout->addWidget(m_rotXSpin);
    rotLayout->addWidget(new QLabel("Y")); rotLayout->addWidget(m_rotYSpin);
    rotLayout->addWidget(new QLabel("Z")); rotLayout->addWidget(m_rotZSpin);
    auto* rotApplyBtn = new QPushButton(QObject::tr( "Apply" ));
    connect(rotApplyBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onRotationChanged);
    rotLayout->addWidget(rotApplyBtn);
    viewForm->addRow(QObject::tr( "Rotation:" ), rotLayout);

    auto* shiftLayout = new QHBoxLayout;
    m_shiftXSpin = new QDoubleSpinBox; m_shiftXSpin->setRange(-1, 1); m_shiftXSpin->setSingleStep(0.05);
    m_shiftYSpin = new QDoubleSpinBox; m_shiftYSpin->setRange(-1, 1); m_shiftYSpin->setSingleStep(0.05);
    m_shiftZSpin = new QDoubleSpinBox; m_shiftZSpin->setRange(-1, 1); m_shiftZSpin->setSingleStep(0.05);
    shiftLayout->addWidget(new QLabel("X")); shiftLayout->addWidget(m_shiftXSpin);
    shiftLayout->addWidget(new QLabel("Y")); shiftLayout->addWidget(m_shiftYSpin);
    shiftLayout->addWidget(new QLabel("Z")); shiftLayout->addWidget(m_shiftZSpin);
    auto* shiftApplyBtn = new QPushButton(QObject::tr( "Apply" ));
    connect(shiftApplyBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onShiftChanged);
    shiftLayout->addWidget(shiftApplyBtn);
    viewForm->addRow(QObject::tr( "Shift:" ), shiftLayout);

    auto* vpShiftLayout = new QHBoxLayout;
    m_vpShiftXSpin = new QDoubleSpinBox; m_vpShiftXSpin->setRange(-1, 1); m_vpShiftXSpin->setSingleStep(0.05); m_vpShiftXSpin->setValue(0.05);
    m_vpShiftYSpin = new QDoubleSpinBox; m_vpShiftYSpin->setRange(-1, 1); m_vpShiftYSpin->setSingleStep(0.05);
    vpShiftLayout->addWidget(new QLabel("X")); vpShiftLayout->addWidget(m_vpShiftXSpin);
    vpShiftLayout->addWidget(new QLabel("Y")); vpShiftLayout->addWidget(m_vpShiftYSpin);
    auto* vpApplyBtn = new QPushButton(QObject::tr( "Apply" ));
    connect(vpApplyBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onViewportShiftChanged);
    vpShiftLayout->addWidget(vpApplyBtn);
    viewForm->addRow(QObject::tr( "Viewport Shift:" ), vpShiftLayout);

    auto* scaleLayout = new QHBoxLayout;
    m_scaleXSpin = new QDoubleSpinBox; m_scaleXSpin->setRange(0.01, 10); m_scaleXSpin->setValue(1);
    m_scaleYSpin = new QDoubleSpinBox; m_scaleYSpin->setRange(0.01, 10); m_scaleYSpin->setValue(1);
    m_scaleZSpin = new QDoubleSpinBox; m_scaleZSpin->setRange(0.01, 10); m_scaleZSpin->setValue(1);
    scaleLayout->addWidget(new QLabel("X")); scaleLayout->addWidget(m_scaleXSpin);
    scaleLayout->addWidget(new QLabel("Y")); scaleLayout->addWidget(m_scaleYSpin);
    scaleLayout->addWidget(new QLabel("Z")); scaleLayout->addWidget(m_scaleZSpin);
    auto* scaleApplyBtn = new QPushButton(QObject::tr( "Apply" ));
    connect(scaleApplyBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onScaleChanged);
    scaleLayout->addWidget(scaleApplyBtn);
    viewForm->addRow(QObject::tr( "Scale:" ), scaleLayout);

    m_zoomSpin = new QDoubleSpinBox;
    m_zoomSpin->setRange(0.01, 10);
    m_zoomSpin->setSingleStep(0.05);
    m_zoomSpin->setValue(0.9);
    connect(m_zoomSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onZoomChanged);
    viewForm->addRow(QObject::tr( "Zoom:" ), m_zoomSpin);

    m_aspectRatioCombo = new QComboBox;
    m_aspectRatioCombo->addItem(QObject::tr( "Auto Fill" ), AUTOFILL);
    m_aspectRatioCombo->addItem(QObject::tr( "Data Ratio" ), DATARATIO);
    m_aspectRatioCombo->setCurrentIndex(0);
    connect(m_aspectRatioCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SurfaceSettingsDock::onAspectRatioChanged);
    viewForm->addRow(QObject::tr( "Aspect Ratio:" ), m_aspectRatioCombo);

    m_bgColorBtn = new QPushButton(QObject::tr( "Choose..." ));
    styleColorButton(m_bgColorBtn, Qt::white);
    connect(m_bgColorBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onBackgroundColor);
    viewForm->addRow(QObject::tr( "Background:" ), m_bgColorBtn);

    form->addRow(viewGroup);

    // --- Lighting ---
    auto* lightGroup = new QGroupBox(QObject::tr( "Lighting" ));
    auto* lightForm = new QFormLayout(lightGroup);

    m_lightingCheck = new QCheckBox(QObject::tr( "Enabled" ));
    m_lightingCheck->setChecked(true);
    connect(m_lightingCheck, &QCheckBox::toggled, this, &SurfaceSettingsDock::onLightingEnabled);
    lightForm->addRow(QString(), m_lightingCheck);

    auto* lightsLayout = new QHBoxLayout;
    for (int i = 0; i < 8; ++i) {
        m_lightButtons[i] = new QPushButton(QString::number(i));
        m_lightButtons[i]->setCheckable(true);
        m_lightButtons[i]->setMaximumWidth(30);
        if (i == 0) m_lightButtons[i]->setChecked(true);
        connect(m_lightButtons[i], &QPushButton::clicked, this, [this, i]() { onIlluminateLight(i); });
        lightsLayout->addWidget(m_lightButtons[i]);
    }
    lightForm->addRow(QObject::tr( "Lights:" ), lightsLayout);

    auto* lightRotLayout = new QHBoxLayout;
    m_lightRotXSpin = new QDoubleSpinBox; m_lightRotXSpin->setRange(-360, 360); m_lightRotXSpin->setValue(20);
    m_lightRotYSpin = new QDoubleSpinBox; m_lightRotYSpin->setRange(-360, 360); m_lightRotYSpin->setValue(30);
    m_lightRotZSpin = new QDoubleSpinBox; m_lightRotZSpin->setRange(-360, 360);
    lightRotLayout->addWidget(new QLabel("X")); lightRotLayout->addWidget(m_lightRotXSpin);
    lightRotLayout->addWidget(new QLabel("Y")); lightRotLayout->addWidget(m_lightRotYSpin);
    lightRotLayout->addWidget(new QLabel("Z")); lightRotLayout->addWidget(m_lightRotZSpin);
    auto* lightRotBtn = new QPushButton(QObject::tr( "Apply" ));
    connect(lightRotBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onLightRotationChanged);
    lightRotLayout->addWidget(lightRotBtn);
    lightForm->addRow(QObject::tr( "Light Rotation:" ), lightRotLayout);

    auto* lightShiftLayout = new QHBoxLayout;
    m_lightShiftXSpin = new QDoubleSpinBox; m_lightShiftXSpin->setRange(-10, 10);
    m_lightShiftYSpin = new QDoubleSpinBox; m_lightShiftYSpin->setRange(-10, 10);
    m_lightShiftZSpin = new QDoubleSpinBox; m_lightShiftZSpin->setRange(-10, 10);
    lightShiftLayout->addWidget(new QLabel("X")); lightShiftLayout->addWidget(m_lightShiftXSpin);
    lightShiftLayout->addWidget(new QLabel("Y")); lightShiftLayout->addWidget(m_lightShiftYSpin);
    lightShiftLayout->addWidget(new QLabel("Z")); lightShiftLayout->addWidget(m_lightShiftZSpin);
    auto* lightShiftBtn = new QPushButton(QObject::tr( "Apply" ));
    connect(lightShiftBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onLightShiftChanged);
    lightShiftLayout->addWidget(lightShiftBtn);
    lightForm->addRow(QObject::tr( "Light Shift:" ), lightShiftLayout);

    m_shininessSpin = new QDoubleSpinBox;
    m_shininessSpin->setRange(0, 128);
    m_shininessSpin->setValue(10);
    connect(m_shininessSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SurfaceSettingsDock::onShininess);
    lightForm->addRow(QObject::tr( "Shininess:" ), m_shininessSpin);

    form->addRow(lightGroup);

    // --- Title ---
    auto* titleGroup = new QGroupBox(QObject::tr( "Title" ));
    auto* titleForm = new QFormLayout(titleGroup);

    m_titleEdit = new QLineEdit;
    m_titleEdit->setText(QObject::tr( "Qwt3D Surface Plot" ));
    connect(m_titleEdit, &QLineEdit::textChanged, this, &SurfaceSettingsDock::onTitleChanged);
    titleForm->addRow(QObject::tr( "Text:" ), m_titleEdit);

    m_titleColorBtn = new QPushButton(QObject::tr( "Choose..." ));
    styleColorButton(m_titleColorBtn, QColor(30, 30, 30));
    connect(m_titleColorBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onTitleColor);
    titleForm->addRow(QObject::tr( "Color:" ), m_titleColorBtn);

    auto* titlePosLayout = new QHBoxLayout;
    m_titleRelYSpin = new QDoubleSpinBox; m_titleRelYSpin->setRange(0, 1); m_titleRelYSpin->setSingleStep(0.05);
    m_titleRelXSpin = new QDoubleSpinBox; m_titleRelXSpin->setRange(0, 1); m_titleRelXSpin->setSingleStep(0.05); m_titleRelXSpin->setValue(0.5);
    titlePosLayout->addWidget(new QLabel("Y")); titlePosLayout->addWidget(m_titleRelYSpin);
    titlePosLayout->addWidget(new QLabel("X")); titlePosLayout->addWidget(m_titleRelXSpin);
    m_titleAnchorCombo = new QComboBox;
    m_titleAnchorCombo->addItems({QObject::tr( "BottomLeft" ), QObject::tr( "BottomRight" ),
                                  QObject::tr( "BottomCenter" ), QObject::tr( "TopLeft" ),
                                  QObject::tr( "TopRight" ), QObject::tr( "TopCenter" ),
                                  QObject::tr( "CenterLeft" ), QObject::tr( "CenterRight" ),
                                  QObject::tr( "Center" )});
    m_titleAnchorCombo->setCurrentIndex(5); // TopCenter
    titlePosLayout->addWidget(new QLabel(QObject::tr( "Anchor" )));
    titlePosLayout->addWidget(m_titleAnchorCombo);
    auto* titlePosBtn = new QPushButton(QObject::tr( "Apply" ));
    connect(titlePosBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onTitlePositionChanged);
    titlePosLayout->addWidget(titlePosBtn);
    titleForm->addRow(QObject::tr( "Position:" ), titlePosLayout);

    form->addRow(titleGroup);

    return w;
}

// ---------------------------------------------------------------------------
// Tab 5: Enrichments
// ---------------------------------------------------------------------------
QWidget* SurfaceSettingsDock::createEnrichmentsTab()
{
    auto* w = new QWidget;
    auto* form = new QFormLayout(w);

    m_enrichmentTypeCombo = new QComboBox;
    m_enrichmentTypeCombo->addItems({QObject::tr( "CrossHair" ), QObject::tr( "Dot" ),
                                     QObject::tr( "Cone" ), QObject::tr( "Arrow" )});
    form->addRow(QObject::tr( "Type:" ), m_enrichmentTypeCombo);

    m_addEnrichmentBtn = new QPushButton(QObject::tr( "Add" ));
    connect(m_addEnrichmentBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onAddEnrichment);
    form->addRow(QString(), m_addEnrichmentBtn);

    m_enrichmentList = new QListWidget;
    form->addRow(QObject::tr( "Active:" ), m_enrichmentList);

    m_removeEnrichmentBtn = new QPushButton(QObject::tr( "Remove Selected" ));
    connect(m_removeEnrichmentBtn, &QPushButton::clicked, this, &SurfaceSettingsDock::onRemoveEnrichment);
    form->addRow(QString(), m_removeEnrichmentBtn);

    auto* hint = new QLabel(QObject::tr( "Enrichments are vertex-dependent visual objects\n"
                                          "drawn at each data point on the surface." ));
    hint->setWordWrap(true);
    form->addRow(QString(), hint);

    return w;
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::updatePlot()
{
    if (m_plot)
        m_plot->update();
}

void SurfaceSettingsDock::setColorButton(QPushButton* btn, const QColor& color)
{
    styleColorButton(btn, color);
}

QColor SurfaceSettingsDock::getColorFromButton(QPushButton* btn) const
{
    // Parse the stylesheet to get the color
    QString style = btn->styleSheet();
    int idx = style.indexOf("background-color: ");
    if (idx >= 0) {
        idx += QString("background-color: ").length();
        int end = style.indexOf(';', idx);
        QString colorName = style.mid(idx, end - idx);
        return QColor(colorName);
    }
    return Qt::black;
}

int SurfaceSettingsDock::currentAxisIndex() const
{
    return m_axisSelector->currentIndex();
}

int SurfaceSettingsDock::computeGridSides() const
{
    int sides = NOSIDEGRID;
    if (m_gridSideChecks[0]->isChecked()) sides |= LEFT;
    if (m_gridSideChecks[1]->isChecked()) sides |= RIGHT;
    if (m_gridSideChecks[2]->isChecked()) sides |= CEIL;
    if (m_gridSideChecks[3]->isChecked()) sides |= FLOOR;
    if (m_gridSideChecks[4]->isChecked()) sides |= FRONT;
    if (m_gridSideChecks[5]->isChecked()) sides |= BACK;
    return sides;
}

int SurfaceSettingsDock::computeInteriorSides() const
{
    int sides = NO_INTERIOR;
    if (m_interiorGridSideChecks[0]->isChecked()) sides |= X_INNER;
    if (m_interiorGridSideChecks[1]->isChecked()) sides |= Y_INNER;
    if (m_interiorGridSideChecks[2]->isChecked()) sides |= Z_INNER;
    return sides;
}

void SurfaceSettingsDock::applyInteriorGridLinesColor()
{
    if (m_plot)
        m_plot->coordinates()->setInteriorGridLinesColor(qColorToRGBA(getColorFromButton(m_interiorGridLinesColorBtn)));
}

void SurfaceSettingsDock::loadAxisValues()
{
    if (!m_plot)
        return;

    int idx = currentAxisIndex();
    auto& axis = m_plot->coordinates()->axes[idx];

    // Qwt3DAxis does not expose a label-string getter, so leave the edit as-is.

    m_axisMajorsSpin->blockSignals(true);
    m_axisMinorsSpin->blockSignals(true);
    m_axisMajorsSpin->setValue(axis.majors());
    m_axisMinorsSpin->setValue(axis.minors());
    m_axisMajorsSpin->blockSignals(false);
    m_axisMinorsSpin->blockSignals(false);

    m_axisNumbersCheck->blockSignals(true);
    m_axisNumbersCheck->setChecked(axis.numbers());
    m_axisNumbersCheck->blockSignals(false);

    m_axisScalingCheck->blockSignals(true);
    m_axisScalingCheck->setChecked(axis.scaling());
    m_axisScalingCheck->blockSignals(false);

    m_axisAutoScaleCheck->blockSignals(true);
    m_axisAutoScaleCheck->setChecked(axis.autoScale());
    m_axisAutoScaleCheck->blockSignals(false);
}

void SurfaceSettingsDock::applyAxisValues()
{
    if (!m_plot)
        return;

    int idx = currentAxisIndex();
    auto& axis = m_plot->coordinates()->axes[idx];

    axis.setLabelString(m_axisLabelEdit->text());
    axis.setMajors(m_axisMajorsSpin->value());
    axis.setMinors(m_axisMinorsSpin->value());
    axis.setNumbers(m_axisNumbersCheck->isChecked());
    axis.setScaling(m_axisScalingCheck->isChecked());
    axis.setAutoScale(m_axisAutoScaleCheck->isChecked());

    double major, minor;
    axis.ticLength(major, minor);
    axis.setTicLength(m_axisTicMajorSpin->value(), m_axisTicMinorSpin->value());
    axis.setLineWidth(m_axisLineWidthSpin->value());
    axis.setSymmetricTics(m_axisSymmetricTicsCheck->isChecked());

    updatePlot();
}

// ---------------------------------------------------------------------------
// Surface tab slots
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::onPlotStyleChanged(int index)
{
    if (!m_surface)
        return;
    static const PLOTSTYLE styles[] = {WIREFRAME, FILLED, FILLEDMESH, HIDDENLINE, QWT3D_POINTS};
    m_surface->setPlotStyle(styles[index]);
    updatePlot();
}

void SurfaceSettingsDock::onFloorStyleChanged(int index)
{
    if (!m_surface)
        return;
    static const FLOORSTYLE styles[] = {NOFLOOR, FLOORISO, FLOORDATA};
    m_surface->setFloorStyle(styles[index]);
    updatePlot();
}

void SurfaceSettingsDock::onShadingChanged(int index)
{
    if (!m_surface)
        return;
    m_surface->setShading(index == 0 ? FLAT : GOURAUD);
    updatePlot();
}

void SurfaceSettingsDock::applyMeshColor()
{
    if (m_surface)
        m_surface->setMeshColor(qColorToRGBA(getColorFromButton(m_meshColorBtn)));
}

void SurfaceSettingsDock::onMeshColor()
{
    QColor c = QColorDialog::getColor(getColorFromButton(m_meshColorBtn), this, QObject::tr( "Mesh Color" ));
    if (!c.isValid())
        return;
    styleColorButton(m_meshColorBtn, c);
    applyMeshColor();
    updatePlot();
}

void SurfaceSettingsDock::onMeshLineWidth(double val)
{
    if (m_surface)
        m_surface->setMeshLineWidth(val);
    updatePlot();
}

void SurfaceSettingsDock::onSmoothMesh(bool on)
{
    if (m_surface)
        m_surface->setSmoothMesh(on);
    updatePlot();
}

void SurfaceSettingsDock::onIsolines(int val)
{
    if (m_surface)
        m_surface->setIsolines(val);
    updatePlot();
}

void SurfaceSettingsDock::onPolygonOffset(double val)
{
    if (m_surface)
        m_surface->setPolygonOffset(val);
    updatePlot();
}

void SurfaceSettingsDock::onResolution(int val)
{
    if (m_surface)
        m_surface->setResolution(val);
    updatePlot();
}

void SurfaceSettingsDock::onColorPresetChanged(int /*index*/)
{
    if (!m_colorFunctor)
        return;
    QString preset = m_colorPresetCombo->currentText();
    m_colorFunctor->setColorMap(QwtColorMapPreset::create(preset).release());
    if (m_surface)
        m_surface->invalidateColors();
    updatePlot();
}

void SurfaceSettingsDock::onColorAlpha(int val)
{
    if (!m_colorFunctor)
        return;
    m_colorFunctor->setAlpha(val / 255.0);
    if (m_surface)
        m_surface->invalidateColors();
    updatePlot();
}

void SurfaceSettingsDock::onShowNormals(bool on)
{
    if (m_surface)
        m_surface->showNormals(on);
    updatePlot();
}

void SurfaceSettingsDock::onNormalLength(double val)
{
    if (m_surface)
        m_surface->setNormalLength(val);
    updatePlot();
}

void SurfaceSettingsDock::onNormalQuality(int val)
{
    if (m_surface)
        m_surface->setNormalQuality(val);
    updatePlot();
}

// ---------------------------------------------------------------------------
// Axes tab slots
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::onAxisSelectionChanged(int /*index*/)
{
    loadAxisValues();
}

void SurfaceSettingsDock::onAxisLabelChanged(const QString& /*text*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisMajors(int /*val*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisMinors(int /*val*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisNumbers(bool /*on*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisScaling(bool /*on*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisAutoScale(bool /*on*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisScaleTypeChanged(int index)
{
    if (!m_plot)
        return;
    int idx = currentAxisIndex();
    auto& axis = m_plot->coordinates()->axes[idx];
    axis.setScale(index == 0 ? LINEARSCALE : LOG10SCALE);
    updatePlot();
}

void SurfaceSettingsDock::onAxisLineWidth(double /*val*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisTicMajor(double /*val*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisTicMinor(double /*val*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::onAxisSymmetricTics(bool /*on*/)
{
    applyAxisValues();
}

void SurfaceSettingsDock::applyAxesColor()
{
    if (m_plot)
        m_plot->coordinates()->setAxesColor(qColorToRGBA(getColorFromButton(m_axesColorBtn)));
}

void SurfaceSettingsDock::onAxesColor()
{
    QColor c = QColorDialog::getColor(getColorFromButton(m_axesColorBtn), this, QObject::tr( "Axes Color" ));
    if (!c.isValid())
        return;
    styleColorButton(m_axesColorBtn, c);
    applyAxesColor();
    updatePlot();
}

void SurfaceSettingsDock::applyGridLinesColor()
{
    if (m_plot)
        m_plot->coordinates()->setGridLinesColor(qColorToRGBA(getColorFromButton(m_gridLinesColorBtn)));
}

void SurfaceSettingsDock::onGridLinesColor()
{
    QColor c = QColorDialog::getColor(getColorFromButton(m_gridLinesColorBtn), this, QObject::tr( "Grid Lines Color" ));
    if (!c.isValid())
        return;
    styleColorButton(m_gridLinesColorBtn, c);
    applyGridLinesColor();
    updatePlot();
}

void SurfaceSettingsDock::onGridSideToggled()
{
    if (!m_plot)
        return;
    int sides = computeGridSides();
    bool majors = m_gridMajorsCheck->isChecked();
    bool minors = m_gridMinorsCheck->isChecked();
    m_plot->coordinates()->setGridLines(majors, minors, sides);
    updatePlot();
}

void SurfaceSettingsDock::onGridMajorsToggled(bool)
{
    onGridSideToggled();
}

void SurfaceSettingsDock::onGridMinorsToggled(bool)
{
    onGridSideToggled();
}

void SurfaceSettingsDock::onInteriorGridSideToggled()
{
    if (!m_plot)
        return;
    int dirs = computeInteriorSides();
    bool majors = m_interiorGridMajorsCheck->isChecked();
    bool minors = m_interiorGridMinorsCheck->isChecked();
    m_plot->coordinates()->setInteriorGridLines(majors, minors, dirs);
    updatePlot();
}

void SurfaceSettingsDock::onInteriorGridMajorsToggled(bool)
{
    onInteriorGridSideToggled();
}

void SurfaceSettingsDock::onInteriorGridMinorsToggled(bool)
{
    onInteriorGridSideToggled();
}

void SurfaceSettingsDock::onInteriorGridLinesColor()
{
    QColor c = QColorDialog::getColor(getColorFromButton(m_interiorGridLinesColorBtn), this, QObject::tr( "Interior Grid Lines Color" ));
    if (!c.isValid())
        return;
    styleColorButton(m_interiorGridLinesColorBtn, c);
    applyInteriorGridLinesColor();
    updatePlot();
}

void SurfaceSettingsDock::onInteriorGridMajorWidth(double val)
{
    if (m_plot)
        m_plot->coordinates()->setInteriorGridLinesWidth(val, m_interiorGridMinWidthSpin->value());
    updatePlot();
}

void SurfaceSettingsDock::onInteriorGridMinorWidth(double val)
{
    if (m_plot)
        m_plot->coordinates()->setInteriorGridLinesWidth(m_interiorGridMajWidthSpin->value(), val);
    updatePlot();
}

void SurfaceSettingsDock::onAutoDecoration(bool on)
{
    if (m_plot)
        m_plot->coordinates()->setAutoDecoration(on);
    updatePlot();
}

void SurfaceSettingsDock::onTickPositionChanged(int index)
{
    if (m_plot)
        m_plot->coordinates()->setTickPosition(index == 0 ? TICK_BOTTOM : TICK_TOP);
    updatePlot();
}

void SurfaceSettingsDock::onLineSmooth(bool on)
{
    if (m_plot)
        m_plot->coordinates()->setLineSmooth(on);
    updatePlot();
}

// ---------------------------------------------------------------------------
// Legend tab helpers
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::onLegendPositionChanged(int index)
{
    if (!m_plot || !m_plot->legend())
        return;
    auto pos = static_cast<Qwt3DColorLegend::Position>(index);
    m_plot->setLegendPosition(pos);
    updatePlot();
}

void SurfaceSettingsDock::updateLegendScalePosCombo()
{
    if (!m_legendScalePosCombo || !m_legendOrientationCombo)
        return;

    bool wasBlocked = m_legendScalePosCombo->blockSignals(true);

    int prevEnumVal = m_legendScalePosCombo->currentData().toInt();
    if (prevEnumVal < 0)
        prevEnumVal = Qwt3DColorLegend::Left;

    m_legendScalePosCombo->clear();

    bool isVertical = (m_legendOrientationCombo->currentIndex() == 0); // BottomTop = vertical

    if (isVertical) {
        m_legendScalePosCombo->addItem(QObject::tr( "Left" ),
            static_cast<int>(Qwt3DColorLegend::Left));
        m_legendScalePosCombo->addItem(QObject::tr( "Right" ),
            static_cast<int>(Qwt3DColorLegend::Right));
    } else {
        m_legendScalePosCombo->addItem(QObject::tr( "Top" ),
            static_cast<int>(Qwt3DColorLegend::Top));
        m_legendScalePosCombo->addItem(QObject::tr( "Bottom" ),
            static_cast<int>(Qwt3DColorLegend::Bottom));
    }

    int idx = m_legendScalePosCombo->findData(prevEnumVal);
    if (idx >= 0)
        m_legendScalePosCombo->setCurrentIndex(idx);
    else
        m_legendScalePosCombo->setCurrentIndex(0);

    m_legendScalePosCombo->blockSignals(wasBlocked);
}

void SurfaceSettingsDock::syncLegendLimitsToData()
{
    if (!m_surface)
        return;

    ParallelEpiped h = m_surface->hull();
    if (isPracticallyZero(h.minVertex.z, h.maxVertex.z))
        return;

    bool wasBlocked1 = m_legendLimitStartSpin->blockSignals(true);
    bool wasBlocked2 = m_legendLimitStopSpin->blockSignals(true);

    m_legendLimitStartSpin->setValue(h.minVertex.z);
    m_legendLimitStopSpin->setValue(h.maxVertex.z);

    m_legendLimitStartSpin->blockSignals(wasBlocked1);
    m_legendLimitStopSpin->blockSignals(wasBlocked2);
}

// ---------------------------------------------------------------------------
// Legend tab slots
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::onLegendOrientationChanged(int index)
{
    if (!m_plot || !m_plot->legend())
        return;
    Qwt3DColorLegend::ORIENTATION orient = (index == 0)
        ? Qwt3DColorLegend::BottomTop : Qwt3DColorLegend::LeftRight;

    updateLegendScalePosCombo();

    Qwt3DColorLegend::SCALEPOSITION sp = static_cast<Qwt3DColorLegend::SCALEPOSITION>(
        m_legendScalePosCombo->currentData().toInt());
    m_plot->legend()->setOrientation(orient, sp);
    updatePlot();
}

void SurfaceSettingsDock::onLegendScalePositionChanged(int)
{
    if (!m_plot || !m_plot->legend())
        return;
    Qwt3DColorLegend::ORIENTATION orient = (m_legendOrientationCombo->currentIndex() == 0)
        ? Qwt3DColorLegend::BottomTop : Qwt3DColorLegend::LeftRight;
    Qwt3DColorLegend::SCALEPOSITION sp = static_cast<Qwt3DColorLegend::SCALEPOSITION>(
        m_legendScalePosCombo->currentData().toInt());
    m_plot->legend()->setOrientation(orient, sp);
    updatePlot();
}

void SurfaceSettingsDock::onLegendDrawScale(bool on)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->drawScale(on);
    updatePlot();
}

void SurfaceSettingsDock::onLegendDrawNumbers(bool on)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->drawNumbers(on);
    updatePlot();
}

void SurfaceSettingsDock::onLegendAutoScale(bool on)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->setAutoScale(on);
    updatePlot();
}

void SurfaceSettingsDock::onLegendMajors(int val)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->setMajors(val);
    updatePlot();
}

void SurfaceSettingsDock::onLegendMinors(int val)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->setMinors(val);
    updatePlot();
}

void SurfaceSettingsDock::onLegendTitleChanged(const QString& text)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->setTitleString(text);
    updatePlot();
}

void SurfaceSettingsDock::onLegendLimitStart(double /*val*/)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->setLimits(m_legendLimitStartSpin->value(), m_legendLimitStopSpin->value());
    updatePlot();
}

void SurfaceSettingsDock::onLegendLimitStop(double /*val*/)
{
    if (m_plot && m_plot->legend())
        m_plot->legend()->setLimits(m_legendLimitStartSpin->value(), m_legendLimitStopSpin->value());
    updatePlot();
}

// ---------------------------------------------------------------------------
// View & Light tab slots
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::onRotationChanged()
{
    if (m_plot)
        m_plot->setRotation(m_rotXSpin->value(), m_rotYSpin->value(), m_rotZSpin->value());
}

void SurfaceSettingsDock::onShiftChanged()
{
    if (m_plot)
        m_plot->setShift(m_shiftXSpin->value(), m_shiftYSpin->value(), m_shiftZSpin->value());
}

void SurfaceSettingsDock::onViewportShiftChanged()
{
    if (m_plot)
        m_plot->setViewportShift(m_vpShiftXSpin->value(), m_vpShiftYSpin->value());
}

void SurfaceSettingsDock::onScaleChanged()
{
    if (m_plot)
        m_plot->setScale(m_scaleXSpin->value(), m_scaleYSpin->value(), m_scaleZSpin->value());
}

void SurfaceSettingsDock::onZoomChanged(double val)
{
    if (m_plot)
        m_plot->setZoom(val);
}

void SurfaceSettingsDock::onAspectRatioChanged(int index)
{
    if (!m_plot)
        return;
    int data = m_aspectRatioCombo->itemData(index).toInt();
    m_plot->setAspectRatioMode(static_cast<ASPECTRATIOMODE>(data));
}

void SurfaceSettingsDock::applyBackgroundColor()
{
    if (m_plot)
        m_plot->setBackgroundColor(qColorToRGBA(getColorFromButton(m_bgColorBtn)));
}

void SurfaceSettingsDock::onBackgroundColor()
{
    QColor c = QColorDialog::getColor(getColorFromButton(m_bgColorBtn), this, QObject::tr( "Background Color" ));
    if (!c.isValid())
        return;
    styleColorButton(m_bgColorBtn, c);
    applyBackgroundColor();
    updatePlot();
}

void SurfaceSettingsDock::onLightingEnabled(bool on)
{
    if (m_plot)
        m_plot->enableLighting(on);
    updatePlot();
}

void SurfaceSettingsDock::onIlluminateLight(int idx)
{
    if (!m_plot)
        return;
    if (m_lightButtons[idx]->isChecked())
        m_plot->illuminate(idx);
    else
        m_plot->blowout(idx);
    updatePlot();
}

void SurfaceSettingsDock::onLightRotationChanged()
{
    if (m_plot)
        m_plot->setLightRotation(m_lightRotXSpin->value(), m_lightRotYSpin->value(), m_lightRotZSpin->value(), 0);
    updatePlot();
}

void SurfaceSettingsDock::onLightShiftChanged()
{
    if (m_plot)
        m_plot->setLightShift(m_lightShiftXSpin->value(), m_lightShiftYSpin->value(), m_lightShiftZSpin->value(), 0);
    updatePlot();
}

void SurfaceSettingsDock::onShininess(double val)
{
    if (m_plot)
        m_plot->setShininess(val);
    updatePlot();
}

void SurfaceSettingsDock::onTitleChanged(const QString& text)
{
    if (m_plot)
        m_plot->setTitle(text);
    updatePlot();
}

void SurfaceSettingsDock::applyTitleColor()
{
    if (m_plot)
        m_plot->setTitleColor(qColorToRGBA(getColorFromButton(m_titleColorBtn)));
}

void SurfaceSettingsDock::onTitleColor()
{
    QColor c = QColorDialog::getColor(getColorFromButton(m_titleColorBtn), this, QObject::tr( "Title Color" ));
    if (!c.isValid())
        return;
    styleColorButton(m_titleColorBtn, c);
    applyTitleColor();
    updatePlot();
}

void SurfaceSettingsDock::onTitlePositionChanged()
{
    if (!m_plot)
        return;
    m_plot->setTitlePosition(m_titleRelYSpin->value(), m_titleRelXSpin->value(),
                             static_cast<ANCHOR>(m_titleAnchorCombo->currentIndex()));
    updatePlot();
}

// ---------------------------------------------------------------------------
// Enrichments tab slots
// ---------------------------------------------------------------------------
void SurfaceSettingsDock::onAddEnrichment()
{
    if (!m_surface)
        return;

    int type = m_enrichmentTypeCombo->currentIndex();
    Qwt3DEnrichment* added = nullptr;

    switch (type) {
    case 0: { // CrossHair
        Qwt3DCrossHair ch(0.1, 1.0, true, false);
        added = m_surface->addEnrichment(ch);
        break;
    }
    case 1: { // Dot
        Qwt3DDot dot(5.0, true);
        added = m_surface->addEnrichment(dot);
        break;
    }
    case 2: { // Cone
        Qwt3DCone cone(0.1, 5);
        added = m_surface->addEnrichment(cone);
        break;
    }
    case 3: { // Arrow
        Qwt3DArrow arrow;
        arrow.configure(10, 0.3, 0.2, 0.1);
        added = m_surface->addEnrichment(arrow);
        break;
    }
    }

    if (added) {
        m_enrichments.append(added);
        m_enrichmentList->addItem(m_enrichmentTypeCombo->currentText() + QStringLiteral(" #") +
                                  QString::number(m_enrichments.size()));
        updatePlot();
    }
}

void SurfaceSettingsDock::onRemoveEnrichment()
{
    if (!m_surface)
        return;

    int row = m_enrichmentList->currentRow();
    if (row < 0 || row >= m_enrichments.size())
        return;

    Qwt3DEnrichment* e = m_enrichments.takeAt(row);
    m_surface->degrade(e);
    delete m_enrichmentList->takeItem(row);
    updatePlot();
}

}
}
