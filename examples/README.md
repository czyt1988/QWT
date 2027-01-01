# Qwt example gallery

All interactive 2D and 3D examples are pages of one application, `qwt_examples`.
The gallery replaces the former per-example executables: it owns the page
navigation, lifecycle, lazy construction, cached heavy pages, screenshot
protocol and the source-path information shown in the status bar.

## Directory layout

The gallery directory owns the application, its shared helpers and every
example page. The examples root contains no 2D or 3D source trees of its own:

```text
examples/
├── gallery/
│   ├── main.cpp, GalleryWindow.*   gallery application
│   ├── common/                     shared page helpers and icons
│   ├── 2D/<page>/                  a 2D page and its private sources
│   └── 3D/<page>/                  a 3D page and its private sources
├── staticExample/                  amalgamated single-file build demo
└── qmakeExample/                   qmake integration demo
```

Every visual example, including its private headers, sources and UI files,
lives inside its page directory under `examples/gallery`. The two diagnostic
harnesses below `examples/gallery/2D` are the only non-page programs in that
tree; `staticExample` and `qmakeExample` remain separate top-level folders
because they demonstrate build integration instead of a plot.

## Build and run

The gallery is built when `QWT_CONFIG_BUILD_EXAMPLE` is enabled (the default):

```powershell
cmake -S . -B build -G "Visual Studio 16 2019" -A x64 `
  -DCMAKE_PREFIX_PATH=C:/Qt/6.7.3/msvc2019_64 `
  -DQWT_CONFIG_BUILD_EXAMPLE=ON
cmake --build build --config Release --target qwt_examples
.\build\bin\Release\qwt_examples.exe
```

On single-config generators the executable is `build/bin/qwt_examples`.

```text
qwt_examples                         open the category navigator
qwt_examples --page 2d/sinusplot      open a page directly
qwt_examples --list-pages             print page ids, titles and source directories
qwt_examples --validate-pages --source-root <repo>
qwt_examples --smoke-test             cycle all pages and check lifecycle invariants
```

Without `--page`, the gallery opens `Figure Grid` (`2d/figuregrid`) and shows
every category expanded. Window geometry and dock layout are restored from
`QSettings`; the current page and expansion state are not persisted.

A page is only registered when every Qwt module it requires is enabled at
configure time (`Plot`, `Polar`, `Widgets`, `OpenGL`, `Plot3D`, `Svg`). The
gallery links optional modules only when they are part of the build. Pages
marked heavy (large data sets, threads or an OpenGL context) are cached with a
limit of one; ordinary pages stay cached while switching.

The screenshot command line and the regeneration workflow are documented in
[SCREENSHOTS.md](SCREENSHOTS.md).

## Toolbars

Every gallery toolbar follows the shared rules implemented in
`common/qwt_example_toolbar.h` (`QwtExampleUi`):

- tool buttons are icon-only (`Qt::ToolButtonIconOnly`); the action text stays
  the accessible name and is never painted under or beside the icon;
- the icon extent matches the height of a combo box of the same style
  (`QwtExampleUi::controlIconSize()` resolves it from a polished probe combo),
  so icons and the configuration widgets line up across fonts and DPI;
- every icon action and every widget-based `QToolButton` has a descriptive
  tooltip; `QwtExampleUi::polishToolBar()` falls back to the button text when
  a tooltip was forgotten.

`QwtExampleWindow::addToolBar()` and the window's `showEvent()` apply the rules
to every toolbar of a page, including toolbars created from designer `.ui`
files or populated after `addToolBar()`. `GalleryWindow::runSmokeTest()`
asserts the rules on every page. New icon buttons should use
`QwtExampleUi::createToolButton()` for toolbar widgets or an icon `QAction`
with `setToolTip()`.

## Translations

The gallery ships a Simplified Chinese catalogue,
`i18n/qwt_examples_zh_CN.ts`. At startup `main.cpp` checks the operating
system locale: a Chinese locale installs the embedded catalogue and shows
Chinese, every other locale keeps English. `--language zh_CN` and
`--language en` override the detection for testing and screenshots.

The build regenerates the translation on every compile in which a gallery
source or the `.ts` changed: `lupdate` refreshes `qwt_examples_zh_CN.ts` from
the sources, `lrelease` compiles it to `qwt_examples_zh_CN.qm` below the build
tree (`examples/gallery/i18n`), and `rcc` embeds the QM at `:/i18n/`. The Qt
`LinguistTools` component (or `lupdate`/`lrelease` on `PATH`) is therefore
needed for the gallery build; without the tools CMake warns and the gallery
keeps the English UI.

Mark user-visible strings with `tr()` in `QObject` subclasses or with
`QObject::tr()` (the shared context used by the example pages) so `lupdate`
extracts them, then add the Chinese text to the TS file (or edit it with Qt
Linguist). Page titles and categories are extracted through the anchors in
`common/qwt_example_page_messages.cpp` and translated by `GalleryWindow` at
display time; extend that file when adding a page. Strings looked up through
`QObject::tr( variable )` also need an anchor there with the context
`QObject`.

### Intentionally not pages

- `examples/gallery/2D/nanperf` and `examples/gallery/2D/refreshtest` are standalone
  performance/diagnostic harnesses with their own command-line contracts; they
  remain independent executables.
- `examples/staticExample` and `examples/qmakeExample` demonstrate build and
  deployment integration rather than a visual example.
- `playground/` keeps the remaining experiments that have not been ported to the
  gallery; they are not part of the examples build.

## Add a page

Create `examples/gallery/2D/<name>/qwt_example_page.cpp` or
`examples/gallery/3D/<name>/qwt_example_page.cpp` (plus the example's headers and
sources). There is no per-example `CMakeLists.txt`: the gallery globs
`2D/*/qwt_example_page.cpp` and `3D/*/qwt_example_page.cpp` below its own
directory, compiles every source/header/UI/qrc
in the directory, and links it into `qwt_examples`.

Put all example classes in a uniquely named namespace, for example
`QwtExamples::Myexample`, to avoid collisions between same-named classes from
different examples. Existing `QMainWindow`-based examples should derive from
`QwtExampleWindow` (`examples/gallery/common/qwt_example_window.h`), which provides
toolbars, docks, a status bar and menu-to-toolbar conversion for an embedded
page. Keep the example widget's parent ownership in mind: the factory receives
the gallery page parent and must return a new widget.

Register the page from the same file:

```cpp
#include "../../common/qwt_example_page.h"
#include <QComboBox>

namespace QwtExamples {
namespace Myexample {

QWidget* createPage(QWidget* parent)
{
    MyWindow* window = new MyWindow(parent);
    window->resize(800, 600);
    return window;
}

bool applyVariant(QWidget* page, const QString& variant)
{
    QComboBox* box = page->findChild<QComboBox*>("typeBox");
    if (!box)
        return false;
    if (variant == QLatin1String("grouped"))
        box->setCurrentIndex(0);
    else if (variant == QLatin1String("stacked"))
        box->setCurrentIndex(1);
    else
        return false;
    return true;
}

// bool runHeadless(QWidget* page, const QStringList& args, int* exitCode);

}
}

QWT_EXAMPLE_PAGE(
    "2d/myexample", "My Example", "Charts",
    "examples/gallery/2D/myexample/", QwtExampleFeature::Plot,
    QwtExamples::Myexample::createPage,
    QwtExamples::Myexample::applyVariant,
    nullptr, false );
```

`QWT_EXAMPLE_PAGE` arguments:

1. stable lowercase page id (`<level>/<directory>`, e.g. `2d/sinusplot`);
2. title shown in the navigator;
3. category used to group the navigator tree;
4. repository-relative source directory (normally ending with `/`);
5. required `QwtExampleFeature` flags joined with `|` (the CMake parser reads this
   expression, so keep it a plain flag expression with no commas);
6. `QWidget* createPage(QWidget* parent)` factory;
7. optional `bool applyVariant(QWidget* page, const QString& variant)` handler;
8. optional `bool runHeadless(QWidget* page, const QStringList& args, int* exitCode)`
   handler, called after the page is shown in non-screenshot mode; return true
   when it handled the arguments and set the process exit code;
9. `true` for heavy pages.

The source path is metadata only: the gallery status bar uses it to show and
open the page's source directory. Do not derive paths from `__FILE__`; absolute
build paths must not leak into the UI. Page-specific screenshots are declared
in `examples/screenshots-manifest.json`; page-specific command-line arguments
survive `QApplication` startup via `qwtExampleStartupArguments()` if an
example needs options consumed by Qt (for example `--style`).
