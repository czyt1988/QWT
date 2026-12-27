# 渲染性能与曲线平滑

当曲线只有几千个点时，怎么画都很快；当数据涨到几十万、上百万点，或者要以每秒几十帧的速度滚动刷新时，卡顿、毛刺、拖影就会一个个冒出来。下面的章节按照绘制管线展开：先说明一条曲线从数据到像素经过哪些步骤，再依次介绍降采样、渲染平滑、硬件加速和实时更新的处理方式，最后是数据侧的配合和一份调优清单。

QWT 7 的默认配置已经做了最重要的优化（降采样默认开启），多数应用不需要任何设置；需要进一步调整时，再按下面各节逐步处理。

> 算法原理与实验数据见各节链接的[技术报告](../../../tech-report/index.md)。

## 优化清单（先看结论）

按症状找到对应的处理方式：

| 症状 | 手段 | 章节 |
|------|------|------|
| 大数据量曲线重绘慢、拖动卡 | 确认 `FilterPointsLTTB` 开启（默认已开）；实测后可选 `FilterPointsAdaptive`（画质）或 `FilterPointsPixel`（像素包络） | [第 2 节](#2-降采样驯服百万点曲线) |
| 曲线画出来像一条"噪声带" | 开启渲染平滑 `setSmoothAlgorithm()` | [第 3 节](#3-渲染平滑去掉像素级噪声) |
| 平滑后担心峰被削矮 | 保持默认的特征保护阈值 `setSmoothPreserveThreshold(3.0)` | [第 3 节](#3-渲染平滑去掉像素级噪声) |
| 曲线极多、重绘仍是瓶颈 | 换 OpenGL 画布 `QwtPlotOpenGLCanvas` | [第 4 节](#4-硬件加速opengl-画布) |
| 高频追加数据（示波器类） | `QwtPlotDirectPainter` 增量绘制，避免整图 replot | [第 5 节](#5-实时更新与交互) |
| 平移大场景时拖影/卡顿 | 在实时平移 `QwtPlotPanner` 与缓存平移 `QwtPlotCachePanner` 之间切换 | [第 5 节](#5-实时更新与交互) |
| 想榨干最后一滴性能 | 用原始指针数据源（`setRawSamples`）触发 SIMD 快路径；保证 x 单调 | [第 6 节](#6-数据侧配合) |

## 1. 理解渲染管线

优化的前提是知道时间花在哪里。一条 `QwtPlotCurve` 从数据到像素要经过这样几步：

```mermaid
flowchart LR
    A["采样数据<br/>N 个点"] --> B["可见区间裁剪<br/>二分查找 O(log N)"]
    B --> C["降采样<br/>N 点 → 约 4W 点<br/>(W = 画布像素宽)"]
    C --> D["渲染平滑<br/>低通滤波 + 特征保护"]
    D --> E["多边形裁剪<br/>ClipPolygons"]
    E --> F["QPainter 光栅化<br/>或 OpenGL 画布"]
```

每一步都有自己的职责与开关：

- 可见区间裁剪：画布外的点根本不会参与绘制。前提是数据按 x 单调排列，单调时只需两次二分查找，乱序数据则退化为全量扫描。
- 降采样：把可见的 N 个点压缩到约 4W 个（W 是画布像素列数）。这是大数据量场景收益最大的一步，由 `PaintAttribute` 控制（第 2 节）。
- 渲染平滑：对降采样后的折线做低通滤波，去掉像素级毛刺，由 `setSmoothAlgorithm()` 控制（第 3 节）。
- 多边形裁剪与光栅化：默认走 QPainter 软件光栅化；可整体切换到 OpenGL 画布（第 4 节）。

屏幕只有那么多像素。一块 900 像素宽的画布最多表现 900 列像素，一百万个点里绝大多数落在相同的像素列上，把它们全部交给光栅化器纯属浪费。降采样就是"在画得出来的精度内，只画必要的点"。

## 2. 降采样：驯服百万点曲线

### 默认行为：什么都不用做

QWT 7 的 `QwtPlotCurve` 默认开启 `ClipPolygons | FilterPointsLTTB`。`FilterPointsLTTB` 是真正的 **LTTB（largest-triangle-three-buckets）** 削减，并带有**极值守卫**：可见样本被分成约 `4W` 个等样本数桶（`W` 为画布的设备像素列数），每桶保留与「上一个已选点和下一桶均值」构成最大三角形的样本，首尾样本永远保留，基折线约 `4W` 点。极值守卫还会记录每桶的最小/最大样本：当该极值相对相邻选中点连线竖直偏离超过 1 设备像素时，按原样本顺序把它补回。全局可见极值优先，且每设备像素列最多多补 1 个点，因此输出上限为 `4W + W`（约 `5W`）点。经典 LTTB 可能跳过的窄峰——峰顶圆点还在、折线却断开——不再丢失。

### 几种算法一目了然

| 属性 | 选点方式（简述） | 输出预算 | 适合什么 | 代价 / 注意 |
|---|---|---|---|---|
| **`FilterPointsLTTB`**（默认） | 按索引等分成 `4W` 个桶，每桶保留最大三角形面积样本；**极值守卫**再按与相邻选中点连线的竖直偏差补回该桶的 min/max 样本（偏差须超过 1 设备像素，误差大的优先）。 | 基础 `4W` + 最多 `W` 个补点（宽度正常时 ≤`5W`）。 | 通用曲线、波形、光谱；同时想要形状保真和可预期的帧时间；PDF/SVG 导出。 | 两趟全量扫描；mapper 比带 SIMD 的 MinMax 慢，但整帧有明确上界。 |
| **`FilterPointsAdaptive`** | 按**设备像素列**把连续样本分簇。每列不超过约 2 个样本（`N ≤ 2W`）时全部 1:1 映射；否则簇内保留首样本、与上一保留点设备像素 y 差至少 1 px 的样本、尾样本；平坦簇只留首点；噪声列回退到有序的首/最小/最大/尾四点。 | **没有 W 的固定倍数上界。** 约等于曲线的竖直像素行程；单列最坏可输出约 `4 + span + 1` 个点。 | 过采样平滑曲线：光谱、示波器，每个峰很多点；最贴近原始形状，斜坡保持为斜坡。 | 输出点数（因而帧时间）随数据变化：常见平滑光谱比 LTTB 点更少、更快；但密集多峰/高频数据可能多出很多点（实测 1M 的 50 周期正弦输出 20 倍点数）、慢数倍。 |
| **`FilterPointsMinMaxLTTB`** | 按索引等分成 `2W` 个桶，每桶同时保留 y 最小和 y 最大两个样本（按样本顺序）。数据源能提供原始 `double*` y 数组时使用 SIMD argmin/argmax（AVX2/SSE4.2）。 | 约 `4W` 点（每桶 ≤2）。 | 固定输出预算；**每桶**极值无条件保留；有原始数组时 reducer 最快；需要保留噪声带。 | 窄峰若采样点多于桶容量，可能塌缩成一条竖线、丢失峰肩；形状不如 LTTB/Adaptive 保真。 |
| **`FilterPointsPixel`** | 每个设备像素列一个 bin，保留该列的首、最小 y、最大 y、尾样本，并放在固定亚像素位置。 | 每列最多 4 点（密集曲线通常输出 2 点）。 | 只关心像素级包络：纯噪声、测量带；顶点最少、光栅化最便宜。 | 列包络丢弃样本顺序，平滑斜坡呈 1 px 阶梯；固定 +0.25/+0.75 亚像素位置会让几何偏移，不适合要求精确的 PDF/SVG 导出。 |
| `FilterPoints` / `FilterPointsAggressive`（旧） | 只去重完全重合的像素位置 / 把每列归并成四点 quad；后者已废弃，且只在像素对齐开启时生效。 | 密集数据上几乎等于输入点数。 | 仅为兼容旧代码。 | `FilterPoints` 在密集数据上往往比不降采样还慢；`FilterPointsAggressive` 损失形状，建议迁移到 `FilterPointsAdaptive`。 |

四个现代削减算法都尊重设备像素比（`setDevicePixelRatio()`）；它们的区别在于保留了什么，以及最终交给光栅化器多少顶点。多个属性同时开启时，mapper 的固定优先级为 `FilterPointsAdaptive > FilterPointsPixel > FilterPointsLTTB > FilterPointsMinMaxLTTB > FilterPointsAggressive`，请一次只开一个。

### 性能一览

测试条件：当前开发版、Qt 6.7.3、MSVC Release；离屏 `QwtPlot` 984×802（canvas 935×777），2 px 蓝色抗锯齿折线、点线网格、`QVector<QPointF>` 数据源；每个值为 9–21 帧中位数。表中是**相对当前默认 `FilterPointsLTTB` 的整帧耗时（括号内为本次运行的绝对 ms）**。绝对毫秒受机器和负载影响；请比较同一张表内的相对值，也不要与旧的 Qt 5 表格混比。`chartbench 1M` 行是对比基准程序 [`chartbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/chartbench) 生成的数据集名称，该程序现位于独立仓库 [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark)。

| 数据 | `FilterPointsLTTB`（默认） | `FilterPointsMinMaxLTTB` | `FilterPointsAdaptive` | `FilterPointsPixel` | 无降采样 |
|---|---:|---:|---:|---:|---:|
| 测试数据，DPR=1 | 1.00×（51.4） | 0.96×（49.1） | 1.11×（57.0） | 0.95×（48.7） | 1.23×（63.1） |
| 测试数据，DPR=2 | 1.00×（164.6） | 1.07×（176.9） | **0.85×**（140.4） | 1.12×（184.4） | 0.89×（146.9） |
| 合成光谱 1.23M 点 | 1.00×（93.7） | 0.57×（53.2） | **0.61×**（57.0） | 0.56×（52.6） | 16.3×（1526） |
| chartbench 1M | 1.00×（92.3） | 0.51×（47.4） | **0.54×**（49.9） | 0.51×（46.8） | 23.8×（2201） |
| 50 周期正弦 1M 点 | 1.00×（72.5） | 0.64×（46.7） | **2.37×（171.8）** | 1.19×（86.1） | 20.2×（1463） |

怎么读这些数：

- **时间花在哪里。** 纯映射阶段（`QwtPointMapper::toPolygonF`）对常见平滑数据是 Adaptive 更便宜（不算面积），而 `FilterPointsMinMaxLTTB` 的 SIMD argmin/argmax 是最快的固定预算 mapper（约为默认 LTTB 的 1/2–1/4）。但整帧由光栅化多少顶点主导：1.23M 光谱和 chartbench 上 Adaptive 输出点更少，整帧只有默认 LTTB 的 0.54–0.61×（快 1.6–1.9 倍）；50 周期正弦上 Adaptive 输出 73,391 点（默认 3,656 点），整帧变成 2.37×。**Adaptive 不是恒快也不是恒慢，它的代价跟随信号的竖直像素行程。**
- **这份测试数据。** 带守卫的默认 LTTB 输出 4,570 点（旧 LTTB 3,656），Adaptive 输出 12,631 点。DPR=1 时 Adaptive 的 mapper 更快（0.53 vs 0.85 ms），但整帧是默认的 1.11×；DPR=2 时 Adaptive 反而是 0.85×。两种选择接近，不能想当然认为 Adaptive 只多一点点时间或一定赢。
- **固定预算的替代。** `FilterPointsMinMaxLTTB` 整帧通常比默认 LTTB 快约 1.5–2 倍，且无条件保留每桶极值，代价是窄峰形状。`FilterPointsPixel` 输出最少（本配置 1,828 点），多数数据上最快或接近最快，但画出来是像素列包络，斜坡有阶梯。
- **最坏情况。** 铺满画布高度的白噪声中每条线段都横跨大半画布，所有算法都被光栅化拖到每帧数百毫秒甚至秒级。那时更有用的手段是减少顶点、开启渲染平滑或降低刷新率。

完整表格、纯 mapper 的耗时，以及验证峰顶保留的测试数据扫宽结果（旧 LTTB 丢峰、带守卫版本全部保留），见[技术报告 5.5、5.6、6.4 节](../../tech-report/curve-downsampling.md#64-当前实现的性能对比与选型)。

### 该选哪一种

| 你的情况 | 用哪个 | 为什么 |
|---|---|---|
| 日常科学曲线、波形、光谱；想要安全的默认值和有上界的帧时间 | **`FilterPointsLTTB`**（默认） | 真 LTTB 保形 + 极值守卫；`4W + W` 上限；无需配置。 |
| 过采样平滑光谱或示波器曲线，每个峰很多样本；画质最重要，且能针对自己的数据实测代价 | **`FilterPointsAdaptive`** | 每个设备像素列内按 1 px 有序选点，斜坡保持平滑；常见平滑数据点更少、整帧也比 LTTB 快。但输出不受 W 的固定倍数约束，密集多峰/高频数据可能比 LTTB 慢数倍。 |
| 固定输出预算；必须保证**每桶**极值；要 SIMD 速度，可以接受一点形状损失 | **`FilterPointsMinMaxLTTB`** | 无条件保留每桶极值 + 最快的 SIMD mapper；注意窄峰可能塌缩成竖线。 |
| 只关心像素列包络，或需要最少顶点（纯噪声、测量带） | **`FilterPointsPixel`** | reducer 最便宜、点数最少；接受阶梯斜坡和固定亚像素位置。 |
| 可见点数少于约 4 倍画布宽度，或放大到每列不到约 2 个样本 | **无需降采样** | 削减算法会自动回退普通映射；Adaptive 的密度门控保留全部样本。 |
| 导出几何精确的 PDF/SVG | **`FilterPointsLTTB` 或 `FilterPointsAdaptive`** | 保留真实亚像素样本坐标；`FilterPointsPixel` 的固定亚像素位置会让几何偏移。 |
| 旧代码使用 `FilterPointsAggressive` 或 `FilterPointsPixel` | 迁移到 **`FilterPointsAdaptive`** 或保留默认 LTTB | 两个旧过滤器均已废弃；`FilterPointsAggressive` 只在像素对齐开启时生效，且损失斜坡与窄峰肩部。 |

一句话：**默认用 `FilterPointsLTTB`；数据是过采样平滑光谱、且已实测确认其随数据变化的输出成本可以接受时换 `FilterPointsAdaptive`；固定预算且速度、每桶极值绝对保留优先于形状时用 `FilterPointsMinMaxLTTB`；只有像素包络本身就是目标时才用 `FilterPointsPixel`。**

### 动手：显式控制降采样属性

`ClipPolygons` 与 `FilterPointsLTTB` 默认已开启。要尝试别的削减，先关闭默认，再只开启一个替代项：

```cpp
#include <qwt_plot_curve.h>

QwtPlotCurve* curve = new QwtPlotCurve("sensor-a");
curve->setSamples(xData, yData, 1000000);   // 一百万点
curve->attach(plot);

// 默认已开启，显式写出便于阅读
curve->setPaintAttribute(QwtPlotCurve::ClipPolygons, true);
curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, true);

// 过采样平滑光谱、画质优先（输出点数随数据变化）：
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsAdaptive, true);

// 固定预算 + 每桶极值保证 + SIMD 速度，形状次之：
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsMinMaxLTTB, true);

// 像素列包络 / 最少点数（噪声，不追求精确几何）：
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsPixel, true);
```

多个过滤属性同时开启时由固定优先级 `FilterPointsAdaptive > FilterPointsPixel > FilterPointsLTTB > FilterPointsMinMaxLTTB > FilterPointsAggressive` 裁决；请一次只开一个。

### 亲手验证

- [`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench)（现位于独立仓库 [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark)）是专门的耗时基准：可调点数（1,000–10,000,000）、帧数与波形；覆盖 `FilterPoints`、`FilterPointsAggressive`、`FilterPointsPixel`、`FilterPointsLTTB`、`FilterPointsMinMaxLTTB`（不含 Adaptive）。
- `examples/gallery/2D/downsample_demo` 能切换包括 **`FilterPointsAdaptive`** 在内的全部现代削减，显示实际映射点数，并报告当前「数据集/算法/视图」组合的绘制耗时，是比较 Adaptive 与 LTTB 的最快入口。
- 在同一数据上切换 `Method`，可以直接看到窄峰与斜坡保留方式的差异；再用 `pixel align` 开关对比默认 LTTB 的两种情况，可以看到独立的像素对齐阶段（见下方提示）。

> 深入了解：算法推导、极值守卫、SIMD 加速、像素级保真度实验与完整性能表见技术报告[《LTTB 降采样算法原理与 QWT7 的 MinMax 桶实现》](../../tech-report/curve-downsampling.md)。

> **提示 — 降采样之后仍然有台阶？**
>
> 如果密集的抗锯齿曲线在平缓斜边上出现一像素台阶，而同一数据的粗采样版本却平滑，那么原因不是降采样算法，而是顶点像素吸附。参见[《曲线像素对齐：为什么点越多反而越"锯齿"》](downsampling-pixel-align.md)，那里给出了全局开关的一行代码和各算法的注意事项。


## 3. 渲染平滑：去掉像素级噪声

### 为什么降采样之后还有毛刺

"保留可见极值"——默认 LTTB 的极值守卫和 MinMax 桶都有这个性质——有一个副作用：随机噪声的极值也会被保留。十万点的含噪频谱降采样后，噪声带平均仍有 65 像素行厚，曲线看起来像一条毛糙的带子，而不是一条线。

渲染平滑解决这个问题：它在绘制管线中对降采样后的折线做低通滤波，只改绘制出的像素，`data()` 里的原始采样分毫未动，分析与导出仍然使用原始值。

### 动手：开启平滑

下面的代码在十万点含噪频谱上开启渲染平滑：`setSmoothAlgorithm()` 选择高斯低通，`setSmoothWindow()` 设定窗口大小，`setSmoothPreserveThreshold()` 控制特征保护阈值。

```cpp
QwtPlotCurve* curve = new QwtPlotCurve("spectrum");
curve->setSamples(samples);                                    // 100,000 点含噪频谱
curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, true); // 先降采样

curve->setSmoothAlgorithm(QwtPlotCurve::GaussianSmoothing);     // 高斯低通
curve->setSmoothWindow(15);            // 窗口 15 个折线点（默认 9）
curve->setSmoothPreserveThreshold(3.0); // 特征保护阈值（默认 3.0，0 = 关闭）
curve->attach(plot);
```

实测效果（100,000 点频谱、900×500 画布）：噪声带从 65.4 像素行收敛到 6.1 像素行，而窄峰的峰顶、深谷的谷底与未平滑渲染逐像素行一致。这就是特征保护的作用：超过噪声尺度约 2 倍的结构会被完整恢复到原始位置和高度。

### 高斯还是 Savitzky-Golay

| | `GaussianSmoothing` | `SavitzkyGolaySmoothing` |
|---|---|---|
| 噪声抑制 | 最强（残余约为输入的 29%） | 较弱（约 39%，同窗口） |
| 保峰能力 | 窄峰会被削矮（有闭式衰减公式） | 强得多（多项式保持） |
| 适合 | 常规去噪：频谱、采集信号 | 窄峰密集的谱线、色谱 |
| 补充参数 | — | `setSmoothPolynomialOrder(3)`，2 与 3 等价 |

选择口诀：看噪声选高斯，看峰形选 Savitzky-Golay；后者噪声偏大时把窗口加宽（21–31）即可补回。

### 用 curvesmoothing 示例交互调参

`examples/gallery/2D/curvesmoothing` 把两种算法、窗口、阶数、特征保护阈值全部做成了实时控件，并排显示"默认渲染 vs 平滑渲染"，还带 `Run Benchmark` 按钮（各跑 50 次 replot 计时）。把 `Preserve` 调到 0 可以直观看到窄峰"矮一截"，这就是特征保护存在的意义。

![curvesmoothing 示例：100,000 点噪声频谱的平滑对比](../../../assets/screenshots/curvesmoothing.png)

> 深入了解：两种滤波核的完整推导（矩条件、噪声增益恒等式、峰值衰减定理）与特征保护算法见技术报告[《曲线渲染平滑：高斯卷积、Savitzky-Golay 回归与特征保护》](../../../tech-report/curve-smoothing.md)。

## 4. 硬件加速：OpenGL 画布

降采样解决"点太多"，OpenGL 画布解决"画得太慢"：把光栅化从 CPU（QPainter）搬到 GPU。做法是换掉画布，其余代码零改动：

```cpp
#include <qwt_plot_opengl_canvas.h>

auto* canvas = new QwtPlotOpenGLCanvas(plot);
plot->setCanvas(canvas);   // 曲线、坐标轴等全部照常使用
```

适用判断：

- 值得换：多条大曲线高频重绘（实时监控）、软件光栅化明显吃满一个 CPU 核（`refreshtest` 示例可直接对比两种画布的帧率）；
- 不必换：静态图、导出图片/PDF（导出走 `QwtPlotRenderer`，与画布无关）、对 GPU 环境有兼容性顾虑的部署。

OpenGL 画布的 CMake 依赖配置、表面格式定制等完整说明见 [OpenGL 画布](opengl.md)。

![refreshtest 示例：画布刷新率对比](../../../assets/screenshots/refreshtest.png)

## 5. 实时更新与交互

### 增量绘制：QwtPlotDirectPainter

示波器类应用每秒追加成千上万个点。每次追加都 `replot()` 整幅图是巨大的浪费，`QwtPlotDirectPainter` 只把新增的部分直接画到画布上：

```cpp
#include <qwt_plot_directpainter.h>

auto* directPainter = new QwtPlotDirectPainter(plot);
directPainter->setClipping(true);

// 数据追加后，只绘制新增区间，而不是整条曲线
directPainter->draw(curve, fromIndex, toIndex);
```

`examples/gallery/2D/oscilloscope` 与 `examples/gallery/2D/realtime` 演示了完整用法：滚动窗口 + 增量绘制 + 周期性全量 replot 校正。

![oscilloscope 示例：增量绘制的示波器](../../../assets/screenshots/oscilloscope.png)

![realtime 示例：60 FPS 的实时数据流](../../../assets/screenshots/realtime.png)

### 交互工具的性能取向

| 工具 | 行为 | 性能特点 |
|------|------|---------|
| `QwtPlotPanner` | 拖动时**实时重绘** | 体验最好；场景重时可能掉帧 |
| `QwtPlotCachePanner` | 拖动时移动**像素缓存**，松手才重绘 | 再重的场景也不卡；拖动中看到的是缓存位图 |
| `QwtPlotAxisZoomer` | 框选缩放（绑定 2 轴） | 缩放总伴随全量重绘，配合降采样即可 |

大场景平移卡顿时的处方：换 `QwtPlotCachePanner`；反之若缓存拖影观感差，换回 `QwtPlotPanner`。两者的详细用法见[平移工具](panner.md)与[缩放工具](zoomer.md)。

![实时平移效果](../../../assets/screenshots/qwt-realtime-panner.gif)

### replot 节流

数据源高频推送时，不要每个样本都 `replot()`，用定时器把重绘合并到固定帧率（如 30–60 FPS）。`examples/gallery/2D/cpuplot` 演示了标准的"数据到达即缓存、定时器统一重绘"模式：

![cpuplot 示例：定时节流的系统监控曲线](../../../assets/screenshots/cpuplot.png)

## 6. 数据侧配合

渲染管线跑多快，还取决于数据以什么形式交进来。

1. x 单调排列：可见区间裁剪依赖二分查找，x 单调时是 O(log N)；乱序数据退化为全量扫描，百万点场景差距是数量级的。
2. 优先使用原始指针数据源：`setRawSamples(xArray, yArray, n)` 或 `QwtPointArrayData<double>` / `QwtCPointerData<double>` 让降采样直接拿到连续的 `double*` 数组，触发 SIMD（AVX2/SSE4.2）逐桶 argmin/argmax 快路径；`QVector<QPointF>` 则走逐点虚函数访问的通用路径。使用 `setRawSamples` 时注意数组生命周期由你负责（见[曲线图文档](curve.md)）。
3. NaN 不是免费的：含 NaN 的数据会切分折线段，且使降采样退回标量路径。NaN 的行为与性能影响见 [NaN 数据处理](../general/nan-handling.md)，可用 `examples/gallery/2D/nanperf` 实测不同 NaN 比例下五种过滤属性的表现。

数据接入方式（`setSamples` 各重载、自定义 `QwtSeriesData`）的完整说明见[数据系列](../general/series-data.md)。

## 7. 调优清单

按顺序检查，做完一步测一步（[`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench) / `Run Benchmark` 都能给出数字）：

1. 数据量超过画布宽度的 10 倍？→ 确认降采样开启（默认已开，别被 `setPaintAttribute(QwtPlotCurve::FilterPoints, ...)` 之类的旧代码覆盖掉）；
2. x 是否单调？数据源是否为原始指针容器？→ 否则先改数据侧（第 6 节）；
3. 噪声刺眼？→ 开渲染平滑，先看高斯 w=15、τ=3，峰被削矮再换 SG（第 3 节）；
4. 还是慢？→ 换 OpenGL 画布（第 4 节）；
5. 高频追加数据？→ `QwtPlotDirectPainter` 增量绘制 + 定时 replot 节流（第 5 节）；
6. 交互卡？→ 平移换缓存模式，缩放确认降采样生效（第 5 节）。

## 相关示例

| 示例 | 演示内容 |
|------|---------|
| [`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench)（独立仓库） | 各降采样方法的耗时基准与肉眼对比（不含 `FilterPointsAdaptive`） |
| `examples/gallery/2D/curvesmoothing` | 渲染平滑全参数交互调参与基准 |
| `examples/gallery/2D/nanperf` | NaN 比例 × 过滤属性的性能扫描 |
| `examples/gallery/2D/oscilloscope` | `QwtPlotDirectPainter` 增量绘制示波器 |
| `examples/gallery/2D/realtime` | 60 FPS 实时数据流 |
| `examples/gallery/2D/cpuplot` | 定时节流的监控曲线 |
| `examples/gallery/2D/refreshtest` | 画布刷新率对比（Raster vs OpenGL） |

## 深入了解

- 技术报告：[LTTB 降采样算法原理与 QWT7 的 MinMax 桶实现](../../../tech-report/curve-downsampling.md)
- 技术报告：[曲线渲染平滑：高斯卷积、Savitzky-Golay 回归与特征保护](../../../tech-report/curve-smoothing.md)
- 教程：[曲线图](curve.md)、[OpenGL 画布](opengl.md)、[平移工具](panner.md)、[缩放工具](zoomer.md)
