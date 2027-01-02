---
title: QWT Overview
description: QWT is a high-performance Qt plotting library supporting Qt6, licensed under LGPL, designed for scientific computing and engineering data visualization.
keywords: [QWT, Qt plotting library, scientific charts, data visualization, Qt6, LGPL, C++ plotting]
---

# QWT — Qt Plotting Library

QWT (Qt Widgets for Technical Applications) is a 2D/3D plotting library built on Qt, intended for data visualization in scientific computing and engineering.

> **Important — Project rename planned**
>
> Following a discussion with Uwe Rathmann, the author of Qwt ([uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30)), this project will stop using "Qwt 7" as its name and will be renamed. Upstream Qwt is actively maintained and is working toward Qwt 6.4 and its own Qwt 7.0. The new name has not been chosen yet; the repository, CMake package, library and `Qwt*` class names stay unchanged for now. See [Attribution and Upstream](attribution.md).

## Qwt in the Qt plotting ecosystem

There are only a handful of plotting libraries in the Qt ecosystem. The mainstream options are `QCustomPlot`, `Qwt`, `Qt Charts`, and `KDChart`. After Qt 6.8, the former `Qt Charts` (2D) and `Qt DataVisualization` (3D) were merged into a unified Qt Graphs module built entirely on Qt Quick Scene Graph + Qt Quick 3D, abandoning the legacy Graphics-View / QPainter pipeline. However, Qt Graphs must be embedded via `QQuickWidget` or `QQuickWindow`, requires the QML runtime, has limited C++ support, and drops support for older systems like Windows 7.

| Library | License | Strengths | Weaknesses |
|---------|---------|-----------|------------|
| **QCustomPlot** | GPL | Simple API, widely used | GPL requires opening the application source |
| **Qwt** | LGPL | Fast rendering, clean architecture | Classic Qwt 6 styling; heavier deployment setup |
| **Qt Charts** | GPL | Official Qt module | Low rendering performance; GPL |
| **KDChart** | MIT (3.0+) | Commercial-friendly license | Limited rendering quality |

This project is an independent fork of Qwt 6.2.0 by Uwe Rathmann (upstream: <https://sourceforge.net/projects/qwt/>, git repository: <https://github.com/uwerat/qwt>). It is not affiliated with or endorsed by the upstream Qwt project, is not a drop-in replacement for upstream Qwt 6.x, and is not upstream's Qwt 7.0. Upstream Qwt is actively maintained; this fork started from Qwt 6.2.0 and v7.9.0 selectively merged changes from Qwt 6.3.0. Qwt 7 keeps the original architecture and adds CMake support, Qt 6 compatibility, amalgamated sources (all-in-one and per-module), 3D plotting, large-data rendering and other fixes. See [Attribution and Upstream](attribution.md) for the full lineage and the planned rename.

## Qwt 7.0 New Features

- CMake support: `find_package(qwt)` in one line
- Qt 6 support, compatible with Qt 5.12+ and Qt 6.x
- Amalgamated sources: add the all-in-one `QwtPlot.h` + `QwtPlot.cpp` pair, or only the core, 2D and 3D modules you need from `src-amalgamate/modules/` ([guide](https://github.com/czyt1988/QWT/blob/dev/src-amalgamate/README.md))
- Flat visual style, replacing the legacy embossed look
- Figure container for matplotlib-style multi-plot layouts
- Parasite axes, with no fixed limit on the number of axes
- Mouse drag and wheel zoom on axes
- Built-in 3D plotting module
- C++11 throughout: `override`, `nullptr`, smart pointers, range-based for loops
- 4 curve downsampling algorithms plus SIMD acceleration
- Color cycle that assigns colors to series automatically
- `QwtPlotBoxChart` for statistical distributions
- Flat styling for sliders, knobs, dials and other controls

## Quick Integration

With CMake (recommended):


```cmake
find_package(qwt REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE qwt::plot)
# 3D plotting
target_link_libraries(${PROJECT_NAME} PRIVATE qwt::plot3d)
```

With the all-in-one amalgamation:


```cpp
// All-in-one: add src-amalgamate/QwtPlot.h and QwtPlot.cpp to your project
#include "QwtPlot.h"

auto* plot = new QwtPlot("My Plot");
auto* curve = new QwtPlotCurve("Data");
```

Prefer modules? `src-amalgamate/modules/` provides `QwtCore`, `QwtPlot2D` (2D plus widgets) and `QwtPlot3D` (core only) pairs. See the [amalgamated files guide](https://github.com/czyt1988/QWT/blob/dev/src-amalgamate/README.md) for the selection table and CMake setup.

## Project Links

- **GitHub**: [https://github.com/czyt1988/QWT](https://github.com/czyt1988/QWT)
- **Gitee**: [https://gitee.com/czyt1988/QWT](https://gitee.com/czyt1988/QWT)
- **Documentation**: [https://czyt1988.github.io/QWT/](https://czyt1988.github.io/QWT/)
- **Attribution and upstream**: [Attribution and Upstream](attribution.md)

## Example gallery

All interactive 2D and 3D examples are pages of one application, `qwt_examples`.
Build it with `QWT_CONFIG_BUILD_EXAMPLE=ON`, browse the category navigator, or
open a page directly with `qwt_examples --page 2d/sinusplot`. See the
[gallery guide](../examples/README.md) for page ids and registration, and the
[screenshot workflow](../examples/SCREENSHOTS.md) for unattended captures.

## Showcase

### Basic Charts

<div class="grid cards" markdown>

- ![Figure Widget](assets/screenshots/qwt_figure.png)
  `examples/gallery/2D/figure`

- ![Retained Grid](assets/screenshots/figure-grid.png)
  `examples/gallery/2D/figureGrid`

- ![Simple Plot](assets/screenshots/simpleplot.png)
  `examples/gallery/2D/simpleplot`

- ![Bar Chart](assets/screenshots/BarChart-grouped.png)
  `examples/gallery/2D/barchart`

- ![Scatter Plot](assets/screenshots/scatterplot.png)
  `examples/gallery/2D/scatterplot`

- ![Curve Demo](assets/screenshots/curvedemo.png)
  `examples/gallery/2D/curvedemo`

- ![Box Chart](assets/screenshots/BoxChart.png)
  `examples/gallery/2D/boxchart`

</div>

### Real-Time Visualization

<div class="grid cards" markdown>

- ![CPU Monitor](assets/screenshots/cpuplot.png)
  `examples/gallery/2D/cpuplot`

- ![Real-Time Plot](assets/screenshots/realtime.png)
  `examples/gallery/2D/realtime`

- ![Oscilloscope](assets/screenshots/oscilloscope.png)
  `examples/gallery/2D/oscilloscope`

- ![Radio](assets/screenshots/radio.png)
  `examples/gallery/2D/radio`

- ![Sysinfo](assets/screenshots/sysinfo.png)
  `examples/gallery/2D/sysinfo`

- ![Animated](assets/screenshots/animated.png)
  `examples/gallery/2D/animation`

</div>

### Advanced Charts

<div class="grid cards" markdown>

- ![Spectrogram](assets/screenshots/spectrogram.png)
  `examples/gallery/2D/spectrogram`

- ![Vector Field](assets/screenshots/vectorfield.png)
  `examples/gallery/2D/vectorfield`

- ![Stock Chart](assets/screenshots/stockchart.png)
  `examples/gallery/2D/stockchart`

- ![Polar Demo](assets/screenshots/polardemo.png)
  `examples/gallery/2D/polardemo`

- ![Parasite Plot](assets/screenshots/parasite-plot.png)
  `examples/gallery/2D/parasitePlot`

- ![Bode Plot](assets/screenshots/bode.png)
  `examples/gallery/2D/bode`

- ![Shapes](assets/screenshots/shapes.png)
  `examples/gallery/2D/shapes`

- ![Scale Engine](assets/screenshots/scaleengine.png)
  `examples/gallery/2D/scaleengine`

- ![PyPlot](assets/screenshots/pyplot.png)
  `examples/gallery/2D/pyplot`

</div>

### More Examples

<div class="grid cards" markdown>

- ![Distrowatch](assets/screenshots/distrowatch.png)
  `examples/gallery/2D/distrowatch`

- ![Friedberg Bar](assets/screenshots/friedberg-bar.png)
  `examples/gallery/2D/friedberg`

- ![Friedberg Tube](assets/screenshots/friedberg-tube.png)
  `examples/gallery/2D/friedberg`

- ![Item Editor](assets/screenshots/itemeditor.png)
  `examples/gallery/2D/itemeditor`

- ![Rasterview 1](assets/screenshots/rasterview-1.png)
  `examples/gallery/2D/rasterview`

- ![Rasterview 2](assets/screenshots/rasterview-2.png)
  `examples/gallery/2D/rasterview`

- ![Refresh Test](assets/screenshots/refreshtest.png)
  `examples/gallery/2D/refreshtest`

- ![Spline Editor](assets/screenshots/splineeditor.png)
  `examples/gallery/2D/splineeditor`

- ![TV Plot](assets/screenshots/tvplot.png)
  `examples/gallery/2D/tvplot`

- ![Curve Tracker](assets/screenshots/curvetracker.png)
  `examples/gallery/2D/curvetracker`

- ![Graphic Scale](assets/screenshots/graphicscale.png)
  `playground/graphicscale`

- ![Plot Matrix](assets/screenshots/plotmatrix.png)
  `examples/gallery/2D/plotmatrix`

- ![Rescaler](assets/screenshots/rescaler.png)
  `examples/gallery/2D/rescaler`

- ![SVG Map](assets/screenshots/svgmap.png)
  `playground/svgmap`

- ![Time Scale](assets/screenshots/timescale.png)
  `examples/gallery/2D/timescale`

</div>

### Interactive Demos

<div class="grid cards" markdown>

- ![Axis Pan](assets/screenshots/qwt-scale-builtin-action-pan.gif)
  Axis Dragging

- ![Axis Zoom](assets/screenshots/qwt-scale-builtin-action-zoom.gif)
  Axis Zooming

- ![Figure Overlay](assets/screenshots/figure-widget-overlay.gif)
  Figure Overlay

- ![Series Data Picker](assets/screenshots/series-data-picker.png)
  Data Picker

</div>

## License

Qwt is published under the Qwt License, Version 1.0. The full copyright notice is reproduced below:

```
Qwt Widget Library
Copyright (C) 1997   Josef Wilgen
Copyright (C) 2002   Uwe Rathmann

Qwt is published under the Qwt License, Version 1.0.
```
