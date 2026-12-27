# Example toolbars and their icons

Qwt 7 beautified the default widget style (flat instead of the legacy embossed
look). This page records the toolbar audit of all example programs, the flat
SVG icons that were added to their toolbar buttons, and the shared
presentation rules they follow in the gallery.

The icons themselves, their design rules, palette and file naming are
documented in [`common/icons/README.md`](common/icons/README.md). All examples
share the same resource file, `common/icons/icons.qrc`, which is compiled into
an example by adding it to the target sources ( `AUTORCC` is on ):

```cmake
set(APP_ICON_RESOURCES "${CMAKE_CURRENT_LIST_DIR}/../../common/icons/icons.qrc")
add_executable(${QWT_APP_NAME} ... ${APP_ICON_RESOURCES})
```

The buttons then use `QIcon( ":/icons/<name>.svg" )`; no example links Qt SVG
explicitly because QIcon resolves the SVG through Qt's SVG image plugin at
runtime.

## Presentation rules

All gallery toolbars, 2D and 3D, are icon-only: `QToolButtonIconOnly` suppresses
the action text, while the text remains available as accessible name and as
tooltip fallback. The toolbar icon size is derived from the height of a combo
box of the same style (`QwtExampleUi::controlIconSize()`), so the icons line
up with the combo boxes, sliders and labels that share the toolbar. Every
icon button carries a descriptive tooltip.

The rules live in `gallery/common/qwt_example_toolbar.h/.cpp`
(`QwtExampleUi::polishToolBar()`, `createToolButton()`), applied automatically
by `QwtExampleWindow::addToolBar()` and on the first show of a page.
`GalleryWindow::runSmokeTest()` checks them on every page.

## 2D examples

"Toolbar" refers to a real `QToolBar` added to the main window. Controls next
to a toolbar (combo boxes, sliders, check boxes) are configuration widgets and
carry a label, so they are not iconified.

| Example | Toolbar | Toolbar buttons | Icons |
|---------|---------|-----------------|-------|
| `animation` | no | - | - |
| `barchart` | yes | Export | `export` |
| `bode` | yes | Zoom, Print, Export | `zoom`, `print`, `export` |
| `boxchart` | yes | Export | `export` |
| `colormap` | yes | Save Screenshots... | `camera` |
| `controls` | no | - | - |
| `cpuplot` | no | - | - |
| `curvedemo` | no | - | - |
| `curvesmoothing` | no | buttons sit in the control panel below the plots | - |
| `dials` | no | - | - |
| `distrowatch` | yes | Export, Screenshot | `export`, `camera` |
| `downsample_demo` | yes | save PNG | `save` |
| `figure` | yes | Save, Clear All, Resize, Grid layout (draggable) | `save`, `clear`, `resize`, `grid-layout` |
| `figureGrid` | yes | Save PNG..., Equal, Focus top, Golden, Undo, Redo, Log layout | `save`, `equal`, `focus-top`, `golden`, `undo`, `redo`, `log` |
| `friedberg` | yes | Export | `export` |
| `itemeditor` | yes | Export | `export` |
| `legends` | yes | Export | `export` |
| `nanperf` | no | three action buttons in a row in the central widget | - |
| `oscilloscope` | no | - | - |
| `outsideTitle` | yes | Y Titles Outside, X Titles Outside, Export PNG, Export SVG | `title-y-outside`, `title-x-outside`, `export-png`, `export-svg` |
| `parasitePlot` | yes | 19 actions (pickers, zoomer, panner, magnifier, axis wheel, title axis/position/alignment, fixed canvas, long labels) | already had a flat SVG set ( 19 icons in the `icons/` directory of that example ), kept as the reference |
| `polardemo` | yes | Zoom, Print, Export | `zoom`, `print`, `export` |
| `polarspectrogram` | yes | Export, Grid, Rotate, Mirror | `export`, `grid`, `rotate`, `mirror` |
| `pyplot` | no | - | - |
| `radio` | no | - | - |
| `rasterview` | yes | Export | `export` |
| `realtime` | yes | Start/Stop, Clear, Help | `play`/`pause` (swapped with the running state), `clear`, `help` |
| `refreshtest` | no | - | - |
| `scatterplot` | no | - | - |
| `simpleplot` | no | - | - |
| `sinusplot` | no | - | - |
| `spectrogram` | yes | Print | `print` |
| `splineeditor` | yes | Print, Overlay, Closed | `print`, `overlay`, `closed` |
| `stockchart` | yes | Export | `export` |
| `stylesheets` | no | CSS-only demo, not a CMake target | - |
| `sysinfo` | no | - | - |
| `ticks_inside` | no | two panel buttons (All Inside / All Outside) | - |
| `tvplot` | yes | Export | `export` |

`bode`, `polardemo` and `realtime` used the old XPM bitmaps of the original Qwt
examples; those bitmaps (and their `Pixmaps.h` / `*.xpm` files) were replaced
by the shared SVG icons.

## 3D examples

The 3D toolbars follow the same icon-only rules as the 2D galleries: the
action text serves as tooltip and accessible name.

| Example | Toolbar | Toolbar buttons | Icons |
|---------|---------|-----------------|-------|
| `bar3D` | yes | Coord Style (menu), Lighting, Color Legend, Reset View | `coord-style`, `lighting`, `legend`, `reset-view` |
| `figureSurface3D` | yes | Animate Surface, Auto Rotate, Plot Style (menu), Floor Style (menu), Coord Style (menu), Lighting, Color Legend, Orthographic, Reset View, Save Figure | `play`/`pause`, `auto-rotate`, `plot-style`, `floor-style`, `coord-style`, `lighting`, `legend`, `ortho`, `reset-view`, `save` |
| `line3D` | yes | Coord Style (menu), Lighting, Color Legend, Reset View | `coord-style`, `lighting`, `legend`, `reset-view` |
| `qwtplot3d` | yes | Animate, Box, Frame, None, Lighting, Legend, Ortho, Grid, Reset View, Save... | `play`/`pause`, `coord-box`, `coord-frame`, `coord-none`, `lighting`, `legend`, `ortho`, `grid`, `reset-view`, `save` |
| `waterfall3D` | yes | Pause, Reset, Reset view, Screenshot | `pause`/`play`, `reset-data`, `reset-view`, `camera` |

The animation/run toggles swap their icon with the checked state
( `play.svg` when stopped, `pause.svg` when running ).

## Other example programs

| Target | Toolbar | Note |
|--------|---------|------|
| `staticExample` | no | Save / Clear / Replot are plain buttons in a row below the figure, outside this change |
| `qmakeExample` | no | single-file qmake integration demo without a toolbar |

## Regenerating the documentation screenshots

The screenshots of the examples in `docs/assets/screenshots{,-3D}` are
generated from the examples themselves, see
[`SCREENSHOTS.md`](SCREENSHOTS.md). The toolbars now contain icons, so the
affected entries were regenerated with the same script:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File examples\update-screenshots.ps1 -BuildDir build
```

Toolbars now share one icon-only presentation across all pages, so captures
are no longer taller because of stacked labels under icons.
