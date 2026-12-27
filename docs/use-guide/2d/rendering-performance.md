# Rendering Performance & Curve Smoothing

A `QwtPlotCurve` with a few thousand points is fast no matter how you draw it. Once the data grows to hundreds of thousands or millions of points, or scrolls by at dozens of frames per second, stutter, visual noise and ghosting show up one by one. The sections below follow the drawing pipeline: downsampling, render-time smoothing, hardware acceleration, real-time updates and data-side tuning, with a tuning checklist at the end.

QWT 7's defaults already apply the most important optimization (downsampling is on out of the box), so most applications need no configuration at all. The rest of the page explains when to go further.

> Every step links to the matching [tech report](../../tech-report/index.md) for the algorithms and measurements behind it.

## Cheat Sheet (conclusions first)

Match your symptom to the fix:

| Symptom | Remedy | Section |
|---------|--------|---------|
| Large curves redraw slowly, dragging stutters | Make sure `FilterPointsLTTB` is on (it is by default); switch to `FilterPointsAdaptive` (fidelity) or `FilterPointsPixel` (pixel envelope) after measuring | [Section 2](#2-downsampling-taming-million-point-curves) |
| The curve renders as a "band of noise" | Enable render smoothing via `setSmoothAlgorithm()` | [Section 3](#3-render-smoothing-removing-pixel-level-noise) |
| Worried smoothing flattens peaks | Keep the default feature-preservation threshold `setSmoothPreserveThreshold(3.0)` | [Section 3](#3-render-smoothing-removing-pixel-level-noise) |
| Many curves, rasterization still the bottleneck | Switch to the OpenGL canvas `QwtPlotOpenGLCanvas` | [Section 4](#4-hardware-acceleration-the-opengl-canvas) |
| High-rate appending data (oscilloscope-style) | Incremental painting with `QwtPlotDirectPainter`, avoid full replots | [Section 5](#5-real-time-updates-and-interaction) |
| Ghosting/lag while panning heavy scenes | Toggle between live panning `QwtPlotPanner` and cached panning `QwtPlotCachePanner` | [Section 5](#5-real-time-updates-and-interaction) |
| Squeezing out the last drop of performance | Feed raw-pointer data (`setRawSamples`) to unlock the SIMD fast path; keep x sorted | [Section 6](#6-data-side-tuning) |

## 1. Understand the Rendering Pipeline

Optimization starts with knowing where the time goes. A `QwtPlotCurve` passes through these stages on its way from data to pixels:

```mermaid
flowchart LR
    A["Sample data<br/>N points"] --> B["Visible-range clipping<br/>binary search, O(log N)"]
    B --> C["Downsampling<br/>N points → ~4W points<br/>(W = canvas width in pixels)"]
    C --> D["Render smoothing<br/>low-pass + feature preservation"]
    D --> E["Polygon clipping<br/>ClipPolygons"]
    E --> F["QPainter rasterization<br/>or OpenGL canvas"]
```

Each stage has its own job and switch:

- Visible-range clipping: points outside the canvas never reach the painter. The prerequisite is x-monotonic data: sorted data needs two binary searches, unordered data degrades to a full scan.
- Downsampling: compresses the visible N points to roughly 4W (W = canvas width in pixel columns). This is the biggest win for large data, controlled by paint attributes (Section 2).
- Render smoothing: a low-pass filter over the downsampled polyline that removes pixel-level fuzz, controlled by `setSmoothAlgorithm()` (Section 3).
- Clipping and rasterization: software rasterization via QPainter by default; the whole canvas can be switched to OpenGL (Section 4).

The screen has only so many pixels. A 900-pixel-wide canvas shows at most 900 pixel columns, so the vast majority of a million points share a column with a neighbor, and handing all of them to the rasterizer is pure waste. Downsampling means "draw exactly the points that can show up, at the precision that can show up".

## 2. Downsampling: Taming Million-Point Curves

### Default behavior: nothing to do

QWT 7 enables `ClipPolygons | FilterPointsLTTB` by default on every `QwtPlotCurve`. `FilterPointsLTTB` is a true **LTTB (largest-triangle-three-buckets)** reduction with an **extreme guard**. The visible samples are split into about `4W` equal-count buckets (`W` = canvas width in device pixel columns); each bucket contributes the sample that forms the largest triangle with the previously selected point and the next bucket's average, and the first and last samples are always kept. That base polyline is about `4W` points. The guard also records each bucket's minimum and maximum sample and inserts it in sample order when it deviates by more than one device pixel from the chord between its neighboring selected points. Global visible extremes have top priority and at most one extra point per device pixel column is added, so the output is bounded by `4W + W` (about `5W`) points. Narrow peaks that classic LTTB could skip — the peak tip disappearing while its symbols remain — are no longer lost.

### The algorithms at a glance

| Attribute | How points are chosen | Output budget | Best for | Trade-off |
|---|---|---|---|---|
| **`FilterPointsLTTB`** (default) | Index buckets of equal sample count (`4W` buckets, `4W` output budget); each bucket keeps the largest-triangle sample. The **extreme guard** adds a bucket's min/max sample only when it sticks out by more than 1 device pixel, largest deviations first. | Base `4W` + at most `W` extra points (`≤5W` for normal widths). | General curves, waveforms and spectra; default choice when both shape fidelity and a predictable frame time matter; PDF/SVG. | Two full passes; mapper is slower than the SIMD MinMax reducer, but the full frame is bounded. |
| **`FilterPointsAdaptive`** | Clusters consecutive samples by **device pixel column**. If there are at most about 2 samples per column (`N ≤ 2W`), maps all samples 1:1. Otherwise, inside each column keeps the first sample, every sample whose device-pixel y differs by at least 1 px from the last kept one, and the last sample; flat clusters collapse to one point; noisy columns fall back to an ordered first/min/max/last quadruple. | **No fixed multiple of W.** Roughly the vertical pixel travel of the curve; one column can emit up to about `4 + span + 1` points. | Oversampled smooth curves — spectra/oscilloscopes with many samples per peak; highest fidelity to the original shape, ramps stay ramps. | Output, and therefore frame time, is data dependent: usually fewer points and faster than LTTB on smooth spectra, but multi-peak/high-frequency data can emit many more points (measured 20× on a 1M 50-cycle sine) and be several times slower. |
| **`FilterPointsMinMaxLTTB`** | Splits the visible samples into `2W` index buckets and keeps the min-y and max-y sample of every bucket (both, in sample order). Uses SIMD argmin/argmax (AVX2/SSE4.2) when the data source has raw `double*` y values. | About `4W` points (`≤2` per bucket). | Fixed output budget; deterministic **every-bucket** extreme preservation; fastest reducer when raw arrays are available; noise bands must stay visible. | May collapse a narrow peak that is sampled by more points than a bucket holds into a vertical stroke and lose its shoulders; less shape-faithful than LTTB/Adaptive. |
| **`FilterPointsPixel`** | Allocates one bin per device pixel column and keeps that column's first, min-y, max-y and last samples (emitted at fixed sub-pixel slots). | At most 4 points per column (dense curves usually emit 2). | Pixel-level envelope is the only goal: pure-noise signals, measurement bands; fewest vertices and cheapest rasterization. | The column envelope discards sample order and turns smooth ramps into a 1 px staircase; fixed +0.25/+0.75 sub-pixel positions bias geometry, so it is a poor choice for exact PDF/SVG export. |
| `FilterPoints` / `FilterPointsAggressive` (legacy) | Drop duplicate pixel positions / merge each pixel column to a 4-point quad; the latter is deprecated and only acts while pixel alignment is on. | Nearly the input count when almost every sample maps to a different pixel. | Existing code only. | `FilterPoints` is often *slower* than no reduction on dense data; `FilterPointsAggressive` loses shape and is superseded by `FilterPointsAdaptive`. |

All four modern reductions respect the device pixel ratio (`setDevicePixelRatio()`); they differ in what survives and in how many vertices reach the rasterizer. If several attributes are enabled at once, the mapper's fixed priority is `FilterPointsAdaptive > FilterPointsPixel > FilterPointsLTTB > FilterPointsMinMaxLTTB > FilterPointsAggressive` — enable only one.

### Performance at a glance

Measured on the current development build with Qt 6.7.3, MSVC Release, an offscreen `QwtPlot` of 984×802 (935×777 canvas), a 2 px antialiased blue line, a dotted grid and `QVector<QPointF>` samples; each value is the median of 9–21 frames. The table shows **full-frame time relative to the current default `FilterPointsLTTB` (the bracketed number is the absolute ms of that run)**. Absolute milliseconds depend on the machine and its load; compare the ratios, not the raw numbers, and do not mix them with older Qt 5 tables. The `chartbench 1M` row is a data-set name from the comparison harness, [`chartbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/chartbench), which now lives in the standalone [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark) repository.

| Dataset | `FilterPointsLTTB` (default) | `FilterPointsMinMaxLTTB` | `FilterPointsAdaptive` | `FilterPointsPixel` | No reduction |
|---|---:|---:|---:|---:|---:|
| Test dataset, DPR=1 | 1.00× (51.4) | 0.96× (49.1) | 1.11× (57.0) | 0.95× (48.7) | 1.23× (63.1) |
| Test dataset, DPR=2 | 1.00× (164.6) | 1.07× (176.9) | **0.85×** (140.4) | 1.12× (184.4) | 0.89× (146.9) |
| Synthetic spectrum, 1.23M points | 1.00× (93.7) | 0.57× (53.2) | **0.61×** (57.0) | 0.56× (52.6) | 16.3× (1526) |
| chartbench 1M | 1.00× (92.3) | 0.51× (47.4) | **0.54×** (49.9) | 0.51× (46.8) | 23.8× (2201) |
| 50-cycle sine, 1M points | 1.00× (72.5) | 0.64× (46.7) | **2.37× (171.8)** | 1.19× (86.1) | 20.2× (1463) |

What the numbers mean:

- **Where the time goes.** Pure mapping (`QwtPointMapper::toPolygonF`) is cheaper for Adaptive than for the default LTTB on common smooth data (no area computation), and `FilterPointsMinMaxLTTB`'s SIMD argmin/argmax is the fastest fixed-budget mapper (about 2–4× faster than default LTTB). But the full frame is dominated by how many vertices are rasterized. For the 1.23M spectrum and chartbench data Adaptive emits fewer points than LTTB and finishes the frame in about 0.54–0.61× of the time; on the 50-cycle sine it emits 73,391 points versus 3,656 and takes 2.37×. **Adaptive is neither always faster nor always slower: its cost follows the vertical pixel travel of the signal.**
- **The test dataset.** The guarded default emits 4,570 points (old LTTB 3,656); Adaptive emits 12,631. At DPR=1 Adaptive's mapper is faster (0.53 vs 0.85 ms) but the frame is 1.11× of the default; at DPR=2 Adaptive is 0.85× (faster than the default). The choice is close; do not assume Adaptive will only cost a little or will always win.
- **Fixed-budget alternatives.** `FilterPointsMinMaxLTTB` is usually ~1.5–2× faster than default LTTB in the full frame while unconditionally keeping every bucket's extremes, at the cost of narrow-peak shape. `FilterPointsPixel` emits the fewest points (1,828 in this setup) and is fastest or near-fastest on most data, but draws a pixel-column envelope with staircase ramps.
- **Worst cases.** On full-height white noise every segment crosses most of the canvas; all algorithms become rasterization-bound and can take hundreds of milliseconds to seconds per frame. Fewer vertices, render smoothing or a lower refresh rate are the practical tools there.

For the complete tables, the mapper-only timings and the test-data width sweeps that verify apex preservation (old LTTB lost peaks; the guarded version loses none), see Sections 5.5, 5.6 and 6.4 of the [tech report](../../tech-report/curve-downsampling.md#64-runtime-of-the-current-implementation-and-algorithm-selection).

### Choosing an algorithm

| Your situation | Use | Why |
|---|---|---|
| Everyday scientific curves, waveforms, spectra; you want a safe default and a bounded frame time | **`FilterPointsLTTB`** (default) | True LTTB shape fidelity plus the extreme guard; `4W + W` upper bound; no configuration needed. |
| Oversampled smooth spectra or oscilloscope traces with many samples per peak; the best possible fidelity matters and you can measure the cost for your data | **`FilterPointsAdaptive`** | Ordered 1-device-pixel selection inside each pixel column keeps ramps smooth; often fewer points and faster full frame than LTTB on smooth data. Its output is not bounded by a multiple of `W`, so multi-peak/high-frequency data can be several times slower than LTTB. |
| A fixed output budget; every bucket's extremes must be guaranteed; SIMD speed matters and some shape loss is acceptable | **`FilterPointsMinMaxLTTB`** | Unconditional per-bucket min/max preservation and the fastest SIMD mapper; watch out for narrow peaks collapsing into vertical strokes. |
| The pixel-column envelope is the only goal, or you need the fewest vertices (pure noise, measurement bands) | **`FilterPointsPixel`** | Cheapest reducer and fewest points; accepts staircase ramps and fixed sub-pixel positions. |
| Fewer visible points than about 4× the canvas width, or zoomed in to below ~2 samples per column | **No downsampling** | The reduce algorithms fall back to plain mapping by themselves; Adaptive's density gate keeps every sample. |
| Exporting PDF/SVG with geometrically exact coordinates | **`FilterPointsLTTB` or `FilterPointsAdaptive`** | They keep real sub-pixel sample coordinates; the fixed sub-pixel slots of `FilterPointsPixel` bias geometry. |
| Legacy code uses `FilterPointsAggressive` or `FilterPointsPixel` | Migrate to **`FilterPointsAdaptive`** or keep the default LTTB | Both legacy filters are deprecated; `FilterPointsAggressive` only works with pixel alignment and loses ramps and narrow shoulders. |

The short version: **default to `FilterPointsLTTB`; switch to `FilterPointsAdaptive` when your data is an oversampled smooth spectrum and you have measured that its data-dependent output is affordable; switch to `FilterPointsMinMaxLTTB` when a fixed budget plus absolute per-bucket extreme preservation and speed outweigh shape; use `FilterPointsPixel` only when the pixel envelope itself is the objective.**

### Hands-on: controlling the filter attributes

`ClipPolygons` and `FilterPointsLTTB` are already on by default. To try another reduction, turn the default off and enable exactly one alternative:

```cpp
#include <qwt_plot_curve.h>

QwtPlotCurve* curve = new QwtPlotCurve("sensor-a");
curve->setSamples(xData, yData, 1000000);   // one million points
curve->attach(plot);

// On by default; written out here for clarity
curve->setPaintAttribute(QwtPlotCurve::ClipPolygons, true);
curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, true);

// Oversampled smooth spectra, fidelity first (data-dependent output size):
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsAdaptive, true);

// Fixed budget + guaranteed per-bucket extremes + SIMD speed, shape second:
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsMinMaxLTTB, true);

// Pixel-column envelope / fewest points (noise, not exact geometry):
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsPixel, true);
```

If several filter attributes are on at once, the internals resolve them by the fixed priority `FilterPointsAdaptive > FilterPointsPixel > FilterPointsLTTB > FilterPointsMinMaxLTTB > FilterPointsAggressive`; enable one at a time.

### Verify it yourself

- [`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench) (now in the standalone [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark) repository) is the dedicated timing benchmark: adjustable point count (1,000–10,000,000), frame count and waveform; it covers `FilterPoints`, `FilterPointsAggressive`, `FilterPointsPixel`, `FilterPointsLTTB` and `FilterPointsMinMaxLTTB` (it does not include Adaptive).
- `examples/gallery/2D/downsample_demo` switches all modern reductions including **`FilterPointsAdaptive`**, shows the number of mapped points, and reports the paint time of the current dataset/algorithm/view combination, so it is the quickest place to compare Adaptive against LTTB on your signal shape.
- Toggling `Method` on the same data shows how differently narrow peaks and ramps survive; selecting `FilterPointsLTTB` with and without the pixel-alignment switch also demonstrates the separate alignment stage (next tip).

> Deep dive: algorithm derivation, the extreme guard, SIMD acceleration, pixel-level fidelity and the full performance tables are in the tech report [Downsampling Curves for the Screen: LTTB Theory and the QWT7 MinMax Bucket](../../tech-report/curve-downsampling.md).

> **Tip — Still stepped after downsampling?**
>
> If a dense antialiased curve shows a one-pixel staircase on its shallow flanks while a coarser version of the same data looks smooth, the cause is vertex pixel snapping rather than the reduction algorithm. See [Pixel Alignment & Dense Curves](downsampling-pixel-align.md) for the one-line global switch and the per-algorithm guidance.


## 3. Render Smoothing: Removing Pixel-Level Noise

### Why downsampling still leaves fuzz

"Keep the visible extremes" — the default LTTB's extreme guard and the MinMax buckets both do — has a side effect: the extremes of random noise survive too. A 100,000-point noisy spectrum, once downsampled, still shows a noise band ~65 pixel rows thick, and the curve looks like a fuzzy ribbon instead of a line.

Render smoothing fixes exactly that: a low-pass filter applied to the downsampled polyline inside the paint pipeline. It changes only the rendered pixels; the samples in `data()` are untouched, so analysis and export still see the original values.

### Hands-on: enabling smoothing

The snippet below enables render smoothing on a 100,000-point noisy spectrum: `setSmoothAlgorithm()` selects the Gaussian low-pass, `setSmoothWindow()` sets the window size, and `setSmoothPreserveThreshold()` controls feature preservation.

```cpp
QwtPlotCurve* curve = new QwtPlotCurve("spectrum");
curve->setSamples(samples);                                     // 100,000-point noisy spectrum
curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, true); // downsample first

curve->setSmoothAlgorithm(QwtPlotCurve::GaussianSmoothing);     // Gaussian low-pass
curve->setSmoothWindow(15);             // window of 15 polyline points (default 9)
curve->setSmoothPreserveThreshold(3.0); // feature-preservation threshold (default 3.0; 0 = off)
curve->attach(plot);
```

Measured on a 100,000-point spectrum (900×500 canvas): the noise band collapses from 65.4 to 6.1 pixel rows, while narrow peaks and deep dips stay on exactly the same pixel rows as the unsmoothed render. That is feature preservation at work: structures rising ~2× above the noise scale are restored to their original position and height.

### Gaussian or Savitzky-Golay

| | `GaussianSmoothing` | `SavitzkyGolaySmoothing` |
|---|---|---|
| Noise suppression | Strongest (~29% of input noise remains) | Weaker (~39% at the same window) |
| Peak retention | Narrow peaks are shortened (closed-form attenuation) | Much better (polynomial preservation) |
| Best for | General denoising: spectra, acquired signals | Peak-dense spectra, chromatograms |
| Extra parameter | — | `setSmoothPolynomialOrder(3)`; orders 2 and 3 are identical |

Rule of thumb: use Gaussian for noise-limited data and Savitzky-Golay for peak-limited data; if SG leaves too much noise, widen the window (21–31) to compensate.

### Tune interactively with the curvesmoothing example

`examples/gallery/2D/curvesmoothing` exposes both algorithms, window, order and preservation threshold as live controls, shows "default render vs smoothed render" side by side, and has a `Run Benchmark` button (50 replots each). Dragging `Preserve` to 0 visibly shortens the narrow peaks, which is why feature preservation exists.

![curvesmoothing example: smoothing comparison on a 100,000-point noisy spectrum](../../assets/screenshots/curvesmoothing.png)

> Deep dive: full derivations of both kernels (moment conditions, noise-gain identity, peak-attenuation theorem) and the feature-preservation algorithm in the tech report [Curve Rendering: Gaussian, Savitzky-Golay and Feature Preservation](../../tech-report/curve-smoothing.md).

## 4. Hardware Acceleration: The OpenGL Canvas

Downsampling solves "too many points"; the OpenGL canvas solves "painting too slowly" by moving rasterization from the CPU (QPainter) to the GPU. Swap the canvas and nothing else changes:

```cpp
#include <qwt_plot_opengl_canvas.h>

auto* canvas = new QwtPlotOpenGLCanvas(plot);
plot->setCanvas(canvas);   // curves, axes, everything else stays as-is
```

When it pays off:

- Worth it: many large curves repainted at high rate (live monitoring), or software rasterization visibly saturating a CPU core (the `refreshtest` example compares both canvases directly);
- Skip it: static plots, image/PDF export (export goes through `QwtPlotRenderer`, independent of the canvas), or deployments with GPU compatibility concerns.

CMake dependencies, surface-format customization and other details: [OpenGL Canvas](opengl.md).

![refreshtest example: canvas refresh-rate comparison](../../assets/screenshots/refreshtest.png)

## 5. Real-Time Updates and Interaction

### Incremental painting: QwtPlotDirectPainter

Oscilloscope-style applications append thousands of points per second. Replotting the whole widget for every append is wasteful, so `QwtPlotDirectPainter` paints only the new segment straight onto the canvas:

```cpp
#include <qwt_plot_directpainter.h>

auto* directPainter = new QwtPlotDirectPainter(plot);
directPainter->setClipping(true);

// After appending data, draw only the new index range instead of the whole curve
directPainter->draw(curve, fromIndex, toIndex);
```

`examples/gallery/2D/oscilloscope` and `examples/gallery/2D/realtime` show the complete pattern: rolling window + incremental painting + periodic full replot for correction.

![oscilloscope example: incremental painting](../../assets/screenshots/oscilloscope.png)

![realtime example: 60 FPS live data stream](../../assets/screenshots/realtime.png)

### Performance profiles of the interaction tools

| Tool | Behavior | Performance profile |
|------|----------|---------------------|
| `QwtPlotPanner` | **Live redraw** while dragging | Best feel; may drop frames on heavy scenes |
| `QwtPlotCachePanner` | Drags a **pixel cache**, redraws on release | Never stutters; shows the cached bitmap while dragging |
| `QwtPlotAxisZoomer` | Rubber-band zoom (2 axes) | Zoom always triggers a full redraw — fine once downsampling is on |

For stuttery panning of heavy scenes, switch to `QwtPlotCachePanner`; if the cached ghosting feels wrong, switch back to `QwtPlotPanner`. Full usage in [Panner](panner.md) and [Zoomer](zoomer.md).

![Live panning in action](../../assets/screenshots/qwt-realtime-panner.gif)

### Throttle your replots

When the data source pushes at high rate, do not `replot()` per sample; coalesce repaints to a fixed frame budget (30–60 FPS) with a timer. `examples/gallery/2D/cpuplot` demonstrates the standard "cache on arrival, repaint on timer" pattern:

![cpuplot example: timer-throttled monitoring curves](../../assets/screenshots/cpuplot.png)

## 6. Data-Side Tuning

How fast the pipeline runs also depends on the shape of the data you feed it.

1. Keep x monotonic: visible-range clipping relies on binary search, O(log N) for sorted data and a full scan otherwise; on a million points the difference is orders of magnitude.
2. Prefer raw-pointer data sources: `setRawSamples(xArray, yArray, n)` or `QwtPointArrayData<double>` / `QwtCPointerData<double>` let the downsampler grab contiguous `double*` arrays and take the SIMD (AVX2/SSE4.2) per-bucket argmin/argmax fast path; `QVector<QPointF>` goes through the generic per-point virtual-call path. With `setRawSamples` you own the array lifetime (see the [curve tutorial](curve.md)).
3. NaN is not free: NaN splits the polyline into segments and pushes the downsampler onto the scalar path. Behavior and performance impact: [NaN Handling](../general/nan-handling.md); measure it yourself with `examples/gallery/2D/nanperf` (NaN ratio sweep across the five filter attributes).

The full menu of data ingestion options (`setSamples` overloads, custom `QwtSeriesData`) lives in [Series Data](../general/series-data.md).

## 7. Tuning Checklist

Work through it in order, measuring after each step ([`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench) and the `Run Benchmark` buttons both give numbers):

1. More than 10× as many points as canvas columns? → Confirm downsampling is on (default; make sure legacy calls like `setPaintAttribute(QwtPlotCurve::FilterPoints, ...)` did not override it);
2. Is x monotonic? Is the data source a raw-pointer container? → Fix the data side first (Section 6);
3. Noise hurting your eyes? → Enable render smoothing; start with Gaussian w=15, τ=3; switch to SG if peaks shrink (Section 3);
4. Still slow? → Switch to the OpenGL canvas (Section 4);
5. Appending at high rate? → `QwtPlotDirectPainter` incremental painting + timer-throttled replots (Section 5);
6. Interaction lagging? → Cached panning for heavy scenes; confirm downsampling for zooming (Section 5).

## Related Examples

| Example | What it shows |
|---------|---------------|
| [`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench) (standalone repository) | Timing benchmark and visual comparison of the reduction methods (not including `FilterPointsAdaptive`) |
| `examples/gallery/2D/curvesmoothing` | Interactive tuning and benchmarking of all smoothing parameters |
| `examples/gallery/2D/nanperf` | NaN ratio × filter attribute performance sweep |
| `examples/gallery/2D/oscilloscope` | `QwtPlotDirectPainter` incremental oscilloscope |
| `examples/gallery/2D/realtime` | 60 FPS live data stream |
| `examples/gallery/2D/cpuplot` | Timer-throttled monitoring curves |
| `examples/gallery/2D/refreshtest` | Canvas refresh-rate comparison (raster vs OpenGL) |

## Deep Dives

- Tech report: [Downsampling Curves for the Screen: LTTB Theory and the QWT7 MinMax Bucket](../../tech-report/curve-downsampling.md)
- Tech report: [Curve Rendering: Gaussian, Savitzky-Golay and Feature Preservation](../../tech-report/curve-smoothing.md)
- Tutorials: [Curve](curve.md), [OpenGL Canvas](opengl.md), [Panner](panner.md), [Zoomer](zoomer.md)
