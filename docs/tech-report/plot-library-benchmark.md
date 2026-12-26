# The Rendering Performance of Qt Plotting Libraries: A Four-Way Measurement of Qwt, QCustomPlot, Qt Charts and QIm (Moved)

> **Moved — this report now lives in the standalone benchmark repository.** The comparison report, its harness (`chartbench`), the downsampling benchmark (`renderbench`), figures, raw data and analysis scripts are maintained in [czyt1988/qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark). Qwt no longer hosts or builds the benchmark. This page remains at its original URL as a migration notice and summary; the complete report, with its methodology, all 17 figures and 15 tables, negative results and references, is in the new repository.

## Full report and benchmark material

| Resource | Where |
|---|---|
| Repository README | [README.md](https://github.com/czyt1988/qt-plot-benchmark/blob/main/README.md) · [README-CN.md (中文)](https://github.com/czyt1988/qt-plot-benchmark/blob/main/README-CN.md) |
| Full report | [English](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/tech-report/plot-library-benchmark.md) · [中文](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/zh/tech-report/plot-library-benchmark.md) |
| Measurement harness | [`chartbench/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/chartbench) — [README](https://github.com/czyt1988/qt-plot-benchmark/blob/main/chartbench/README.md), [driver `run-bench.sh`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/chartbench/run-bench.sh) |
| Downsampling harness | [`renderbench/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench) — [README](https://github.com/czyt1988/qt-plot-benchmark/blob/main/renderbench/README.md) |
| Raw data and figures | [`docs/assets/bench/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/docs/assets/bench), [`docs/assets/bench/data/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/docs/assets/bench/data) |
| Analysis and figures | [`chartbench_experiment.py`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/assets/bench/chartbench_experiment.py), [`chartbench_fidelity.py`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/assets/bench/chartbench_fidelity.py) |
| Migration provenance | [`MIGRATION.md`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/MIGRATION.md) |

The full report contains the cost model, the source-level analysis of the four rendering pipelines, the measurement protocol, all 17 figures and 15 tables, the three-regime discussion, the practical decision table, threats to validity and negative results, and the references.

**Provenance.** The measurements summarised below are the archived ones from the original report: Qwt 7.5.0 and Qt 6.7.3 (hardware and build details in Section 3.7 of the full report). The standalone harness currently pins the Qwt 7.7.1 amalgamation and records the versions of each run in `metadata_*.json`; the report's figures, tables, numbers and conclusions remain those of the archived Qwt 7.5.0 run. See [MIGRATION.md](https://github.com/czyt1988/qt-plot-benchmark/blob/main/MIGRATION.md) for the path mapping and the changes made to the layout and build.

## Summary

> **Abstract** — "Which Qt plotting library is fastest" is normally answered with a single sweep: frame time against point count, two or three libraries, one line each. That measurement answers one configuration and silently merges four different cost centres into one number. The measurement covers Qwt 7.5, QCustomPlot 2.1.0, Qt Charts 6.7 and QIm 0.0.3 (ImPlot) along eight dimensions: sample count, series count, canvas size, data handover versus repaint, built-in point reduction (cost *and* pixel fidelity), frame-time distribution, memory per sample and startup cost, plus a raster/OpenGL backend comparison for the two libraries that offer both. One harness ([`chartbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/chartbench)) runs every library through an identical protocol, each library in its own process. The protocol changes the result: `QOpenGLWidget` defers a plain `repaint()` to Qt's composition step, so the naive way to time a GL library reports 0.004 ms for a 100 000-sample curve; the harness drives the GL entry points synchronously instead, and reports the one library that could not be measured that way. The 17 figures and 15 tables show the four libraries in three regimes, and the choice of point reduction is worth two orders of magnitude more than the choice of library, backend or canvas.

The abstract and the key results below are reproduced from the original report; only the harness location has been updated.

## Original key results

- The ranking inverts twice between 1 000 and 5 000 000 samples. At 1 000 samples Qt Charts draws a frame in 0.528 ms against Qwt's 2.025 ms (3.8×); at 5 000 000 samples Qwt needs 515.6 ms against QCustomPlot's 985.5 ms (1.9×) and Qt Charts' 779.0 ms (1.5×). Every library is still inside the 60 Hz budget at 100 000 samples and every one of them has left it by 250 000, and the marginal cost of a sample differs by up to 2.8× between libraries.
- Point reduction is the only lever with two orders of magnitude in it. At one million samples QIm's `Auto` (MinMaxLTTB) draws the frame in 1.277 ms, 62× faster than its own unreduced path and 127× faster than Qt Charts, which has no reduction to offer (161.8 ms). Qwt's `FilterPointsMinMaxLTTB` reaches 5.200 ms (19.8× its own baseline) and QCustomPlot's adaptive sampling 6.163 ms (30.9×).
- Fidelity separates the algorithms into two families, and the fastest are not the least faithful. Qwt's MinMaxLTTB changes 5.56 % of pixels with an ink ratio of 0.821, while `FilterPointsAggressive` retains only 0.394 of the curve's ink and QCustomPlot's adaptive sampling 0.915; Qwt's classic `FilterPoints` filter is *pixel-identical* to no reduction at all (0.00 % changed) while also being slightly slower.
- The data API costs more than the renderer. At a 100 000-sample window the libraries spend 8.1–14.6 ms drawing (1.8× spread) but 230 $\mu$s to 141.7 ms handing the data over (616× spread). A standalone probe shows where Qt Charts' handover goes: 0.73 ms building the `QList<QPointF>` its API requires, 48.65 ms inside `QXYSeries::replace()` and 25.55 ms in two `QValueAxis::setRange()` calls; `replace()` is 26× cheaper when the chart is not in a live view.
- OpenGL is not a strategy for line charts, and the two GL implementations differ by an order of magnitude in when they pay off. Qwt's GL canvas is 1.22× *faster* at 1 000 samples and 1.50× *slower* at five million; QCustomPlot's GL paint buffer costs 16.1 ms per frame at 1 000 samples and overtakes its own raster path between 100 000 and 250 000 samples, reaching 1.66× at five million.
- Memory per sample differs by more than 20× between libraries once the data dominates: 16.6 B/sample for QCustomPlot and 20.9 B for Qwt at a million samples, against 337.8 B for Qt Charts and 427.9 B for QIm. For one million points in 100 series, Qt Charts needs 272.9 MB where QCustomPlot needs 21.4 MB.
- Frame-time stability is a separate axis from speed. QIm has the best median of the four (7.77 ms at 100 000 static samples) and the worst relative tail (p99/p50 of 2.2×, max/p50 of 2.4×); Qwt is 5 % slower at the median (8.14 ms) with by far the tightest spread (1.27× to its own worst frame).
- Qt Charts' `setUseOpenGL(true)` series never reach the framebuffer in a synchronous frame protocol (measured curve-ink coverage 0.0009 against 0.0586 for the raster path), so that backend is excluded rather than estimated.

## Status in Qwt

Qwt no longer contains the benchmark programs, this comparison report, its figures, raw data or analysis scripts. Build, run and reproduction instructions are in the new repository's [README.md](https://github.com/czyt1988/qt-plot-benchmark/blob/main/README.md); the full report and all supporting material are linked above. The benchmark programs are not part of the Qwt build.
