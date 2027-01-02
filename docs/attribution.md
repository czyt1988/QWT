# Attribution and Upstream

This page records where the code in this repository comes from, which parts have been changed, and how the project relates to upstream Qwt. It supplements the license files in the repository root; it does not replace them.

## Relationship with upstream Qwt

Qwt is developed by **Uwe Rathmann** and hosted on SourceForge: <https://sourceforge.net/projects/qwt/> (documentation: <https://qwt.sourceforge.io/>). Since December 2026 the upstream git repository is maintained at <https://github.com/uwerat/qwt>, as announced in the [SourceForge news](https://sourceforge.net/p/qwt/news/2026/12/git-repository-moved-to-github/).

Upstream Qwt is **actively maintained**. Uwe is working on Qwt 6.4 and upstream Qwt 7.0; the planned work is tracked in the upstream [GitHub issues](https://github.com/uwerat/qwt/issues), and CMake is already part of upstream Qwt.

This project started from Qwt 6.2.0 and is an independent fork. It is **not affiliated with, sponsored by, or endorsed by** the Qwt project or its author. It is not a drop-in replacement for upstream Qwt 6.x and is not upstream's Qwt 7.0. In v7.9.0 it selectively merged changes from upstream Qwt 6.3.0 while keeping its Qwt 6.2-based architecture.

### Planned rename

The relationship and the project name were discussed with Uwe Rathmann in [uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30). Uwe noted that "Qwt 7" could be mistaken for an official Qwt version, especially now that upstream is working toward Qwt 7.0. The project will therefore be renamed and will no longer use "Qwt 7" or a similar name.

The new name has not been chosen yet. The repository, CMake package, library, header and `Qwt*` class names stay unchanged for now, so existing users do not face another source or binary break. The [README](https://github.com/czyt1988/QWT/blob/dev/README.MD) and this page will be updated when the rename is complete.

### Cooperation with upstream

The fork's history, the earlier mistake in this repository's README (which had claimed that upstream maintenance had stopped), and the naming and attribution questions were explained in [uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30). Upstream Qwt welcomes contributions as small, focused pull requests; generally useful, isolated improvements from this fork will be offered upstream the same way rather than as a merge of the whole fork.

## Qwt lineage and modifications

The Qwt-derived part of this repository is based on Qwt 6.2.0:

- Copyright (C) 1997 Josef Wilgen
- Copyright (C) 2002 Uwe Rathmann
- License: Qwt License, Version 1.0 — see [`COPYING`](https://github.com/czyt1988/QWT/blob/dev/COPYING)

This is a **modified version of Qwt**: many existing files have been changed and many new files have been added. The upstream copyright and license notices are preserved. The main changes relative to Qwt 6.2.0 are:

- **Build and structure**: a CMake package with three libraries (`qwt::core`, `qwt::plot`, `qwt::plot3d`), Qt 5.12+/Qt 6 support, C++11/C++17, and all-in-one as well as per-module amalgamated sources.
- **2D plotting**: the `QwtFigure` layout container with retained grid tracks, parasite plots and multi-axis support, refactored pan/zoom classes, data picking for every series type, built-in axis interaction, box charts, inside ticks, the `QwtPyPlot` high-level API, scientific colormap presets, color cycles, SIMD-accelerated downsampling and explicit NaN handling.
- **3D plotting**: a complete rewrite of the 3D module; see the next section.
- **Upstream 6.3.0 changes**: v7.9.0 selectively merged the monotonic curve query API (`QwtPlotCurve::adjacentPoint()` / `interpolatedValueAt()`), the `QwtPlotIntervalCurve::TubeAsLines` renderer, `QwtSeriesData::firstSample()` / `lastSample()`, unconditional raster polyline splitting and the `QwtPlotOpenGLCanvas` sample-count handling. This is a selective merge, not a full upgrade.

For a feature overview see the [Qwt 7.0 New Features](use-guide/qwt7-new-features.md) page.

## QwtPlot3D lineage and substantial rewrite

The 3D module began as the standalone `QwtPlot3D` library from the Qt 3/4 era by **Michael Bieber**, obtained from the [SciDAVis/qwtplot3d](https://github.com/SciDAVis/qwtplot3d) repository. It was integrated into this project in v7.1.

- Copyright (C) 2003–2005 Michael Bieber
- License: QwtPlot3D license — see [`COPYING-qwtplot3D`](https://github.com/czyt1988/QWT/blob/dev/COPYING-qwtplot3D)

The QwtPlot3D license requires that the origin of the software is not misrepresented, that altered versions are plainly marked as altered and not presented as the original software, and that the notice is not removed. This page, the README and the 3D documentation therefore mark the module as **heavily modified**, and the original license and copyright notice remain in the repository.

Since the 7.3 series the module has been substantially rewritten:

- The `Qwt3D` namespace was removed; all classes now live in the global scope with the `Qwt3D` prefix.
- The widget-per-plot design was replaced by a **Plot + Item** architecture: `Qwt3DPlot` is a rendering window that owns the GL context, view, lighting and coordinate system but no plotting data, while `Qwt3DPlotItem` is the base class of drawable items mounted with `attach()` / `detach()`. `Qwt3DSurface`, `Qwt3DBar`, `Qwt3DLine` and `Qwt3DWaterfall` are concrete items, and several items can share one plot.
- Rendering moved to VBO/VAO and GLSL 3.3 Core shaders, with CPU-side matrices, texture-based labels and CPU-generated geometry. The fixed-function pipeline is no longer used for normal drawing; gl2ps remains only as a compatibility-profile path for vector export.
- Raw back-pointers from drawables, mappings and color functors to the top-level widget were removed. Mappings return data, color and theme objects are value objects, and drawables receive a render context.
- New item types, a theme system with presets, and the `Qwt3DColorMapColor` adapter that connects the core colormap presets to 3D surfaces were added. The grid convention changed from the legacy `z[column][row]` to row-major `data[row][column]`.

The current 3D module is **not the original QwtPlot3D** and is source-incompatible with the earlier 3D API. Some data conventions and mathematical code from the original library are still used, and Michael Bieber's copyright and license continue to apply. See the [3D Plot Introduction](use-guide/3d/3d-plot.md), the [3D Plot Architecture](use-guide/3d/3d-architecture.md) and the [3D Module Refactoring Guide](dev-guide/plot3d-refactor.md).

If you are Michael Bieber or a maintainer of QwtPlot3D and would like this attribution adjusted, please open an issue.

## Bundled gl2ps

The 3D module bundles **gl2ps** in `src/plot3d/3rdparty/gl2ps/` for PDF/SVG/EPS vector export:

- Copyright (C) 1999–2020 Christophe Geuzaine
- License: GL2PS License, Version 2 — see [`src/plot3d/3rdparty/gl2ps/COPYING.GL2PS`](https://github.com/czyt1988/QWT/blob/dev/src/plot3d/3rdparty/gl2ps/COPYING.GL2PS)

The gl2ps source is dual-licensed under the GNU LGPL v2 or later and the GL2PS License; this repository distributes it under the GL2PS License.

## License files

| File | Covers |
|:-----|:-------|
| [`COPYING`](https://github.com/czyt1988/QWT/blob/dev/COPYING) | Qwt License, Version 1.0 (Qwt-derived code) |
| [`COPYING-qwtplot3D`](https://github.com/czyt1988/QWT/blob/dev/COPYING-qwtplot3D) | QwtPlot3D license (origin of the 3D module) |
| [`src/plot3d/3rdparty/gl2ps/COPYING.GL2PS`](https://github.com/czyt1988/QWT/blob/dev/src/plot3d/3rdparty/gl2ps/COPYING.GL2PS) | GL2PS License, Version 2 (bundled gl2ps) |

If you believe that something is attributed incorrectly or is missing, please open an issue on [GitHub](https://github.com/czyt1988/QWT/issues). We will correct it promptly.
