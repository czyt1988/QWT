# Q63-02 `QwtPlotIntervalCurve::TubeAsLines` — verification and benchmark report

- Branch: `feature/q63-02-tube-as-lines`
- Baseline commit (default polygon path captured before any source change): `87d816b`
- Toolchain: Visual Studio 16 2019 (MSVC 19.29.30154.0) x64, Release, Qt 6.7.3 `msvc2019_64`
- Machine: Windows 11, 12th Gen Intel Core i7-1260P, 32 GB RAM
- Scope: `src/plot/qwt_plot_intervalcurve.h/.cpp`, `tests/interval_curve_tube_test/**`,
  one line in `tests/CMakeLists.txt`; no core changes, no changelog/amalgamate changes.

## 1. Implementation summary

`TubeAsLines = 0x10` is an opt-in paint attribute. When it is enabled and every
precondition holds, `drawTube()` delegates to a line renderer instead of building a
`2 * sampleCount` polygon:

1. **Validation pass** (`O(n)` over the selected `from..to` range): reject non-finite
   samples/interval bounds, non-monotonic value coordinates, fewer than two samples,
   invalid `from/to`, and mapped coordinates outside the supported range.
2. **Bucketing pass** (`O(n)`): sample value coordinates are mapped through the scale
   maps to logical coordinates and then through `painter->deviceTransform()` to
   device coordinates. The value axis is `x` for `Qt::Vertical` and `y` for
   `Qt::Horizontal`. Samples are aggregated into buckets of one device pixel along
   that axis. Each bucket records the first/last boundary values (for connectors) and
   the envelope min/max of both boundaries. At most one entering and one leaving
   anchor are kept for samples outside the canvas, so interpolation towards the
   canvas edge stays bounded by the canvas pixel range.
3. **Emission**:
   - Fill: at most one line per covered device pixel, spanning `[lowerMin, upperMax]`
     clipped to the canvas interval range. Empty pixel columns/rows between nodes are
     linearly interpolated from the previous node's exit boundary to the next node's
     entry boundary. The pen is `brush().color()` with width `1 / dpr`, solid, flat cap,
     and antialiasing is temporarily disabled inside a saved painter state.
   - Border: per-bucket boundary envelopes (`[lowerMin, lowerMax]`, `[upperMin, upperMax]`)
     plus lower/upper connectors between consecutive nodes, clipped in device space
     with Liang-Barsky to `canvasRect` expanded by `QwtPainter::effectivePenWidth(pen)`.
     The current pen width, color, style and antialiasing state are kept. For a
     flat-capped pen wider than one pixel the local copy uses square caps so adjacent
     segments overlap at joints (the caller's `QPen` object is not modified); wide
     flat-cap joins otherwise show small corner notches.

Device positions are rounded in device pixels (`qwtSafeRound`); the fractional-DPR
conversion back to logical coordinates is done by `(device - offset) / scale` rather
than by multiplying with an inverted matrix, because the latter can shift a
1-device-pixel line into the neighbouring pixel column at DPR 1.5.

Axis inversions are handled entirely in device space: the traversal direction is read
from the first/last mapped device value, and the two transformed interval endpoints of
each sample are normalized with `min/max`. This avoids the upstream inverting-branch
bug (`m_inverting ? append(value, max, min) : append(value, max, min)`).

### Output bound

Let `P = ceil(valueEndDevice) - floor(valueBeginDevice)` be the number of device pixels
covered by the canvas along the value axis.

- Fill: at most `P` lines (one per covered pixel, including interpolated gaps; the
  documented relaxed bound is `P + 1`).
- Border: at most `2P` envelope lines and `2(P + 1)` connectors, i.e. `4P + 2`.
- Total: at most `5P + 2 <= 5(P + 1)` lines, independent of the sample count.

The same bound is documented on `QwtPlotIntervalCurve::TubeAsLines` and above the
renderer implementation. With the benchmark canvas (`P = 800`) the observed counts
are 800 fill lines and 3200 border lines (total 4000; strict bound 4002, relaxed
`5 * (P + 1) = 4005`).

## 2. Fallback matrix

Every failed precondition returns before any paint call, and `drawTube()` then runs
the untouched polygon path for the whole series.

| Condition | Result | Tests |
|---|---|---|
| `TubeAsLines` off (default) | existing polygon path, byte-for-byte identical | baseline hash regression, `testDefaultPathProperties`, all fallback tests |
| `QwtPainter::roundingAlignment(painter)` false (global flag off) | fallback | `testFallbackEnginesAndTransforms` |
| SVG / PDF paint engine, `QPaintEngine::User`-style engine | fallback | `testFallbackEnginesAndTransforms` (`RecordingDevice` with type SVG/PDF) |
| world rotation, uniform/non-uniform world scaling | fallback | `testFallbackMatrix`, `testFallbackEnginesAndTransforms` |
| view/window scaling (uniform or non-uniform) | fallback | `testFallbackEnginesAndTransforms` |
| `deviceTransform()` not a uniform positive scale + translation, or scale != device pixel ratio | fallback | implementation guard; non-uniform/translated cases covered |
| brush is not `Qt::SolidPattern`/`Qt::NoBrush` (gradient, texture, pattern) | fallback | `testFallbackMatrix` |
| brush is `Qt::NoBrush` | line renderer, border only | `testNoPenNoBrushCombinations` |
| pen is `Qt::NoPen` | line renderer, fill only | `testNoPenNoBrushCombinations` |
| both pen and brush are `Qt::NoPen`/`Qt::NoBrush` | no output, no fallback needed | `testNoPenNoBrushCombinations` |
| empty data, single sample, single-sample `from..to` | fallback | `testFallbackMatrix`, `testFromToSubset` |
| NaN/Inf in value or interval min/max, mapped overflow | fallback | `testFallbackMatrix`, `testFromToSubset` |
| non-monotonic raw value coordinates, mapped direction reversal | fallback | `testFallbackMatrix`, `testFromToSubset` |
| huge finite mapped coordinates (> 1e12, or canvas > 1e7), > 4M value pixels | fallback | `testFallbackMatrix`, `testOffscreenClipping` |
| valid: >=2 finite monotonic samples, solid/NoBrush brush, device pixel aligned | line renderer | all active tests below |

## 3. Default path byte regression

The default polygon path was captured **before** editing
`qwt_plot_intervalcurve.h/.cpp` at baseline `87d816b`, then re-rendered with the final
library. The harness renders identical scenes with `TubeAsLines` disabled
(`--dump-default <dir>` of the test executable). For each 320x240
`ARGB32_Premultiplied` scene (white background, canvas rect `(8,8,304,224)`, fixed
pens/brushes) it saves a PNG and hashes:

- pixel SHA-256: SHA-256 over the converted `ARGB32` scanlines;
- PNG SHA-256: SHA-256 of the saved file bytes.

The 22 scene hashes are **identical before and after the change** (both pixel and PNG
hash for every scene). `full_plot_color_cycle` renders a complete `QwtPlot` through
`QwtPlotRenderer` (520x400) and is also identical.

Reproduce:

```powershell
$env:PATH = "C:\Qt\6.7.3\msvc2019_64\bin;$PWD\build\bin\Release;$env:PATH"
$env:QT_QPA_PLATFORM = "offscreen"
.\build\bin\Release\interval_curve_tube_test.exe --dump-default build\baseline_final
# compare hashes against the table below
```

The baseline PNGs are not committed (they would be cross-platform sensitive); the
hashes below are evidence for this toolchain. The unit tests also assert, for every
fallback case, that the attribute-on output is byte-identical to the attribute-off
output at runtime, independent of platform.

| Scene | Pixel SHA-256 | PNG SHA-256 |
|---|---|---|
| `vertical_ascending` | `66e63967808bd8a01cd2079830db2717df2872f76b846d1f5e3232eab39235ff` | `4051e98b89e2ff82e016a69fcd734356ce2ca1994478094fcd7b07c697d89e3d` |
| `vertical_descending` | `24d6fe718beca73bf6c323d3af51601e8742052fd3c8a3e42b373c8306de92c7` | `e20a792faaa4abcb87d846b30acc004e7f78e89eb776b48391cd0d4168b2b2ee` |
| `horizontal_ascending` | `2065fabfda35eced8663f74864b4344ab3774fb41db22cbadd8d8525aebbaab4` | `a921918e621db0e3ff64398e845152780800080846f569a9a40092d877a19737` |
| `horizontal_descending` | `5837afd643c8141c5250afb0d852a4dacd4a7a151b00c31fa1435a8e2184412d` | `0db4461ad127cb2140320d392b0b3b14aaefe57d8cfaea6658cbf60aba8b9edc` |
| `vertical_value_axis_reversed` | `117847218a30fb515ae1eaf86a191b7c730bd8e85c2835dd14b9479b8d28e1ee` | `8faf236053ab4e27092817cf5465ee4d8a7508d6932d3828fe3b8d83f014f14d` |
| `vertical_interval_axis_reversed` | `6e7ad4475b7d443c11bc86b149d4943d71d63cf19f149651f7395c621959ba26` | `3fffe704990d703eee27b1f0eed39f54bafa2a818b568169822df06a3c22cb65` |
| `horizontal_axes_reversed` | `f51bc0b1361e67c255e915b3063cf619dfe7962e2d9ffcdef862f704895c5d9a` | `550e5b0aa902405b66c6d15a12f5dcee9c7506c6221b3f0c940e4fd846f388c0` |
| `dense_same_pixel` | `fa60ec4ae83d17b836c22c76e6b4ae64fdfd414ea62453ea3bba22ee46c00488` | `6a10c2520244a8b34edac6f76960b40c1daf97d2a6cb67b71b5524c1139ec1f8` |
| `nan_bridging` | `8f677d8b705fff7dc9bd03571f91c27c6643105fe978f93387a64637bfa0ad62` | `c9482f61d53a450b81e61308161535caed6fdf3682c45eebe575d8454ab9ca1d` |
| `empty` | `a682fa570213181c0f6fd50f7da5ef6f263c855222c8f7441f19227d925383a3` | `2317f1449ab1b549558eb700261c1f9936d69cfd6c0c6b0f118d66cfbfb5f246` |
| `single_sample` | `a682fa570213181c0f6fd50f7da5ef6f263c855222c8f7441f19227d925383a3` | `2317f1449ab1b549558eb700261c1f9936d69cfd6c0c6b0f118d66cfbfb5f246` |
| `gradient_brush` | `82ba102f8477553b3d4a469794deaf17b07f8595a2bdc49da933c51b7747fc72` | `0b3a83f1f7c92b4c4310bf1dac5c5371be3dd7229edcadf4739aa37f4e3f6c20` |
| `texture_brush` | `e8b926bd961b57134c3a49d2b2a2f7e010818ecf65e620bbd8066f2ac1359d4d` | `2a3d44da59bc27d781b8d7ec979e631bbdd0d8d3934612ccf496f5278c654a8e` |
| `thick_pen_translucent` | `bb3d47e40deefc23cea48d39c57284e4ae56243799a955877fff77dea25ba8b9` | `c5575c7e45ee5927b79565184da3138e040612783f48a600aab953955115b75b` |
| `clip_polygons_off_offscreen` | `12bd60964684c340ec10a7745c2ad8708ca5e1c8f1391c54ac452a076dac0c61` | `5d1e99d9abfce3443cae93d3db79ec882824660d15e2ccedeee3874d675d3ecb` |
| `offscreen_partial` | `64f36752fab2c74969062617c192523c4818350061d7133cfb388f4b6625525f` | `a9c403b3e816cdc3956f3d67c42c0efc068f4fb071e1038c8a600cf84817c922` |
| `antialiased` | `0a8b22532549f5d00ccfe6783dda65c67e858ded8ad62415b09c574b0f145835` | `4c5dcee1964024490e71ae7d4742acbf68616a18b938a8bc595b39f23fa4d867` |
| `no_pen` | `057dee1fa36884ea41a8af46bea613a19dcc30179899f37d713ec3c3cbdf2179` | `fb0c5e19ea7c681175a39e3e95c1d7638bbe2e75768d1c358c6f6087a763c8b3` |
| `no_brush` | `3833b5f49f8626005b92a9a4f92d169d6fd95e72e7e5c013d74b0b9692a013e0` | `58902466be9ef88016228773d0f99311fbf31f18396f708e4425177e272b1a4f` |
| `no_pen_no_brush` | `a682fa570213181c0f6fd50f7da5ef6f263c855222c8f7441f19227d925383a3` | `2317f1449ab1b549558eb700261c1f9936d69cfd6c0c6b0f118d66cfbfb5f246` |
| `subset_from_to` | `cc7b659161dc26d3a87664c19b208dc1468fce2c055d2834e4817a6f74a40463` | `234b78e0bb55e7e29cc50384c2e6ac64aa58dbc7925eb79291193621df25c900` |
| `full_plot_color_cycle` | `ee1e9d713ce912e9a0c37b816bb1ad4e66f3391efbdb365486f7ce22cfe56d5b` | `c56c2429104d154221d7acfb125669e550d610aa12368bbbffd878af6aec0787` |

## 4. Test commands and results

Build and test (`worktree` root):

```powershell
cmake -S . -B build -G "Visual Studio 16 2019" -A x64 `
      -DCMAKE_PREFIX_PATH="C:/Qt/6.7.3/msvc2019_64" `
      -DQWT_CONFIG_BUILD_EXAMPLE=OFF -DQWT_CONFIG_BUILD_PLAYGROUND=OFF `
      -DQWT_CONFIG_BUILD_STATIC_EXAMPLE=OFF -DQWT_CONFIG_BUILD_TESTS=ON
cmake --build build --config Release --target interval_curve_tube_test -- /m
$env:PATH = "C:\Qt\6.7.3\msvc2019_64\bin;$PWD\build\bin\Release;$env:PATH"
$env:QT_QPA_PLATFORM = "offscreen"
.\build\bin\Release\interval_curve_tube_test.exe
```

Result: **22 passed, 0 failed, 0 skipped**.

Slots covered:

- `testPaintAttributeBitAndDefaults` — `0x10`, independent bits, opt-in default off.
- `testDefaultPathProperties` — attribute off still emits fill polygon (2N points) and two
  N-point border polylines (3 polygon calls, 4N vertices), zero direct lines.
- `testFallbackMatrix` — empty, single sample, NaN/Inf value or interval, non-monotonic
  (both directions and plateau break), gradient/texture/pattern brush, no pen + no
  brush, rotated/non-uniformly/uniformly scaled painter, huge finite coordinates,
  mapped overflow, single-sample subset, non-monotonic subset, NaN inside subset.
  Each case compares attribute-on and attribute-off images byte-for-byte and checks
  identical draw calls.
- `testFallbackEnginesAndTransforms` — SVG and PDF engines, global
  `roundingAlignment(false)`, non-uniform and uniform view/window scaling.
- `testVerticalAscendingDescending`, `testHorizontalAscendingDescending` — fill count,
  fill pixel positions, border presence, image checks against the default rendering.
- `testReversedAxes` — reversed value axis, reversed interval axis and both, for
  vertical and horizontal, ascending and descending.
- `testDenseSamePixelEnvelope` — 2000 samples in one device column: exactly one fill
  line spanning the full envelope, two vertical border envelopes, no leaked pixels.
- `testDevicePixelBucketing` — DPR 1 / 1.5 / 2: 61 / 91 / 121 fill lines for a span of
  60 logical pixels, one line at every device pixel, uniform single-alpha blending.
- `testOffsetCanvasWithDpr` — canvas offset `(8,8,304,224)` at DPR 1.5/2.
- `testTranslatedDeviceTransform` — device transform with translation `(10,5)`, clipped
  bounds and 289 fill lines.
- `testAlphaAndColorPreservation` — alpha 128 fill is blended exactly once per pixel,
  no stripes; color-cycle pen/brush and alpha preserved, alpha fill line width
  `1/dpr` and no antialiasing.
- `testNoPenNoBrushCombinations` — fill only, border only, and no output.
- `testOffscreenClipping` — entirely off-canvas (four sides, horizontal/vertical,
  huge) produces zero lines and a blank image; partial/spanning data is clipped,
  gaps interpolated, `ClipPolygons` on/off produce identical images; huge anchors at
  ±1e6 stay inside bounds.
- `testThickPenAndClipPolygons` — pen width 8, translucent fill, effective-pen-width
  clip margin (border reaches exactly -8 px and no further), ClipPolygons on/off.
- `testFromToSubset` — finite monotonic subset excluding NaN/Inf outside works; two
  samples work; one sample / non-finite inside subset fall back.
- `testConstantValue` — constant value produces one fill line and two border envelopes;
  constant off-canvas produces nothing.
- `testAntialiasedBorder` — item antialiasing on: fill stays crisp (exact single alpha
  blend), border remains antialiased, line count/bounds hold.
- `testFullPlotWithColorCycle` — full `QwtPlot` + `QwtPlotRenderer` render with color
  cycle; images differ from default and contain content.
- `testLineCountBoundStress` — 144 combinations: dense spanning, dense same-pixel,
  sparse, jump across canvas, constant, descending; both orientations; DPR 1/1.5/2;
  all four axis reversal combinations; alternating ClipPolygons and pen width 1/5.
  All pass line bounds and the line-count upper bound.

Related existing tests (also run through CTest):

```powershell
ctest --test-dir build -C Release -R "^(interval_curve_tube_test|color_cycle_test|nan_curve_test)$" --output-on-failure
# 3/3 passed: color_cycle_test (18 passed), interval_curve_tube_test (22 passed),
#             nan_curve_test (16 passed)
```

## 5. Benchmark

Scenario: vertical interval curve, 800x600 canvas (`P = 800`), `QImage`
`ARGB32_Premultiplied` DPR 1, `ClipPolygons` on, antialiasing off, pen
`QColor(0,40,150)` width 1, brush `QColor(235,130,110,128)`, deterministic monotonic
samples over `[0,10]` with a noisy interval envelope (1M samples => ~1250 samples per
device pixel). Timing per frame includes `image.fill(Qt::white)`, `QPainter` setup,
clip and `drawSeries()`; after one warm-up, frames run until at least 5 frames and
400 ms (max 100 frames), and the median is reported. Three independent runs were
measured; the table shows the median of the three run medians and the range of run
medians. Line/polygon counts come from the recording Raster device.

| Samples | Path | Run medians (ms) | Median ms | Min ms (best run) | Fill lines | Border lines | Total lines | Polygon calls | Polygon vertices | P |
|---:|---|---|---:|---:|---:|---:|---:|---:|---:|---:|
| 10,000 | default polygon | 7.434 / 7.230 / 8.059 | **7.434** | 6.852 | 0 | 0 | 0 | 3 | 40,000 | 800 |
| 10,000 | `TubeAsLines` | 1.118 / 1.079 / 1.179 | **1.118** | 0.914 | 800 | 3,200 | 4,000 | 0 | 0 | 800 |
| 100,000 | default polygon | 84.797 / 74.966 / 88.002 | **84.797** | 73.002 | 0 | 0 | 0 | 3 | 400,000 | 800 |
| 100,000 | `TubeAsLines` | 4.904 / 4.670 / 5.233 | **4.904** | 4.059 | 800 | 3,200 | 4,000 | 0 | 0 | 800 |
| 1,000,000 | default polygon | 1023.126 / 1013.087 / 1849.206 | **1023.126** | 987.221 | 0 | 0 | 0 | 3 | 4,000,000 | 800 |
| 1,000,000 | `TubeAsLines` | 44.791 / 42.687 / 82.681 | **44.791** | 40.399 | 800 | 3,200 | 4,000 | 0 | 0 | 800 |

Speedups (median of run medians): **6.6x** at 10k, **17.3x** at 100k, **22.8x** at 1M.
The default path creates 4N polygon vertices; `TubeAsLines` output is constant at
4,000 lines for `P = 800` (fill <= 800, border <= 4*800+2 = 3202, total <= 4002 <=
5*(800+1) = 4005). Run 3 had visible background load (1M default 1849 ms); the first
two runs agree within ~10%. The line renderer still performs an O(n) validation and
aggregation pass, so its cost grows linearly with sample count while its drawing work
grows only with canvas pixels.

Reproduce:

```powershell
.\build\bin\Release\interval_curve_tube_test.exe --benchmark
```

## 6. Known visual differences and risks

- **Pixel rounding / DPR**: the default path rounds logical coordinates to integer
  logical pixels when `roundingAlignment` is true. `TubeAsLines` rounds to device
  pixels and uses the full device resolution at DPR > 1, so interval boundaries and
  fill edges can differ by up to about one logical pixel (or one device pixel at
  DPR 1.5/2), and the fill may cover one extra device pixel column at sample
  endpoints. The comparison tests allow this at edges while checking no missing fill
  blocks, no out-of-bounds pixels, preserved colors and border continuity.
- **Semi-transparent fills**: dense or overlapping samples are coalesced into one
  line per device pixel; a fill pixel is never blended twice. This avoids stripes,
  but the result can be lighter than a self-overlapping polygon, and dense buckets
  use the min/max envelope, which can fill more than an even-odd polygon would.
- **Border joins**: border envelopes and connectors are emitted as separate line
  segments. For flat-capped pens wider than one pixel the local pen uses square caps
  so joints stay closed; corners/ends can still differ from the default bevel/miter
  polyline. Non-solid border pens restart their dash pattern per segment. The
  caller's pen object is never modified.
- **Fill antialiasing**: fill lines always use antialiasing off (as in upstream
  TubeAsLines), even when the item has `RenderAntialiased`; border drawing keeps the
  item's antialiasing setting.
- **Degenerate data**: constant value data collapses to one fill column and vertical
  border envelopes; an all-identical value/interval produces a 1px fill column
  whereas the zero-width default polygon may fill nothing. Invalid intervals
  (`min > max`) are normalized after transformation per the spec.
- **Fallback is all-or-nothing**: data with NaNs, non-monotonic values or non-solid
  brushes still uses the full polygon path, including existing NaN bridging; the
  line renderer never draws a partial series.
- **O(n) validation remains**: drawing is O(P), but validation/aggregation is O(n)
  (1M samples measured at 40-83 ms including rendering). Memory is O(P) buckets/nodes.
  Canvases larger than 2^22 value pixels, coordinates beyond ±1e12, and pen widths
  beyond 1e7 fall back defensively.
- **Device alignment guard**: the device transform scale must match the paint
  device's pixel ratio (`qFuzzyCompare`), and must be a uniform positive
  scale + translation. Unusual devices or uniform view/window scaling fall back to
  the polygon path.
- **API / ABI**: only a new enum value (`0x10`) and an implementation branch were
  added; no existing symbols or default behavior changed. `src-amalgamate/` is not
  regenerated in this task (explicitly out of scope; integration must regenerate it
  and update changelogs).
- **Benchmarks** are single-machine measurements with a QImage target; absolute
  timings vary with machine load and Qt version. Line counts and the upper bound are
  deterministic.
