# QwtPainter::drawPolyline() raster splitting benchmark

Informational benchmark for Q63-03. The test prints the numbers via `qInfo()`
and **does not assert timing thresholds**; the timings depend on the machine,
the Qt version and the current system load.

## Setup

- Test: `polyline_splitting_test`, function `benchmarkLongPolylines()`
- Command:

  ```powershell
  $env:PATH = "C:\Qt\6.7.3\msvc2019_64\bin;<worktree>\build\bin\Release;$env:PATH"
  .\build\bin\Release\polyline_splitting_test.exe benchmarkLongPolylines
  ```

- Machine: 12th Gen Intel(R) Core(TM) i7-1260P, 32 GB RAM, Windows 11 (x86_64)
- Build: Release, MSVC 2019, Qt 6.7.3 (`msvc2019_64`), shared libraries
- Date: 2027-01-01
- Target: `QImage(1024, 512, Format_ARGB32_Premultiplied)`, filled with white
- Pen: `QColor(0, 0, 255, 128)` (translucent, so overlapping joins are visible)
- Polyline: one dense wave with `N` points across the image width:
  `x = 20 + 984 * t`, `y = 256 + 160 * sin(40 * pi * t) + 30 * sin(400 * pi * t)`
- Each state (split on / off) is measured 3 times with the drawing order
  alternated; the image allocation and fill are outside the timer, while
  `QPainter` construction, `QwtPainter::drawPolyline()` and destruction are
  inside. The table shows the median and minimum of the 3 runs. `A` is the
  full test run, `B` is a separate benchmark-only run.

## Results

| Points | Pen | Hint | Split on median A / B (ms) | Split off median A / B (ms) | on/off A / B | Split on min A / B (ms) | Split off min A / B (ms) |
|-------:|----:|------|---------------------------:|----------------------------:|-------------:|------------------------:|-------------------------:|
| 100,000 | 1 px | AA | 7.92 / 6.78 | 6.50 / 5.78 | 1.22 / 1.17 | 7.53 / 6.76 | 6.27 / 5.69 |
| 100,000 | 1 px | no AA | 4.41 / 4.24 | 3.79 / 4.42 | 1.16 / 0.96 | 4.38 / 4.12 | 3.42 / 3.63 |
| 100,000 | 3 px | no AA | 35.73 / 32.71 | 96.85 / 97.84 | 0.37 / 0.33 | 32.32 / 30.71 | 95.88 / 96.99 |
| 100,000 | 3 px | AA | 42.55 / 39.40 | 396.02 / 387.95 | 0.11 / 0.10 | 39.29 / 38.78 | 387.25 / 380.95 |
| 100,000 | 7 px | no AA | 36.95 / 36.67 | 103.32 / 106.53 | 0.36 / 0.34 | 34.05 / 36.30 | 101.83 / 103.52 |
| 1,000,000 | 1 px | AA | 60.08 / 61.77 | 49.55 / 50.36 | 1.21 / 1.23 | 59.76 / 59.64 | 48.79 / 50.32 |
| 1,000,000 | 1 px | no AA | 33.79 / 34.21 | 24.23 / 26.03 | 1.39 / 1.31 | 31.85 / 31.52 | 23.96 / 25.22 |
| 1,000,000 | 3 px | no AA | 431.45 / 384.83 | 747.59 / 836.24 | 0.58 / 0.46 | 388.45 / 372.26 | 729.78 / 765.43 |

## Observations

- Thick pens benefit clearly from splitting: 3 px AA is about 9-10x faster at
  100k points, 3 px no AA about 2.7-3x faster, 7 px no AA about 2.8-2.9x faster,
  and 1M points with a 3 px no-AA pen is about 1.7-2.2x faster.
- Plain 1 px dense curves do not get faster in this benchmark: seven of the
  eight 1 px measurements have an on/off ratio of 1.16-1.39 (the remaining
  100k no-AA measurement was 0.96, within noise). Splitting 100k/1M points
  produces ~16.7k/166.7k `drawPolyline()` calls instead of one, which costs a
  few ms at 100k and about 10 ms at 1M.
- This is the tradeoff of Q63-03: the property now applies to all raster
  polylines, including 1 px pens, which previously skipped splitting on current
  Qt versions. The behavior is documented in
  `QwtPainter::setPolylineSplitting()` and can be turned off with
  `QwtPainter::setPolylineSplitting(false)`.
- Timings on this shared machine vary between runs, especially for the heavier
  thick-AA and 1M-point cases (earlier measurements of the 1M 3 px no-AA case
  ranged from about 295 ms split on to 849 ms split off). Treat the numbers as
  orders of magnitude, not as a stable performance contract.
