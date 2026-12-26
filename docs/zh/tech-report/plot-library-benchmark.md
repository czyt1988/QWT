# Qt 绘图库渲染性能对比：Qwt、QCustomPlot、Qt Charts 与 QIm 的端到端实测（已迁移）

> **已迁移 —— 本报告现由独立基准仓库维护。** 这篇横向对比报告及其基准程序（`chartbench`）、降采样基准（`renderbench`）、插图、原始数据与分析脚本均改为在 [czyt1988/qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark) 维护。Qwt 不再托管或构建基准程序。本页保留原 URL，作为迁移说明与内容摘要；完整报告（含测量协议、全部 17 张图与 15 张表、阴性结果与参考文献）见新仓库。

## 完整报告与配套材料

| 资源 | 位置 |
|---|---|
| 仓库说明 | [README.md](https://github.com/czyt1988/qt-plot-benchmark/blob/main/README.md) · [README-CN.md（中文）](https://github.com/czyt1988/qt-plot-benchmark/blob/main/README-CN.md) |
| 完整报告 | [英文](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/tech-report/plot-library-benchmark.md) · [中文](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/zh/tech-report/plot-library-benchmark.md) |
| 测量基准程序 | [`chartbench/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/chartbench) —— [README](https://github.com/czyt1988/qt-plot-benchmark/blob/main/chartbench/README.md)、[驱动脚本 `run-bench.sh`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/chartbench/run-bench.sh) |
| 降采样基准程序 | [`renderbench/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench) —— [README](https://github.com/czyt1988/qt-plot-benchmark/blob/main/renderbench/README.md) |
| 原始数据与插图 | [`docs/assets/bench/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/docs/assets/bench)、[`docs/assets/bench/data/`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/docs/assets/bench/data) |
| 分析与出图 | [`chartbench_experiment.py`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/assets/bench/chartbench_experiment.py)、[`chartbench_fidelity.py`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/docs/assets/bench/chartbench_fidelity.py) |
| 迁移记录 | [`MIGRATION.md`](https://github.com/czyt1988/qt-plot-benchmark/blob/main/MIGRATION.md) |

完整报告还包含成本模型、四个库渲染管线的源码级分析、测量协议、全部 17 张图与 15 张表、三种工况的讨论、实用选型表、效度威胁与阴性结果，以及参考文献。

**数据来源说明。** 下文总结的是原报告的归档测量：Qwt 7.5.0 与 Qt 6.7.3（硬件与构建配置见完整报告 3.7 节）。独立仓库当前的基准程序固定使用 Qwt 7.7.1 合并版，并在每次运行时于 `metadata_*.json` 记录实际版本；报告中的图、表、数字与结论仍属于 Qwt 7.5.0 的归档运行。路径映射以及布局、构建方面的调整见 [MIGRATION.md](https://github.com/czyt1988/qt-plot-benchmark/blob/main/MIGRATION.md)。

## 摘要

> **摘要** —— "哪个 Qt 绘图库最快"这类问题通常以单次扫描作答：横轴为点数，纵轴为帧时间，两三条曲线，得出一个排名。单次扫描只覆盖一种配置，并把四个相互独立的成本项合并成一个数字。测量覆盖 Qt 开发者实际会在四者之间权衡的库：Qwt 7.5、QCustomPlot 2.1.0、Qt Charts 6.7、QIm 0.0.3（ImPlot），共八个维度：点数、曲线数、画布尺寸、数据交接与重绘的拆分、内置降采样的代价与逐像素保真度、帧时间分布、每采样内存与启动开销，并对同时提供栅格与 OpenGL 后端的两个库做后端对比。全部测量由同一套基准程序（[`chartbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/chartbench)）驱动，每个库独占一个进程，走完全相同的协议。协议本身会影响结果：`QOpenGLWidget` 会把普通 `repaint()` 推迟到 Qt 的合成阶段，若按朴素方式计时，一条 10 万点曲线会被报成 0.004 ms；同步驱动 GL 入口的做法见 3.2 节，无法用该方式测量的库也一并记录。17 张图与 15 张表显示四个库分处三种工况；降采样策略的选择比选择库、后端或画布的收益高两个数量级。

摘要与以下核心结论均取自原报告，仅将基准程序的位置更新为新仓库。

## 原报告核心结论

- 排序在 1 000 点到 5 000 000 点之间反转两次。1 000 点时 Qt Charts 的一帧为 0.528 ms，Qwt 为 2.025 ms（3.8 倍）；5 000 000 点时 Qwt 需要 515.6 ms，QCustomPlot 需要 985.5 ms（1.9 倍），Qt Charts 需要 779.0 ms（1.5 倍）。四个库在 100 000 点时都仍在 60 Hz 预算之内，到 250 000 点时全部超出预算；每采样的边际成本在库与库之间最多相差 2.8 倍。
- 降采样是唯一具有两个数量级收益的选项。100 万点时 QIm 的 `Auto`（MinMaxLTTB）一帧仅需 1.277 ms，比其自身不降采样时快 62 倍，比没有降采样可用的 Qt Charts（161.8 ms）快 127 倍。Qwt 的 `FilterPointsMinMaxLTTB` 为 5.200 ms（自身基线的 19.8 倍），QCustomPlot 的自适应采样为 6.163 ms（30.9 倍）。
- 保真度指标把算法分成两族，且最快的策略并非保真度最低的一类。Qwt 的 MinMaxLTTB 改动 5.56% 的像素，着墨比 0.821；`FilterPointsAggressive` 只保留 0.394 的曲线着墨，QCustomPlot 的自适应采样保留 0.915。Qwt 的经典过滤器 `FilterPoints` 与"完全不降采样"逐像素完全相同（改动 0.00%），代价是帧时间略高于不降采样。
- 数据 API 的成本高于渲染器。10 万点窗口下，四个库绘制一帧花费 8.1–14.6 ms（相差 1.8 倍），交接数据却花费 230 µs 到 141.7 ms（相差 616 倍）。独立探针给出了 Qt Charts 交接成本的构成：0.73 ms 用于构造其 API 要求的 `QList<QPointF>`，48.65 ms 花在 `QXYSeries::replace()` 内部，25.55 ms 花在两次 `QValueAxis::setRange()`；同一个 `replace()` 在图表不在活动视图中时只需 1.88 ms，便宜 26 倍。
- OpenGL 并不是折线图的通用性能策略，两个 GL 实现的收益交叉点相差一个数量级。Qwt 的 GL 画布在 1 000 点时快 1.22 倍，到 500 万点时反而慢 1.50 倍；QCustomPlot 的 GL 绘制缓冲在 1 000 点时每帧多付 16.1 ms，在 10 万到 25 万点之间反超自身的栅格路径，500 万点时领先 1.66 倍。
- 在数据量占主导的规模下，每采样内存在库间相差 20 倍以上：100 万点时 QCustomPlot 为 16.6 B/采样、Qwt 为 20.9 B，Qt Charts 为 337.8 B、QIm 为 427.9 B。100 万点拆成 100 条曲线时，Qt Charts 需要 272.9 MB，QCustomPlot 只需 21.4 MB。
- 帧时间稳定性是独立于帧时间中位数的一项指标。QIm 的中位数最低（10 万点静态数据 7.77 ms），尾部离散度却最大（p99/p50 = 2.2×，max/p50 = 2.4×）；Qwt 的中位数慢 5%（8.14 ms），离散度最小（最差一帧仅为中位数的 1.27 倍）。
- 在同步帧协议下，Qt Charts 的 `setUseOpenGL(true)` 序列从未进入帧缓冲，实测曲线着墨覆盖率为 0.0009，而栅格路径为 0.0586；该后端因此被排除，而不是给出一个估计值。

## Qwt 中的现状

Qwt 不再包含基准程序、这篇对比报告、插图、原始数据或分析脚本。构建、运行与复现说明见新仓库的 [README-CN.md](https://github.com/czyt1988/qt-plot-benchmark/blob/main/README-CN.md)，完整报告及全部配套材料见上方链接。基准程序不属于 Qwt 的构建内容。
