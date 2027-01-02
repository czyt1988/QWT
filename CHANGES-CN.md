## Unreleased

### 文档

- **公布后续改名计划并更正上游状态**
    - [uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30) 收到 Uwe Rathmann 的回复后，中英文 README、文档首页、介绍页与新特性页均已说明：上游 Qwt 仍在积极维护（Uwe 正在开发 Qwt 6.4 与上游 Qwt 7.0）；本项目是从 Qwt 6.2.0 出发的独立分叉（v7.9.0 选择性合并了 Qwt 6.3.0 的部分改动）；“Qwt 7” 将不再作为项目名。新名称尚未确定，仓库、package、库名与 `Qwt*` 类名目前保持不变。README 与文档也说明了我们会将小而独立的改进逐步提交上游的计划。
- **新增署名页面，并突出 Qwt 与 QwtPlot3D 署名**
    - 新增 [`docs/attribution.md`](./docs/attribution.md) 与 [`docs/zh/attribution.md`](./docs/zh/attribution.md)，说明 Qwt（Josef Wilgen、Uwe Rathmann）与 QwtPlot3D（Michael Bieber，来自 SciDAVis/qwtplot3d）的来源、7.3 系列以来对 3D 模块的大幅重写、内置的 gl2ps 以及许可证文件；中英文页面均已加入文档导航。
    - 中英文 README、3D 文档、构建说明与 3D 重构说明现在醒目地标注 Michael Bieber 的 QwtPlot3D 署名，说明 3D 模块经过大幅修改且与旧 3D API 源码不兼容，并链接到署名页面。README 许可证一节也补充了 QwtPlot3D 与 GL2PS 许可证说明。

## tag:v7.9.0 (2027-01-02)

### 新功能

- **`QwtPlotCurve` 支持对数时间查询单调曲线**
    - `QwtPlotCurve::adjacentPoint(orientation, value)` 返回查询方向上第一个越过给定坐标的样本下标；`QwtPlotCurve::interpolatedValueAt(orientation, value)` 在相邻两个样本之间线性插值出另一坐标。两者使用二分查找，支持升序/降序单调序列、水平/垂直查询、重复坐标和有限端点；空数据、非有限值或范围外查询返回 `NaN`。适用于大数据量单调曲线的游标读数、十字线和区间选择。
    - 新增 `tests/curve_query_test`：覆盖双方向与双排序、端点、重复坐标、非有限输入、与线性扫描参考实现的随机对拍，以及 O(log n) 样本访问验证。

- **`QwtPlotIntervalCurve` 新增面向大数据的可选 `TubeAsLines` 渲染**
    - 启用新的 `QwtPlotIntervalCurve::TubeAsLines` 绘制属性（`0x10`）后，tube 填充与边界按像素对齐的线段绘制，不再构造 `2 * sampleCount` 个点的多边形。样本按 value 轴的设备像素分桶（遵循绘制设备的 DPR），空像素列自动插值；对 value 轴上的 `P` 个画布像素，最多输出 `5 * P + 2` 条直线。填充使用 `brush().color()` 并保留 alpha；边界使用 `pen()` 的当前线宽、颜色与样式。
    - 仅当绘制设备为整数像素（光栅绘制器、统一的正 DPR、无旋转/斜切）、所选样本为有限值且 value 单调时才使用线段渲染；非实心 brush、矢量引擎、`NaN`/`Inf` 以及非单调数据都会完整回退到多边形路径。属性默认关闭，现有输出逐字节不变。
    - 新增 `tests/interval_curve_tube_test`：覆盖水平/垂直、升序/降序、反转 value 轴/区间轴、密集同像素样本、离屏样本、alpha、粗线、关闭 `ClipPolygons`、回退矩阵与图像对照。`tests/interval_curve_tube_test/BENCHMARK.md` 记录 1 万/10 万/100 万样本基准：在开发机上 100 万样本约 45 ms（原多边形 1023 ms），输出 4000 条直线而非 400 万顶点的多边形。

- **`QwtSeriesData` 新增 `firstSample()` / `lastSample()` 便捷访问**
    - 非虚内联方法，分别转发到 `sample(0)` 与 `sample(size() - 1)`；空序列的前置条件在 Debug 构建中由断言检查。继承体系、虚接口和导出数据类均未改动。
    - 新增 `tests/series_data_test`。

### Bug 修复

- **开启 `QwtPainter::polylineSplitting()` 后，光栅折线现在一律切分**
    - 此前 `qwtDrawPolyline()` 仅对粗线或存在缺陷的 Qt 版本切分，在 Qt 5.12+/Qt 6 下 1px 折线实际上只走单次绘制。现在属性开启时所有光栅引擎折线都会切分，SVG/PDF 引擎不受影响；`QwtPainter::setPolylineSplitting(false)` 仍可恢复单次绘制。粗线从恢复的切分中明显受益；密集 1px 折线会发出更多绘制调用，可能变慢。
    - 新增 `tests/polyline_splitting_test`：用记录型绘制引擎验证切分后的折线、矢量引擎直通以及 DPR 1/2 下的图像回归；`tests/polyline_splitting_test/BENCHMARK.md` 记录长折线基准。

- **`QwtPlotOpenGLCanvas` 默认不再强制 4× MSAA**
    - 默认构造现在沿用 `QSurfaceFormat::defaultFormat()` 的格式（含采样数），不再用 `setSamples(4)` 覆盖。原有 `QwtPlotOpenGLCanvas(const QSurfaceFormat&, QwtPlot*)` 构造保持不变，并新增 `QwtPlotOpenGLCanvas(int samples, QwtPlot* = nullptr)` 重载以便直接指定采样数。内部 BackingStore FBO 的实际采样数在首次 resize 时捕获，且仅在大于 0 时应用。
    - 新增 `tests/opengl_canvas_samples_test`：覆盖默认格式继承（0/2/4 采样）、显式格式与采样数构造（含重载解析），并在有 OpenGL 上下文时验证真实 FBO 采样数；无 GL 环境会跳过相关检查。

### 构建

- **为 Qwt 6.3 合并内容与 v7.9.0 重新生成合成文件**
    - 使用 `tools/Amalgamate.sh` 重新生成了 `src-amalgamate/modules/` 下的六个模块文件以及全量 `src-amalgamate/QwtPlot.h/.cpp`，合成文件现已包含选择性合并的 Qwt 6.3 改动，版本号为 7.9.0。

### 文档

- **README 与文档现已正确说明上游 Qwt 仍在维护**
    - 中英文 README 与介绍页此前称上游 Qwt 已停止维护、Qwt 7 是最终官方版本的延续。在发现上游 Qwt 已更新到 6.3、git 仓库已迁移到 GitHub 后，这些说法已更正为：Qwt 仍由 Uwe Rathmann 持续开发，并补充了上游 SourceForge、文档与 GitHub 链接。
    - 项目现明确说明自己是基于 Qwt 6.2.0 的独立社区分叉，与 Qwt 项目及其作者没有隶属、赞助或背书关系；上游版权声明与 Qwt License 1.0 继续保留。
    - 库对比表与介绍页不再把“上游停止维护”列为 Qwt 的短板，而是说明其经典 Qwt 6 风格、集成门槛较高，以及高层辅助接口少于 Qwt 7。

- **选择性合并了上游 Qwt 6.3.0 的部分改动**
    - 本次发布合并了上游 Qwt 6.3.0 的以下改动：单调曲线查询接口（`adjacentPoint()` / `interpolatedValueAt()`）、`QwtPlotIntervalCurve` 的 `TubeAsLines` 渲染、`QwtSeriesData::firstSample()` / `lastSample()`、开启 `QwtPainter::polylineSplitting()` 后光栅折线一律切分，以及 `QwtPlotOpenGLCanvas` 的采样数处理。详情见上方“新功能”与“Bug 修复”。
    - 这是选择性合并而非完整升级：Qwt 7 保留原有基于 Qwt 6.2 的架构，其他不适合 Qwt 7 代码基础的上游 6.3 改动未纳入合并。

- **与上游作者的沟通及后续规划**
    - 我已通过 [uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30) 联系上游作者，说明分叉的来龙去脉、更正此前 README 中的错误，并请教命名、署名与合作方面的意见。截至本次发布，该 issue 仍处于开启状态，尚未收到上游作者的回复。
    - 后续 Qwt 7 在命名、署名以及与上游关系上的调整，都将按照上游作者的意见进行。本次发布主要是一次信息更新：修正项目的公开描述，并告知用户正在与上游原作者沟通。

## tag:v7.8.0 (2027-01-01)

### 新功能

- **统一为纯图标的示例工具栏，并新增简体中文界面**
    - 图库所有工具栏现在都只显示图标。共享辅助模块
      （`examples/gallery/common/qwt_example_toolbar.h`）统一设置
      `Qt::ToolButtonIconOnly`，让图标大小与同风格的 combo box 高度相当，并
      确保每个图标动作及通过 `addWidget()` 加入的按钮都有说明性 tooltip。
      `QwtExampleWindow` 会对 `addToolBar()` 添加的工具栏以及来自 `.ui`
      文件或稍后填充内容的工具栏应用同样的规则；图库冒烟测试会逐页检查这些规则。
    - 图库新增简体中文翻译（`examples/gallery/i18n/qwt_examples_zh_CN.ts`）。
      `qwt_examples` 在操作系统区域设置为中文时自动加载中文，其余区域保持英文；
      也可用 `--language zh_CN` / `--language en` 覆盖自动检测。每次编译时只要
      图库源码或 `.ts` 发生变化，CMake 就运行 `lupdate` 刷新翻译源文件、运行
      `lrelease` 编译为 `.qm`，再通过 `rcc` 将 `.qm` 嵌入可执行文件。

- **统一示例图库（`qwt_examples`）**
    - 交互式 2D/3D 示例现在都是同一个应用的页面，具有分类导航、`--page <id>` 直达、按需创建以及重页面单页缓存。状态栏显示并可以打开每个页面的源码目录。
    - 每个页面在 `qwt_example_page.cpp` 中通过 `QWT_EXAMPLE_PAGE` 注册（工厂、模块要求、可选的截图变体与 headless 处理器）。图库由 `QWT_CONFIG_BUILD_EXAMPLE` 构建；`nanperf` 与 `refreshtest` 保持为独立诊断程序。详见 `examples/README.md` 与 `examples/SCREENSHOTS.md`。
    - 图库现在完整拥有 `examples/gallery/` 下的源码树：页面目录位于 `examples/gallery/2D` 与 `examples/gallery/3D`，共享辅助代码与图标位于 `examples/gallery/common`。顶层示例文件夹只保留 `gallery`、`staticExample` 和 `qmakeExample`，`qwt_examples` 显示的源码路径也指向新位置。
    - 截图生成改为驱动 `qwt_examples --page <id>`，保留 manifest、`-Only` 过滤与变体协议；`colormap` 通过 `--colormap-export` 导出，降采样演示通过 `--downsample-batch` 导出，`waterfall3D` 保留 `--selftest`/`--fps`。
    - `playground` 中的 `curvetracker`、`plotmatrix`、`rescaler`、`scaleengine`、`shapes`、`symbols`、`timescale` 与 `vectorfield` 实验已迁移为 `examples/gallery/2D` 下的图库页面，分别归入 `Editing & Interaction`、新增的 `Axes & Scales` 与 `Shapes & Symbols` 分类以及 `Data & Analysis`；它们的截图改由清单统一生成，不再跳过。
    - 导航树新增“绘图容器”分类，集中放置所有基于 `QwtFigure` 的示例：“图形布局”、“图形网格布局”、“PyPlot API”和“Surface in Figure”。原有重复的“核心绘图”分类并入“图表”，“内向刻度”移至“坐标轴与刻度”；启动时所有分类默认展开，并默认打开“图形网格布局”。

- **合并文件现在可以按模块选择引入**
    - `src-amalgamate/modules/` 提供三组独立文件：`QwtCore.h/.cpp`、`QwtPlot2D.h/.cpp`（包含 widgets）和 `QwtPlot3D.h/.cpp`。只使用 2D 的工程可以不引入 3D；只使用 3D 的工程不需要 2D 和 widgets。
    - 每个 `.h` 已包含其依赖的头文件，共享的 core 实现由 `QwtCore.cpp` 提供。将需要的 `.h/.cpp` 加入目标并开启 `AUTOMOC`；MSVC 下使用 `/bigobj`。完整的选择说明和 CMake 示例见 `src-amalgamate/README-CN.md`。
    - 原有的全量 `QwtPlot.h/.cpp` 入口继续保留，现在由这六个分量文件重新合并生成，全量与分量共用同一份源码清单。

### 破坏性变更

- **独立示例程序合并为图库**
    - 原有独立示例目标（`BoxChart`、`bode`、`sinusplot`、`qwtplot3D` 等）及各自的 `main.cpp`/`CMakeLists.txt` 已移除。请改用 `qwt_examples --page <id>`，页面 id 可通过 `qwt_examples --list-pages` 查看。`nanperf` 与 `refreshtest` 仍为独立诊断程序。
    - 从 playground 迁移的八个绘图目标（`curvetracker`、`plotmatrix`、`rescaler`、`scaleengine`、`shapes`、`symbols`、`timescale`、`vectorfield`）及其 qmake/CMake 工程文件也一并移除，请改用 `qwt_examples --page 2d/<name>`。其余 playground 实验仍不属于示例构建。

- **基准程序迁出为独立仓库；移除 QIm 依赖与基准构建选项**
    - `examples/bench`（`chartbench` 与 `renderbench`）、QIm git 子模块、四库绘图性能对比报告（`docs/tech-report/plot-library-benchmark*.md`）及其原始数据、插图与分析脚本（`docs/assets/bench/`）已迁移到独立仓库 [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark)。旧报告 URL 保留为迁移摘要页并指向新仓库。
    - 移除 `QWT_CONFIG_BUILD_BENCH`（含相关校验与状态提示）、`examples/CMakeLists.txt` 的 benchmark 分支和 `build.ps1 -Bench` 参数。Qwt 不再拉取或依赖 QIm，仓库不再包含 `.gitmodules` 条目与子模块 gitlink。运行基准与复现报告请使用独立仓库。

### Bug 修复

- **隐藏坐标轴时，拖动画布现在会严格跟随鼠标像素位移**
    - `QwtPlot::panAxis()` 原先通过坐标轴刻度绘制对象的映射计算像素到数值的换算。坐标轴隐藏后其刻度控件不参与布局，映射仍保留过期的绘制区间（例如默认的 100 像素长度）而非画布实际尺寸。因此未显示 x 或 y 坐标轴的图表拖动时，内容会按错误倍率移动，显示坐标轴的图表则正常。
    - `panAxis()` 现改用 `canvasMap()`：无论坐标轴是否显示，都按实际画布几何计算绘制区间（寄生绘图则使用宿主绘图的几何）。绘制区间或数值区间退化为零时直接忽略。
    - 新增 `tests/plot_panner_test`，覆盖显示/隐藏 x、y 轴的平移以及隐藏 x 轴时的 `QwtPlotPanner` 鼠标拖动。

- **抗锯齿曲线不再把非有限样本传给 `QPainter`**
    - 开启 `RenderAntialiased` 后，LTTB/MinMax 在低于削减阈值时会回退到亚像素映射路径（`qwtMapPointsNoRound`），该路径原先会保留缺失数据中的 NaN/Inf 样本。把这些点交给 `QPainter::drawPolyline` 会破坏线条描边：Debug 版 Qt 在 `QLineF::setLength` 中触发 `qIsFinite(oldLength)` 断言，Release 版则可能绘制出未定义几何。现在与取整映射路径一致跳过 NaN 样本；`BreakAtNan` 曲线仍会先拆分为有限样本段再映射，缺测断口语义不变。
    - `tests/nan_curve_test` 新增抗锯齿映射与整条曲线回归用例（`lttb_antialiasSkipsInvalidSamples`、`default_bridgePresent_antialiased`）。

- **在 Qt 6.9/6.10 上深度缩放不再触发整数溢出断言**
    - Qt 6.9/6.10 在开启断言时让 `qRound()` 走带检查的转换，映射到 `int` 范围之外或 NaN/Inf 的坐标会直接中止，而不是先被裁剪。深度缩放后的屏幕外基线、对数坐标轴的零基线、纳秒时间戳偏移以及极端或非有限样本，都可能在曲线竖线、阶梯、圆点、标记、直方图和点映射路径中触发该问题。
    - 新增的 `qwtSafeRound()`/`qwtSafeRoundF()` 将非有限值归零并对越界坐标进行限幅；受影响的曲线与图元路径也会在取整前裁剪。`tests/deep_zoom_round_test` 覆盖深度缩放、纳秒坐标轴、离群值和对数零基线下的竖线、折线（全部削减模式）、阶梯、圆点、标记与直方图。

### 构建

- **重新生成 7.8.0 的单文件合并版本**
    - 使用 `tools/Amalgamate.sh` 从 7.8.0 源码重新生成了 `src-amalgamate/modules/` 下的六个模块文件以及全量 `src-amalgamate/QwtPlot.h/.cpp`。

## tag:v7.7.1 (2026-12-20)

### Bug 修复

- **`QwtPlotOpenGLCanvas` 在 HiDPI 屏幕上不再把设备像素比报成 1**
    - `QwtPlotOpenGLCanvas::paintGL()` 创建与 FBO 同尺寸的 `QOpenGLPaintDevice` 后只手工缩放了 painter，设备自身的像素比仍为 1.0。`QwtPainter::devicePixelRatio()` 以及按像素计算的曲线削减因此仍按逻辑像素工作：在 200% 显示下 LTTB 的桶数只有 `QwtPlotCanvas` 的一半，窄谱峰的最高采样可能被跳过而圆点仍在，峰顶留下缺口。
    - 现在通过 `setDevicePixelRatio()` 把画布比例传给绘制设备，并移除手工的 painter 缩放。桶数、像素列分箱与 `RoundPoints` 量化与光栅画布使用相同的设备像素预算，同时不改变逻辑几何和输出分辨率。
    - 新增 `tests/gl_canvas_dpr_test`，在 100%、175% 与 200% 下检查绘制项看到的像素比是否与画布一致（没有 OpenGL 上下文时跳过）。

- **`FilterPointsLTTB` 现在用有界极值守卫保留可见的窄峰极值**
    - 经典 LTTB 的三角形面积规则每桶只保留一个样本：当相邻峰肩构成更大三角形时，该桶的最高或最低样本可能被跳过。在一组窄峰测试数据上，部分画布宽度下因此出现峰顶圆点仍在、折线却缺顶的问题。
    - `qwtLttbReduce()` 现在在第 1 趟同时记录每桶 y 最小/最大样本；面积选择之后，若极值相对相邻选中点连线的竖直偏离超过 1 设备像素，就按原样本顺序把它补回。全局可见极值优先，补点总数不超过 `max(2, xPixels)`，即基础 `4*xPixels` 预算最多再增加每设备像素列 1 个点（正常宽度下不超过 5W）。
    - `tests/downsampling_test` 新增跨桶边界相位的窄脉冲峰顶用例（覆盖 DPR 1 与 2），以及噪声数据的输出预算断言（覆盖亚像素与取整路径）。在该测试数据与含 50 个窄峰的合成百万点信号上，守卫版在测试过的宽度扫描中不再丢失跟踪的峰顶（经典 LTTB 会丢，且只保住 47/50 个合成窄峰），输出保持在 4W+W 上限内。

- **在 GNU/Clang 上，FMA 收缩不再让等价的 mapper 路径在末位产生不同结果**
    - Ubuntu 26.04 的 GCC 15 默认以 x86-64-v3 为目标并启用 `-ffp-contract=fast`，会把乘加融合为 FMA。通用 mapper、标量削减回退和测试参考于是可能彼此舍入不一致，也可能与逐文件使用 `-ffp-contract=off` 的 SIMD 内核不一致。使用非二进映射系数的 MinMax 与 LTTB 子区间逐位一致性检查因此在 Linux 上失败，尽管点数一致。
    - `qwt_point_mapper.cpp`、`qwt_simd_point_reduce.cpp`、`tests/simd_test` 和合并版 `staticExample` 在 GNU/Clang 下现在也使用 `-ffp-contract=off` 编译。Windows 构建及公共 API/ABI 不变；有限的 MinMax/LTTB 输出在各路径间恢复逐位一致。

### 性能优化

- **x86-64 SIMD 现在也覆盖 MinMax、点数据包围盒与 LTTB 面积选择**
    - `qwtSimdArgMinMax` 现在使用可移植的运行时（带 OSXSAVE/XGETBV 状态检查的 AVX2、SSE4.2 与标量），并提供 GCC/Clang 默认构建所需的按文件 ISA 标志与派发接线（本机未实测该构建）。所有路径统一忽略非有限样本、平局取最小索引，无有效样本或空输入时返回 `{-1, -1, DBL_MAX, -DBL_MAX}`；Doxygen 契约已同步更新。私有的 `QWT_SIMD_LEVEL=scalar|sse42|avx2` 覆盖仅作为诊断开关。
    - 新增私有 raw 点视图，在不复制样本的前提下识别具体点容器；派生类与合成数据仍走虚 `sample()` 路径。MinMax 改为比较映射后的 `py` 而非原始 `y`，去掉全局非有限 y 预扫描，并为 AoS、double/float SoA 与 y-only 输入提供映射后的向量内核。LTTB 直接读取全部 raw 布局，桶化路径中 x 或 y 任一非有限即跳过，仅在后继桶有效时向量化第 2 趟面积选择。首/尾桶、极值守卫、输出预算、取整、DPR 处理和低于阈值时的直通路径均保持不变。有限数据输出与旧 canonical 哈希逐位一致；旧 SoA raw double 的 4 个平局 MinMax 哈希由缺陷值修正为与 AoS canonical 一致。
    - `QwtPointSeriesData::boundingRect()` 现在对所有 raw 点容器做直接扫描，并使用 SSE4.2/AVX2 内核；矩形由数学极值一次构造。合成数据、自定义数据及其他数据类型仍走通用路径。缓存、跳过规则和无效/空结果不变；末位可能与旧逐样本 `QRectF` setter 差数 ULP（100k 用例高度差 2 ULP、下界差 4 ULP，1M 用例逐位相同）。
    - 在记录的 i7-1260P / Windows 11 / MSVC 2019 / Qt 6.7.3 环境（1M 点、900×600、仅 mapper、3 次预热后 9 次中位数）下，新 mapper 中位数为 AoS MinMax 1.09 ms、double SoA MinMax 0.82 ms（基线 4.64 / 1.39 ms），AoS LTTB 4.79 ms、double SoA LTTB 4.85 ms（基线 15.84 / 10.48 ms）；AoS / SoA 的冷 `boundingRect()` 从 18.6 / 19.5 ms 降到 1.50 / 1.03 ms。AVX2 与 SSE4.2 内核目标文件已检查不含 `vfmadd*`/`vfmsub*`；GCC/Clang 与 ARM 未在本机实测。
    - 新增 `tests/simd_test`，覆盖 argminmax 契约、raw 视图、全部包围盒容器、派生/合成数据回退、MinMax/LTTB 的映射与非有限用例、`nextValid < 0`、DPR/取整以及有限/NaN/平局语料的基线金哈希。未改动公共 API/ABI；新增内部头不安装，新翻译单元已纳入本次重新生成的单文件合并版本（见「构建」）。

### 构建

- **重新生成 7.7.1 的单文件合并版本，包含新增 SIMD 翻译单元**
    - 已完成版本号更新并重新生成 `src-amalgamate/QwtPlot.h` 与 `src-amalgamate/QwtPlot.cpp`。合并模板现在包含新增的 argmin/argmax、点包围盒与 MinMax/LTTB 削减翻译单元，合并后的两个文件保留全部内部辅助实现，不再缺少内部符号
    - 合并后的两个文件已通过 `examples/staticExample` 使用 `/bigobj` 作为单一翻译单元编译验证。逐文件 SSE4.2/AVX2 编译选项仍由 CMake 库目标提供；合并版保持标量路径

### 文档

- **降采样文档补齐算法逻辑、实测性能与选型指南**
    - `docs/zh/use-guide/2d/rendering-performance.md` 及英文版说明了 `FilterPointsLTTB`（含极值守卫）、`FilterPointsAdaptive`、`FilterPointsMinMaxLTTB`、`FilterPointsPixel` 与旧过滤器的选点逻辑和输出预算，给出当前实现相对默认 LTTB 的整帧耗时、按场景的选型表以及切换属性的示例代码。
    - `docs/zh/tech-report/curve-downsampling.md` 及英文版补充 AdaptiveColumnReduce 的设计（密度门控、按像素列分簇、有序容差选点、噪声回退、随数据变化的输出）、极值守卫的原理与验证结果，以及当前纯削减/整帧性能对比。旧的“两种主力”流程图、优先级说明和“LTTB 没有极值保证”的表述已改为区分经典算法与 QWT 带守卫的默认实现；库间基准报告也注明其历史表格早于极值守卫、未包含 Adaptive。
    - SIMD 技术报告（中/英）把旧的 NaN 与 GCC/Clang 行为标明为更新前的历史背景，并指向当前运行时检查、非有限样本处理以及映射后的 MinMax/LTTB 内核。

## tag:v7.7.0 (2026-12-19)

### 新功能

- **绘图标题可以保留但不显示**
    - `QwtPlot::setTitleVisible(false)` 隐藏标题并将其移出布局，`QwtPlot::title()` 仍返回标题文本；`isTitleVisible()` 查询当前状态，默认 `true`。`QwtPlotRenderer` 导出时同样会省略隐藏的标题，`QwtPyPlot::setTitleVisible()` 为当前坐标轴提供同一开关。该能力可用于把标题当作不显示的绘图名称
    - 新增 `tests/plot_title_visibility_test`，覆盖释放的布局空间、隐藏期间修改标题、恢复显示、渲染输出、`QwtPyPlot` 包装接口以及由此带来的 `QwtFigure` 行对齐变化；中英文使用指南均补充了该设置

- **刻度标签前缀与后缀（`setPrefix()` / `setSuffix()`）——由 Julien Maille（@JulienMaille）贡献**
    - `QwtAbstractScaleDraw::setPrefix()` 和 `setSuffix()` 在刻度下界标签的前后添加文本，使单位在每条坐标轴上只显示一次；`prefix()` 和 `suffix()` 返回当前值，修改时会清空刻度标签缓存
    - `QwtScaleWidget::setPrefix()` / `setSuffix()` 转发到 scale draw 并重新布局；`QwtPlot` 坐标轴可通过 `axisWidget()` 或 `axisScaleDraw()` 使用
    - 日期、类别、罗盘与模拟时钟刻度各自格式化标签，原本会绕过前缀后缀处理；现在它们通过新增的受保护辅助函数 `QwtAbstractScaleDraw::decorateLabel()` 统一修饰标签，因此线性的数值轴、时间轴和类别轴都能显示前缀与后缀
    - 给 `QwtScaleWidget` 更换刻度绘制对象（例如在普通刻度与时间刻度之间切换）时，已设置的前缀和后缀会保留
    - `tests/scale_draw_test` 新增回归测试覆盖仅下界生效、缓存失效、widget 转发以及日期和类别刻度的标签；中英文 scale widget 使用指南已补充该 API 的说明

### 破坏性变更

- **`QwtGridRasterData` 改用标准的行主序矩阵布局**
    - `setValue(x, y, v)` 现在要求 `v[row][column]`，即 `v[y][x]`：`v.size() == y.size()`，`v.at(row).size() == x.size()`。旧实现是列主序（`v[x][y]`），与类自身文档的示意图矛盾，迫使每个调用方都必须转置数据。
    - 新布局与 `QwtMatrixRasterData`、Qwt3D、NumPy、MATLAB 一致。`QwtGridData` 会把未排序的轴与数据一起排序，拒绝重复的轴值；`valueSize()` 返回 `(rows, columns)`；`QwtGridRasterData` 新增 `numRows()`/`numColumns()`。
    - `QwtGridRasterData::value()` 现在在轴区间外返回 NaN（与其文档一致）；双三次插值在边界处以及单轴少于 3 个点时回退为双线性插值。
    - 新增 `tests/grid_raster_data_test`，覆盖行主序索引、最近邻/双线性/双三次重采样、轴区间外返回 NaN、未排序轴与数据一起排序，以及拒绝空输入、维度不匹配和非递增轴值

### Bug 修复

- **隐藏或挤压状态下的 `QwtPlot` 不再空转事件循环**
    - 位于未显示标签页上的 `QwtPlot`，或在 `QSplitter` 中被压到小于坐标轴标题与图例所需尺寸的绘图，会不断给自己投递 `QEvent::LayoutRequest`：零或负的刻度区域使 `QwtScaleWidget::layoutScale()` 向刻度绘制对象传入负长度，翻转边界距离提示并在每一轮重新投递请求，占满一个 CPU 核心。现在笛卡尔坐标轴的基线长度被限制为非负值，`QwtPlot::doLayout()` 执行期间 `QwtScaleWidget` 与 `QwtLegend` 不再自我投递布局请求，未变化的外置坐标轴标题也不会在每一轮重复更新。隐藏的绘图在布局收敛后会保持空闲
    - 回归测试：`tests/hidden_plot_layout_test` 覆盖零长度刻度部件、隐藏的多轴标签页绘图、折叠的分隔面板与延迟布局收敛；`playground/hiddenplotlayout --verify` 复现程序确认空闲时没有布局事件
- **`QwtPolarPlot` 不再反复布局与重绘，挤压后的极坐标布局也保持有效**
    - `QwtPolarPlot::updateLayout()` 增加重入保护、仅当子控件几何变化时才应用、标题改用 `isVisibleTo(this)` 判定，并清理由自身投递的 `LayoutRequest` 事件；`replot()` 先排空待处理的布局请求，再通过新增的 `QwtPolarCanvas::replot()` 合并为一次绘制，而不是阻塞式 `repaint()`。`QwtPolarLayout` 把图例与画布尺寸限制为非负值，`unzoom()` 恢复正方形画布几何，`setScaleMaxMajor()` 比较正确的字段，`QwtPolarCurve` 也能处理尚未设置数据的曲线
    - 回归测试：`tests/polar_plot_layout_test` 覆盖带图例的单次重排、空曲线隐藏极坐标绘图、挤压的分隔面板、使用 `ImmediatePaint` 的连续重绘合并、`unzoom()` 几何恢复与隐藏状态下的 `grab()`；`playground/polarplotlayout --verify` 确认空闲时没有布局和绘制事件
- **被跨轨道成员盖住的网格分隔条不再可拖动**
    - `QwtFigureGridSplitter` 的命中判定现在会跳过被跨轨道成员盖住的轨道边界。这种边界穿过成员内部（例如纵跨多行的子图底部坐标轴文字所在区域），拖动它无法改变该成员的尺寸，此前悬停却会显示分隔光标并消费事件。成员真正相接的边界在露出的区段仍可正常拖动。
    - `tests/figure_grid_splitter_test` 覆盖被跨轨道成员盖住的列边界与行边界；光标用例改为检查鼠标实际所在的控件（可能是坐标轴控件）
- **`tests/picker_text_columns_test` 在缺少字体库的平台上也能通过**
    - 两个期望追踪文本分列的用例假定了真实字体的度量：它们使用 8 点字号和 480 像素宽的绘图。Windows CI 运行的 offscreen 插件找不到字体目录，把每个字形都画成方块，宽度约为真实字形的两倍，24 条曲线的行宽因此达到 208 像素：两列加上 12 像素间距需要 428 像素，而画布只提供 426 像素，`calculateTextColumnLayout()` 退化成单列并把 14 行显示为「+14 more」，两个用例都以 `expected several columns, got 1` 失败
    - `placePicker()` 改用像素字号，追踪文本的行高不再随平台 DPI 变化；两个用例改用 1000 像素宽的绘图。行仍然按矮画布的高度分列，但画布宽度不会再因平台字体度量而决定列能否放下
- **补充了滚动绘图区内坐标轴滚轮缩放的回归测试**
    - `tests/wheel_scrollarea_test` 新增 `DAFigureWidget` 结构（`QScrollArea` -> `QwtFigure` -> 带保留式可编辑网格的 `QwtPlot`）的回归用例：选中坐标轴后滚轮缩放该轴，而不是滚动外层滚动区域。机制探针同步适配了 Qt 6 默认接受每一跳滚轮传播的行为

### 构建

- **重新生成 7.7.0 的单文件合并版本**
    - `src-amalgamate/QwtPlot.h` 与 `src-amalgamate/QwtPlot.cpp` 已按本次发布的新 API 与修复重新生成（标题显示开关、刻度标签前缀/后缀（含日期轴、文本轴和表盘标签）、行主序 `QwtGridRasterData`、隐藏/挤压绘图布局与极坐标绘图布局），并已通过 `examples/staticExample` 用 `/bigobj` 按单一翻译单元编译验证

### 文档

- **补充了行主序网格布局与网格分隔条命中规则的文档**
    - `docs/use-guide/qwt7-new-features.md`（中/英）说明统一的矩阵布局 `value[row][column] = value[y][x]`、轴与数据一起排序、拒绝重复轴值以及区间外返回 NaN
    - `docs/use-guide/2d/figure-widget.md`（中/英）说明只有成员之间露出的区段可命中分隔条，光标会交给鼠标实际所在的控件（通常是画布或坐标轴控件）

## tag:v7.6.3 (2026-12-07)

### Bug 修复

- **`chartbench` 恢复 Visual Studio 2022 下的编译**
    - QIm 子模块原先固定在 `b761837`，其 `QImPlot3DNode.h` 只前向声明了 `QImPlot3DLineItemNode` 和 `QImPlot3DScatterItemNode`，却在同一个头文件里用 `new` 内联实现 `addLine()`/`addScatter()`。VS 2019 工具链会推迟这项检查，而 Qt 6.12 构建使用的 VS 2022 前端会直接拒绝每个包含该头文件的翻译单元（`C2027: 使用了未定义类型`），导致 `QImCore`、`QImWidgets` 和基准程序编译失败。子模块固定提交改为 `46c4ebe`，该版本的 `QImPlot3DNode.h` 已包含这两个 item 头文件

### 构建

- **基准程序改为可选，`chartbench` 强制依赖 QIm**
    - 新增 `QWT_CONFIG_BUILD_BENCH`（默认 `OFF`）控制 `examples/bench`：常规构建库或示例时不再编译 `renderbench`/`chartbench`，也完全不会访问 QIm 子模块。`build.ps1` 增加对应的 `-Bench <ON|OFF>` 参数；同时打开 `QWT_CONFIG_BUILD_BENCH=ON` 和 `QWT_CONFIG_BUILD_EXAMPLE=OFF` 时在 configure 阶段直接报错
    - 打开基准程序后，`chartbench` 在 QIm 缺失时不再静默丢弃适配器：configure 会检出固定版本的子模块或下载 QIm，失败时停止并打印 git 输出以及修复方式（`git submodule update --init`、`-DCHARTBENCH_QIM_DIR=...`、`-DCHARTBENCH_QIM_FETCH_ATTEMPTED=OFF`），而不是让编译在 QIm 头文件里报出一堆错误

### 文档

- **README 补充了拉取 QIm 与编译基准程序的步骤**
    - `README.MD` 和 `README-CN.MD` 新增「基准程序（可选）」小节，chartbench 的 README 把 `git submodule update --init --recursive examples/bench/chartbench/qim` 放在 configure 和编译命令之前；`build.md`、`AGENTS.md` 和 `build.ps1 -Bench` 的帮助文字也重复了「必须先拉取 QIm」这一前提

## tag:v7.6.2 (2026-12-06)

### 新功能

- **`QwtPlotSeriesDataPicker` 的追踪文本支持多列布局**
    - 曲线很多而绘图区很矮时，追踪文本原先只用一列，超出绘图区下沿的行被裁掉，数值读不到。现在只要所有行能放进一列，文本就与以前完全一致；否则把行分配到 2..N 列（列优先，下一列接着上一列的最后一行往下排），列数一直增长到行能同时放进拾取区的高度和宽度为止。`setTextColumnLayoutEnabled()`（`isTextColumnLayoutEnabled()`，默认开启）控制该布局，`setMaxTextColumns()`（`maxTextColumns()`，默认 4，`0` 表示不限）限制最大列数，`setTextColumnSpacing()`（`textColumnSpacing()`，默认 12 像素）设置两列之间的间距
    - 文本框不会超出拾取区：比所在列更宽的行在右边缘用省略号截断，曲线名过长时先截断名称、保证数值优先完整显示；即使在最宽的排法下仍有行放不下，也用一行加粗的「+N more」提示剩余条数，而不是把行挤进框里
    - `textColumnCount()` 返回当前特征点、字体与拾取区下文本框使用的列数，`textColumnLayout()` 返回完整的几何信息（使用的列数、每列行数、可见行与被省略的行数、每一列的宽度与文本的整体高度），静态函数 `calculateTextColumnLayout()` 则可直接由各行宽度算出同样的排布，宿主与测试无需创建拾取器即可预判
    - HTML/纯文本路径（`valueString()`）以及重写了它的子类完全不受影响；使用指南（中/英）补充了该布局、相关选项与「+N more」行的说明

### Bug 修复

- **`examples/bench/chartbench` 恢复 MSVC 与 Qt 5 编译**
    - 该基准程序直接使用 `M_PI` 而没有兜底定义。MSVC 只有在 `<cmath>` 之前定义 `_USE_MATH_DEFINES` 时才会声明它，而 Qt 5 不会做这件事，因此用 Qt 5 的 Visual Studio 配置编译该示例会报 `C2065: “M_PI”: 未声明的标识符`。数据生成器改用 `chartbench::PI`
    - Qt 5 把 Qt Charts 的类放在 `QtCharts` 命名空间，Qt 6 则移到了全局命名空间，导致 `QtChartsAdapter` 无法在 Qt 5 下编译（`C2027: 使用了未定义类型“QChart”`）。现在该适配器在 Qt 5 下把前向声明放进该命名空间，并用 `QT_CHARTS_USE_NAMESPACE` 引入这些类。该适配器只在安装了 Qt Charts 时才参与编译，这也是问题只在本地装了 Charts 模块的构建里暴露的原因
- **`tests/flat_style_test` 改为断言 GL 画布的扁平边框**
    - 该用例仍在断言一像素边框，但 `QwtPlotOpenGLCanvas`（与 `QwtPlotCanvas` 一样）在扁平化改造后选择了无可见线条的 Box 边框（`setLineWidth(0)`），因此在所有平台都会失败。现在断言的是 `QFrame::Box` / `QFrame::Plain` 边框且线宽为 0
- **`tests/figure_grid_splitter_test` 不再假定固定的 figure 尺寸**
    - 顶层 `QwtFigure` 会被布局的最小尺寸撑大，而该布局请求何时刷新取决于平台：offscreen 插件会同步处理，窗口系统则可能延后。夹具按请求的 400 像素计算分隔条位置，而 figure 实际已是 440 像素宽，于是按下位置、边界线预览与实际应用的比例互相矛盾。夹具现在先采纳 `minimumSizeHint()` 把几何确定下来，再让用例测量
- **`examples/gallery/2D/downsample_demo` 恢复 Qt 5 编译**
    - 该示例使用 `qFloor` 却没有包含 `<QtMath>`，并且把 `QFontDatabase::families()` 当作静态函数调用；Qt 5 中它是成员函数，只有 Qt 6 才改成静态。现在由一个 `availableFontFamilies()` 小辅助函数按版本选择调用方式，两个 Qt 版本都能编译
- **`examples/CMakeLists.txt` 与示例目录的大小写一致**
    - `add_subdirectory(2D/BarChart)` 使用的目录名大小写与仓库中的实际目录（`2D/barchart`）不同。Windows 上察觉不到这个差异，但在区分大小写的文件系统上，只要 `QWT_CONFIG_BUILD_EXAMPLE=ON`（默认值），configure 就会失败

### 构建

- **Linux 任务改用 `install-qt-action@v4` 安装 Qt**
    - v3 固定使用 aqtinstall 3.1.x，已无法从在线仓库解析 Qt 6.8（`ERROR: The packages ['qt_base'] were not found while parsing XML of package information`），任务在 configure 之前的安装步骤就失败。v4 内置 aqtinstall 3.3，可正常安装 Qt 6.8；`actions/checkout` 一并升到 v4
    - 依赖安装步骤在原有包之外补装 `libglu1-mesa-dev`：Ubuntu 26.04 镜像不再自带 GLU，`find_package(OpenGL)` 因而不再提供 `OpenGL::GLU` 目标，`qwt::plot3d` 的 configure 会失败

## tag:v7.6.1 (2026-11-22)

### 新功能

- **`examples/gallery/2D/ticks_inside`：打开时所有坐标轴默认刻度朝内**
    - 示例打开时把 `XBottom`、`XTop`、`YLeft`、`YRight` 设为 `QwtPlot::TickInside`，因此窗口以及由它重新生成的文档截图能直接展示该特性，而不是库默认的 `TickOutside`。四个复选框默认为勾选；取消勾选或点击 `All Outside` 仍可切回朝外做对比
    - 重新生成了 `docs/assets/screenshots/ticks_inside.png`
- **`QwtFigure` 保留式网格的两种拖动预览模式**
    - `QwtFigureGridSplitter::setDragPreviewMode()` 选择拖动分隔条时成员如何跟随。`BoundaryLine`（默认）在鼠标按下期间只移动一条虚拟边界线，新比例在松手时一次性生效：拖动过程中成员既不重排也不重绘，整次拖动只花一次布局。`Live` 在每次鼠标移动时应用比例、执行同步布局并重绘，绘图真正跟随分隔条，代价是每次移动都要做一次布局和重绘。`dragPreviewMode()` 查询当前模式；拖动过程中切换模式会取消当前拖动
    - 默认模式的线条是成员上方的一条窄条（`setBoundaryLinePen()` / `boundaryLinePen()`，默认为两像素蓝色虚线），跟随被夹取的分隔条位置、贯穿整个 figure，并在拖动中 figure 尺寸变化时保持对齐；把画笔设为 `Qt::NoPen` 只会隐藏线条，松手生效的行为不变
    - 虚拟边界线覆盖层在第一次边界线拖动时创建、拖动结束时销毁，因此没有拖动中的 figure 不会多出子控件；它的对象名（`QwtFigureGridBoundaryLine`）固定，便于测试和宿主检查
    - `examples/gallery/2D/figureGrid` 的右侧面板新增「Drag preview」选择框；使用指南（中/英）在静态截图 `figure-grid.png` 之外，新增一段真实拖动的录屏（`figure-grid-drag.gif`）来演示拖动布局
    - 回归测试：`tests/figure_grid_splitter_test` 覆盖边界线预览（松手前比例不变、线条位置与夹取、拖动中 figure 缩放、Esc、画笔）、调整后的实时预览，以及两种模式都不会暂停成员重绘

### Bug 修复

- **`examples/gallery/2D/ticks_inside` 重新支持 Qt 5 编译**
    - Qt 5 的 `QDoubleSpinBox::valueChanged` 是重载信号（`double` 和 `QString`），轴线笔宽控件原先使用未消歧的成员函数指针连接，在项目支持的 Qt 5 版本下无法编译。现改用 `QOverload<double>::of()`
- **拖动保留式网格的分隔条不再产生重影**
    - 分隔条在每次鼠标移动重排轨道的同时，用 `setUpdatesEnabled(false)` 暂停了所有网格成员的重绘。Qt 因此持续显示被移动成员的旧像素——这就是频谱图等重成员出现重影和撕裂的原因。重绘暂停已移除：默认的 `BoundaryLine` 预览在拖动期间完全不碰成员的几何，`Live` 预览则让成员持续重绘并在每次移动后重绘整幅图。该行为由 `testMemberRepaintsStayEnabledWhileDragging()` 覆盖
    - 原先「只改布局不重绘」的中间状态不复存在，因此 `sizesChanged()` 只在 `Live` 模式下连续发出；需要实时预览的宿主应显式选择 `QwtFigureGridSplitter::Live`，默认的边界线预览只在松手时发出一次

### 文档

- `QwtFigure` 使用指南的保留式网格一节（中/英）说明了两种拖动预览模式、边界线画笔以及用 `findChild<>()` 切换模式的代码；`figureGrid` 文档改为使用静态截图 `figure-grid.png` 加一段真实拖动录屏 `figure-grid-drag.gif`，不再保留逐变体截图
- **两份 README 围绕首屏横幅与文档索引重做**
    - 中英文 README 开头改为品牌横幅（`docs/assets/brand/qwt-hero-en.png`、`qwt-hero-zh.png`），加上语言切换、发布/文档构建/许可证/星标/Qt/C++/文档徽章、一句话定位，以及导航行（文档、快速开始、简介、特性、展示、更新日志）
    - 「为什么选择 Qwt 7」的大段文字压缩为 QCustomPlot、Qwt、Qt Charts、KDChart 四者的许可证/渲染方式/优点/局限对照表，其后是仓库、镜像与文档链接
    - 新增「文档」一节，用主题表格把使用指南对应到中英文 GitHub Pages，并把本地构建文档的步骤收进可折叠块，其后才是快速开始、示例展示与更新日志
    - 示例展示的「进阶图表」部分补上 `figureGrid` 一栏（`docs/assets/screenshots/figure-grid.png`，`examples/gallery/2D/figureGrid`），中英文一致
    - 保留式网格一节（中/英）补充说明两种拖动预览模式，以及切换到实时预览的 `setDragPreviewMode(QwtFigureGridSplitter::Live)` 调用

## tag:v7.6.0 (2026-11-22)

### 新功能

- **`QwtFigure` 保留式网格的自动绘图区（坐标轴）对齐**
    - 网格同一列的成员共享画布的左右边缘，同一行的成员共享上下边缘，因此即使各成员的刻度标签、轴标题、图例或寄生坐标轴尺寸差异很大，坐标轴轴线、刻度、网格线和数据区也会落在同一条线上；跨多个轨道的成员参与其首、末轨道的分组。对齐会跟随成员的增删、轨道比例变化和坐标轴范围变化自动更新，可用 `QwtFigure::setGridAxisAlignment()` 开关（`isGridAxisAlignment()` 查询，默认开启）
    - 对齐基于真实的绘图区边缘，而不是单一坐标轴的刻度 extent：对齐通道测量每个参与者自身的「画布内缩」（包含刻度标签、轴标题、图例、颜色条以及寄生绘图的整条轴带），取组内最大值，再通过 `QwtPlotLayout` 新增的 `setMinCanvasInset()`/`minCanvasInset()`/`resetMinCanvasInsets()` 作为最小内缩应用，自然画布矩形由 `naturalCanvasRect()` 暴露。自然布局始终优先，因此对齐不会挤压成员真正需要的空间，也不会裁剪标签，隐藏的坐标轴同样参与对齐
    - `QwtFigure::addAxisAlignment()`/`alignAxes()` 改为基于该机制实现：手动分组指定要对齐的边（`QwtAxis::YLeft/YRight/XBottom/XTop`），同一侧重叠的分组按传递闭包合并，`removeAxisAlignment()`/`clearAxisAlignment()` 会把相关绘图恢复到自然布局，重复添加相同分组会被忽略。对齐由 figure 布局、`replotAll()`、`saveFig()` 以及成员的布局请求自动触发，一般无需手动调用
    - 回归测试：`tests/figure_axis_align_test` 覆盖列/行分组、跨轨道成员、手动分组及其传递闭包、成员移除与重新添加、`disableGrid()`、寄生坐标轴、坐标轴范围变化、隐藏成员以及 `QwtPlotLayout` 的内缩原语
- **`QwtFigure` 支持保留式网格布局与可拖拽分隔条**
    - `QwtFigureGrid` 是保留式网格模型：保存行/列轨道比例、间距（`setSpacing()`）以及成员的 `(行, 列, 行跨度, 列跨度)` 登记，按需计算归一化单元格矩形，窗口缩放后比例保持不变；`wspace()`/`hspace()` 返回保留的间距，宿主可据此持久化 `setSpacing()` 写入的值
    - `QwtFigure::enableGrid()` 创建并启用模型，`addAxes(plot, row, col, rowSpan, colSpan)` 与 `addGridItem()` 登记成员，`removeWidget()` 取消登记；原有的归一化坐标成员可与网格成员共存
    - `QwtFigureGridSplitter` 让分隔条可拖拽：`QwtFigure::setGridEditable(true)` 启用，它只拦截分隔条 ±4 像素窄带内的事件（`setHitWidth()` 可调），不使用覆盖整窗的蒙版，因此缩放、平移、拾取、悬停不受影响；光标切换为 `SplitHCursor`/`SplitVCursor` 并设置在鼠标实际所在的控件上（通常是画布），画布自身带有显式光标时也能正确显示；拖动只改变相邻两条轨道比例并受 `minimumTrackPixels()`（默认 40 像素）约束，拖动中暂停成员重绘，`Esc` 取消并恢复原比例。拖动期间 figure 抓取鼠标，松手事件总会回到分隔条——即使宿主之后在 canvas 上安装的过滤器消费了 move/release；鼠标抓取丢失（`UngrabMouse`）或窗口失活时按同样方式取消
    - `gridSizesChanged()` 汇报拖动中的比例；`gridSizesChangeFinished()` 只在松手且比例确实变化时发出一次，DA 层可据此为整次拖动压入一条撤销命令。3D（`QOpenGLWidget`）成员不会被拦截：3D 单元格的边界由相邻的 2D 绘图一侧负责命中
    - 在子绘图上按下鼠标（真实点击投递给其 canvas）即把它设为当前激活子图（`currentAxesChanged()`），且不消费事件。Qt 事件过滤器按安装的相反顺序调用（后装先调）：宿主自己的 canvas 过滤器应在 `setGridEditable(true)` 之前安装，或之后再次调用 `setGridEditable(true)`——对已启用的分隔条再次启用会重扫并重装其过滤器，排在宿主过滤器之前
    - `tests/figure_grid_test`、`tests/figure_grid_layout_test`、`tests/figure_grid_splitter_test` 覆盖轨道数学、布局集成与交互行为（命中带、只改目标方向、最小轨道 clamp、完成信号次数、Esc、重绘开关、带外放行、canvas 投递激活、画布光标、松手丢失兜底）
- **`QwtFigure::disableGrid()` 退出网格并保持成员的当前几何**
    - 退出保留式网格会把每个网格成员转成自由成员，其归一化矩形取自布局实际分配给它的几何，因此子绘图保持当前的位置和大小，不会跳动。当时处于隐藏状态的成员改为按其网格单元换算，因为它最后的像素几何可能早于窗口缩放；从未属于网格的自由成员不受影响，混合两类成员的 figure 退出后只剩自由成员
    - 轨道比例与间距会被丢弃、分隔条交互会关闭，因此退出网格不可逆：再次调用 `enableGrid()` 需要重新给出行列数，`setGridEditable(true)` 也要重新调用一次。没有网格的 figure 返回 `false` 且不做任何改动。回归测试：`tests/figure_grid_layout_test`（`testDisableGridKeepsGeometry`、`testDisableGridMixedMembers`、`testDisableGridIdempotent`）与 `tests/figure_grid_test`（`testDisableGrid`）
- **`examples/gallery/2D/figure`：可拖拽网格演示**
    - 工具栏新增「Grid layout (draggable)」动作，切换到 2x2 保留式网格（波形占顶行，下方两个分析图）并可拖动分隔条；切回时重建经典演示。网格可编辑期间禁用子图蒙版，避免它吞掉分隔条事件
- **`examples/gallery/2D/figureGrid`：保留式网格布局示例**
    - 专门的 3×3 演示，覆盖了模型的大部分能力：六个成员（四个单格绘图、一个跨两列的绘图、一个用 `addGridItem()` 登记的普通控件）、比例预设、`wspace`/`hspace` 与 `minimumTrackPixels` 实时控制、可调的分隔条命中宽度、由 `gridSizesChangeFinished()` 驱动的「一次拖动一条撤销命令」（撤销/重做动作与快捷键）、运行时移除并重新添加成员、用 `disableGrid()` 退出网格并重新进入。例子用 `findChild<>()` 取得分隔条，演示了不扩展 `QwtFigure` 公开接口也能调用 `setHitWidth()` 和 `hoverChanged()`
    - 成员默认自动对齐，dock 里的「Plot area alignment」分组可在运行时切换 `setGridAxisAlignment()`。示例数据刻意让效果可见：频谱图使用 Hz 刻度标签、趋势图带左图例、柱状图带右侧百分比坐标轴、散点图使用两行标题，不开启对齐时各成员绘图区的起点会明显不同
    - 支持无界面截图协议，`drag`（两次经分隔条的合成拖动）、`spacing` 与 `noalign`（关闭对齐）三个变体用于生成 `docs/assets/screenshots/figure-grid{,-drag,-spacing,-noalign}.png`
- **示例工具栏统一改用扁平 SVG 图标**
    - `examples/gallery/common/icons` 收录 24×24 描边线条图标，配色为两色（中性灰加强调蓝，与 `parasitePlot` 示例原有的图标一致），并提供可编入每个示例的 `icons.qrc`；设计规则、文件命名与用法记录在 `examples/gallery/common/icons/README.md`
    - 所有 2D 示例工具栏改用这套共享图标（导出、打印、缩放、保存、截图、清空、帮助、网格/旋转/镜像、样条叠加/闭合、figure 布局以及撤销/重做）；原先只有文字按钮的工具栏改为图标加文字（图标 20 像素），`bode`、`polardemo`、`realtime` 三个示例过时的 XPM 位图连同 `Pixmaps.h`/`*.xpm` 一并移除
    - 3D 示例工具栏保留纯图标按钮（工具栏已被下拉框占满），动作文字用作 tooltip；动画与运行开关按选中状态在播放/暂停图标之间切换。`figureGrid` 与 `downsample_demo` 也补上了其他图标化目标已有的 target 级 `AUTORCC` 属性

### 破坏性变更

- **3D 网格数据改为 `data[row][column]` 索引**
    - `Qwt3DSurface::loadFromData()`、`Qwt3DBar::setSamples()` 以及其他所有网格入口此前使用 `z[column][row]`（第一个下标是 x），这是 `QwtPlot3D` 的历史约定：持有行主序矩阵（`DataFrame`、NumPy、MATLAB、matplotlib 的 `plot_surface`）的调用者必须先转置，而未转置直接传入时只要列数与行数不等就会越界读取，导致调用方崩溃
    - 现在所有入口统一使用矩阵布局：`Qwt3DSurface::loadFromData()`（`double**` 与 `Triple**`）、`Qwt3DBar::setSamples()`（`double**` 与 `Qwt3DFunctionData`）、`Qwt3DFunctionData::z`、`Qwt3DParametricData::vertices`、`Qwt3DGridData`（`rows()` 为外层维度、`columns()` 为内层维度，顶点与法线均为 `[row][column]`）、`Qwt3DFunction::create()`/`Qwt3DParametricSurface::create()` 输出的行主序矩阵、`Qwt3DNativeReader` 以及曲面几何索引（`row * columns + column`）
    - 法线与周期缝合计算的物理量与此前一致——只有存储下标改变——因此为旧约定做过转置的代码现在直接传入矩阵即可。示例、测试（现在刻意使用非方阵）、基准程序与 3D 使用指南均已更新

### Bug 修复

- 旧的 `QwtFigure` 对齐内核（统一刻度 minimumExtent、edgeMargin 与 borderDist）被上述绘图区对齐取代：它会覆盖 `QwtPlot::updateAxisEdgeMargin()` 为寄生坐标轴维护的 edgeMargin；无法对齐由图例、颜色条或隐藏坐标轴造成的差异；成员离开分组后无法把内缩收缩回去（仍保留旧的最小 extent）；而且要求坐标轴可见。现在 `removeAxisAlignment()`/`clearAxisAlignment()` 会恢复自然绘图区，对齐在窗口缩放、成员变化和坐标轴范围变化后都能保持
- **保留式网格加固**
    - `QwtFigureGrid::setSpacing()` 现在拒绝 `(轨道数 - 1) * gap >= 1` 的间距（qWarning、保持原值、整条请求一起拒绝），不再让最后一个轨道被压成零尺寸；`dividers()` 把分隔条位置 clamp 到 `[0, 1]`，分隔条命中带不会跑到图外
    - `QwtFigureLayout` 改为对累计归一化位置的两个边分别取整，再由两条边求像素宽度，相邻单元的右边缘与下一单元左边缘落在同一像素，不再出现 1 像素缝（Y 方向同一规则）
    - 拖动分隔条时不再每次鼠标移动都整图布局两遍：分隔条直接依赖 `QwtFigure` 由 `QwtFigureGrid::sizesChanged()` 驱动的同步布局通道
    - 回归测试：`tests/figure_grid_test`（`testSpacingGetters`、`testSpacingUpperBoundRejected`、`testDividersWithinUnitRange`）、`tests/figure_grid_layout_test`（`testCumulativeEdgeRounding`）、`tests/figure_grid_splitter_test`（`testDragRelayoutsImmediately`）
- 修复非整数显示缩放（125%、150%、175%）下调整窗口宽度时，右侧轴线宽度在笔宽与两倍笔宽之间跳变的问题（例如笔宽 2 时在 2 与 4 个设备像素之间变化）：`QwtPlotCanvas` 的 backing store 尺寸为 `qRound( size * ratio )` 个设备像素，并在逻辑原点绘制；而 Qt 对绘制区域的两条边分别取整，画布覆盖的设备像素数取决于其位置，可能比 pixmap 多出一列/一行。画布是不透明的，没有任何绘制会覆盖这一列，它保留的是窗口的旧内容——通常就是缩放前紧贴画布的右侧轴线，于是轴线看起来变宽一倍。现在只要 painter 的设备变换是纯粹的等比缩放，backing store 就按画布实际覆盖的设备像素区域分配，并在设备坐标下 1:1 贴图；其他变换保持原有路径。整数缩放不受影响
- 回归测试：`tests/axis_corner_test` 新增 `testCanvasCoversDeviceFootprint()`，在 8 个亚像素偏移下渲染画布，检查覆盖区域内每个设备像素都被绘制、区域外不被绘制；CTest 额外以设备像素比 1.75 运行该套件
- 修复非整数显示缩放下、画布背景由样式表或圆角边框绘制时，backing store 右侧和底部边界出现透明条带的问题：pixmap 按画布的设备足迹分配，可能比控件逻辑矩形宽出不到一个设备像素，而样式表背景只覆盖逻辑矩形。该条带保持透明，1:1 贴图时按混合模式与窗口旧内容叠加——通常正是缩放前紧贴画布的右侧轴线，导致轴线看起来最多变宽两个设备像素，关闭右轴时则留下一条时隐时现的竖线。现在 pixmap 逻辑矩形之外的剩余列/行会用画布背景填充
- 回归测试：`tests/axis_corner_test` 新增 `testStyledCanvasCoversDeviceFootprint()`，即上述足迹测试的样式表背景版本
- 修复混合 DPI 桌面上 OpenGL 画布被放大并裁切的问题：`QwtPlotOpenGLCanvas::paintGL()` 用 `QwtPainter::devicePixelRatio( nullptr )` 决定 FBO 尺寸，而该函数返回所有屏幕中最大的设备像素比，不是画布所在屏幕的像素比。在 100% + 150% 的桌面上，位于 100% 屏幕的画布会按 1.5 倍创建 FBO，1:1 blit 到 `QOpenGLWidget` 帧缓冲后只剩绘图区左上部分并按 1.5 倍放大；现在改用画布的 `devicePixelRatioF()`。统一 DPI 的环境不受影响
- `QwtPlotOpenGLCanvas` 现在与 `QwtPlotCanvas` 使用相同的默认边框宽度（0，无可见边框）：`init()` 强制了 1 像素的 `QFrame::Box`，给 GL 画布增加了一圈光栅画布没有的内边框
- 修复非整数显示缩放下 OpenGL 画布 backing store 没有覆盖完整设备足迹的问题：FBO 为 `round( size * ratio )` 个设备像素，而画布背景只覆盖逻辑矩形，最后一列/行保留未初始化内容。Qt 6.12 的合成器在控件设备足迹比纹理窄 1 个设备像素时会重复纹理最后一列，于是该列表现为右侧时隐时现的 1-2 像素竖条。现在剩余列/行会用画布背景填充，与 `QwtPlotCanvas` 的 backing store 一致
- 修复 3D 标签文字出现重影的问题：每个标签此前会把文字在 pixmap 上绘制两遍，一遍画进作为 mask 的 1 位 `QBitmap`，一遍画彩色文字，而抗锯齿字形的单色 mask 栅格化结果与之不匹配，于是每个笔画都出现一个偏移 1 像素的重影（中文标题、刻度数字与轴标题都会出现）。现在改为把文字绘制一次到透明图像，由文字着色器采样其 alpha 通道，字形保留抗锯齿且不再需要 mask。标签四边形此前还落在非整数设备像素位置，双线性过滤会把每条字形边扩散到两个像素——这是重影的第二个来源；`convert2screen()` 现在把四边形吸附到设备像素网格，`draw()` 由吸附后的矩形重建四个角点，四边形始终正好覆盖 `width() × height()` 个设备像素。字母的下伸部分也不再被裁掉（此前 pixmap 高度取的是 `r.bottom()` 而不是 `r.height()`）
- 修复 `QwtFigureWidgetOverlay` 的方向键会取消遮罩的问题：`Qt::Key_Right`/`Key_Down` 落进了 `Qt::Key_Escape` 分支，用方向键移动选择时同时调用了 `cancel()` 并隐藏了遮罩。该缺陷由下面的 GCC `-Wall -Wextra` 检查发现
- 修复 3D 源码在 Qt 6.12 MinGW Release 构建中的三个警告：`QImage::mirrored()` 自 Qt 6.9 起废弃（Qt >= 6.9 用 `flipped(Qt::Vertical)`，更早版本仍用 `mirrored()`，因为 `flipped()` 在 6.9 之前不存在）；`operator*(const QMatrix4x4&, const QVector3D&)` 自 Qt 6.1 起废弃（`QMatrix4x4::map()` 在 Qt 5 同样可用）；`Qwt3DCellData`/`Qwt3DGridData` 的析构函数调用了虚函数 `clear()`（`clang-analyzer-optin.cplusplus.VirtualCall`）：`CellData` 只持有 vector，析构函数直接默认实现，`GridData` 改由新增的非虚 `releaseData()` 释放裸数组，构造函数中调用的 `setSize()` 也走这条路径

### 性能优化

- **未变化的 3D 标签不再重复栅格化**
    - `Qwt3DAxis::drawTicLabel()` 每帧都会重新设置每个刻度标签的字体、颜色与文本，`Qwt3DLabel::draw()` 每帧为每个标签创建并上传一次纹理，因此 3×21 个刻度标签的绘图大部分帧时间都花在完全没有变化的文字上。现在值未改变时 `setFont()`/`setString()`/`setColor()` 直接返回，`m_flagForUpdate` 只由真正的改动置位；文字纹理缓存在标签内，仅在文字图像、GL 上下文或屏幕 DPI 变化时重建。光栅化所用的 DPI 被记录并在 `draw()` 中比较，因为离屏 pixmap 会按主屏解析点值字体；GL 名字在其上下文不是当前上下文时丢弃。在 900×700 绘图、关闭 VSync 逐帧重绘下实测：每轴 21 个刻度标签 23.6 ms -> 8.4 ms，每轴 2 个 8.1 ms -> 4.2 ms，渲染结果逐像素一致
- **所有 3D 标签合并为一次图集绘制调用**
    - 每个标签此前仍要上传自己的四边形并发起自己的绘制调用，文字密集的绘图帧时间被逐标签的 GL 开销主导（900×700、每轴 101 个刻度标签的场景每帧 70 ms）。新增的 `Qwt3DTextBatch` 把标签图像打包进一张图集纹理，并在遍历 drawable 时收集屏幕对齐的四边形；`Qwt3DPlot` 在每个绘制阶段（场景与固定叠加层）末尾以一次绘制调用刷出批次，放不进图集的图像仍走逐标签纹理路径。图集按货架算法打包，保留每个标签的图章以免重复合成未变化的标签，装满后扩容并在下一帧重新打包；文字着色器改用逐顶点颜色取代 `uTextColor` uniform，颜色不同的标签也能共用一次调用，批次由 `Qwt3DRenderContext` 携带。矢量导出跳过刷出（`GL_FEEDBACK` 与着色器绘制混用属未定义行为，文字由 gl2ps 自行输出）。实测：303 个标签 70.1 ms -> 2.6 ms，63 个 21.3 ms -> 2.2 ms，6 个 7.7 ms -> 2.1 ms。输出仅在 14 个像素上不同——文字现在绘制在其重叠的轴线之上（批次在坐标系之后刷出）——矢量导出也不再包含逐标签纹理四边形产生的 NaN 多边形

### 构建

- `examples/bench/chartbench` 在 `qim/` 为空时于 configure 阶段自动拉取可选的 QIm 子模块：优先检出子模块固定的提交，发布包没有 `.git` 目录时退回浅克隆；下载失败（无网络、未安装 git）只会禁用 QIm 适配器，不会让 configure 失败。拉取过程不交互、带超时，且每个构建目录只尝试一次；可用 `CHARTBENCH_QIM_AUTOFETCH`、`CHARTBENCH_QIM_DIR`、`CHARTBENCH_QIM_URL`、`CHARTBENCH_QIM_FETCH_TIMEOUT`、`CHARTBENCH_QIM_FETCH_ATTEMPTED` 控制
- 修复 Qt 5 / MinGW 构建：两个 C++14 构造在 `CMAKE_CXX_STANDARD 11` 下编译失败。`QwtRoundF` 带有默认成员初始化器，在 C++11 中不再是聚合类型，改为显式构造函数而不是花括号初始化列表；`qwt3d_plot.cpp` 使用了 `std::make_unique`，改用项目的 C++11 回退 `qwt_make_unique`。`Qwt3DPlot::renderPixmap()` 未使用的 `w`/`h` 参数加了标记，开启 `-Wall` 后会报告这两个参数
- 修复 GCC 7.3 在 `-Wall -Wextra` 下报出的 28 个警告，除内置 gl2ps 代码中的两个之外全部处理：除上面提到的遮罩方向键缺陷外，`qwt3d_coordsys.cpp` 的 `left` 可能被未初始化读取（网格线颜色已烘焙进顶点缓冲，未使用的局部变量与 `lineColor` 参数一并移除），`qwt3d_autoscaler.cpp` 移除未使用且会写出两元素 vector 末尾的 `floor125()`，日期刻度引擎的静态函数 `qwtStepSize()` 改名为 `qwtDateStepSize()`——在合成后的单一翻译单元中它与 `QwtScaleArithmetic::qwtStepSize()` 同处一个 TU，调用会解析到错误的重载。其余为未使用变量/函数、成员初始化顺序，以及为刻意不用的参数加 `Q_UNUSED`
- `src-amalgamate/QwtPlot.{h,cpp}` 已为新增的 `QwtPlotLayout` 最小画布内缩 API、重写的 `QwtFigure` 坐标轴对齐、`QwtFigure::disableGrid()`、3D 标签批量绘制与 3D 网格索引变更重新生成，并以 `/bigobj` 按单一翻译单元编译验证

### 文档

- **figure 使用指南（中英）**：「保留式网格布局」章节重写——说明该功能的作用与适用场景，`QwtFigure`、`QwtFigureGrid`、`QwtFigureGridSplitter`、`QwtFigureLayout` 的职责划分（含类图），完整的模型 API 与归一化、间隙校验规则，分隔条交互，撤销实现，用 `disableGrid()` 退出网格，以及新示例与三张截图。7.x 新特性页、`plot-layout.md` 与展示页也补充了这个功能
    - 使用指南的「坐标轴对齐」一节（中英）改为介绍新机制（基于真实绘图区边缘而非刻度 extent，覆盖图例、寄生轴和隐藏坐标轴，网格自动对齐及其开关，手动分组的传递合并，生命周期触发点），并展示关闭对齐前后的 `figureGrid` 截图
- **示例工具栏梳理（`examples/TOOLBAR-ICONS.md`）**：记录哪些示例程序带工具栏、工具栏包含哪些按钮、每个按钮使用哪个图标，并指向图标集的设计规则与文档截图的重新生成方式；图标化工具栏的截图已刷新（`docs/assets/screenshots` 下 30 张）
- **3D 使用指南（中英）**：在各 `loadFromData()`/`setSamples()` 入口说明网格数据按 `data[row][column]` 索引（行对应 y 方向，列对应 x 方向），与 3D 曲面管线技术报告中的矩阵布局一致

## tag:v7.5.2 (2026-10-23)

### 新功能

- **`examples/gallery/2D/downsample_demo`：逐次绘制耗时与 123 万采样数据集**
    - GUI 对每次画布绘制计时（`TimedPlotCanvas::paintEvent`），在工具栏显示 `draw <ms> | <pts>`，切换数据集/算法/视图/绘制开关后即可看到对应开销；直接给 `replot()` 计时并不可靠，Qt 6 的 `QWidget::repaint()` 不保证同步送达绘制事件。批处理模式也会为每张图报告渲染耗时
    - 新增约 123 万采样点的第三组数据（比 "many" 高一个数量级），让降采样算法在"不降采样根本画不动"的数据规模上可测量
    - 映射点覆盖层改用与 `QwtPlotCurve::drawLines()` 相同的抗锯齿感知对齐规则，对齐策略改变后叠加点与曲线保持一致
- **`examples/gallery/2D/ticks_inside`：轴线笔宽控件**
    - 新增 "Backbone Pen Width" 分组中的 `QDoubleSpinBox`（0.5 .. 3.0，单位为设备像素），对四条轴调用 `QwtAbstractScaleDraw::setPenWidthF()`，可在任意显示缩放下交互验证设备像素笔宽契约与角点闭合

### Bug 修复

- 修复抗锯齿曲线被吸附到设备像素网格的问题：只要绘制引擎是光栅引擎，`drawLines()`/`drawDots()` 就无条件启用 `RoundPoints`，而把映射顶点吸附到整数像素后再交给抗锯齿光栅器，会破坏它所需的亚像素几何——密集的抗锯齿曲线在缓坡上渲染出可见的阶梯。现在标志以 `QwtPainter::roundingAlignment(painter)` 为基础、再与 `!QPainter::Antialiasing` 绑定：非抗锯齿光栅、PDF/SVG 与带变换的 painter 保持原有行为；`legendIcon()` 只在图标以非抗锯齿方式记录时吸附；`WeedOutIntermediatePoints` 不再要求 `RoundPoints`（四边形抽稀路径内部自行取整到设备像素），`FilterPointsAggressive` 在抗锯齿下仍然可用。实测效果记录在像素吸附技术报告第 7 节
- 修复刻度笔宽被乘以设备像素比的问题：200% 缩放下 `setPenWidthF(1.0)` 会把轴线与刻度画成 2 个设备像素宽，违背设备像素对齐刻度渲染的细线承诺，同一设置在 150% 与 200% 屏幕上看起来也不同。现在笔宽取整为整数设备像素且不乘设备像素比，1.0（以及 0.0）在任意缩放下都是 1 设备像素细线；刻度长度仍从逻辑像素换算
- 修复 HiDPI 下坐标轴角点方块无法闭合的问题：左/上轴线带的内缘（画布侧）取的是刻度位置所在逻辑像素的第一个设备像素，导致轴线带距离它所框的画布边 `dpr - 1` 个设备像素；角点 miter 又只是把轴线在刻度末端之外硬编码延伸 1 像素——只有当边框距离、笔宽与设备像素比恰好对齐时才能对上垂直轴线，线宽大于 1 时外角留下 `( pw - 1 ) x ( pw - 1 )` 设备像素的缺口。现在背离画布延伸的轴线带内缘取其逻辑像素的最后一个设备像素，`QwtScaleWidget::draw()` 计算垂直轴线带的真实设备位置（`QwtScaleDraw::setCornerTargets()`），miter 延伸到紧邻画布的轴线带外缘而不是猜测值，边界刻度仍吸附到其内缘；轴线恰好终止于该带而不是与自身刻度跨度取最小/最大——后者在设备像素比大于 1 时会让跨度的第一个设备像素伸出带外，在左侧两角留下 1 像素毛刺。吸附的边界刻度把厚度对齐到所在带的跨度，偶数线宽下不再偏出 1 设备像素；寄生轴堆叠在更外侧的轴带不会被跨越，轴线不会贯穿整组轴带
- 修复刻度朝内（`QwtPlot::TickInside`）不遵守轴线与外侧刻度设备像素规则的问题：此前按 `penWidthF()` 逻辑像素宽的 QPen 描边，设备像素比 2 时线宽 2 会画出 4 个设备像素、而轴线只有 2 个；像素比 1 时 1.5 这类小数线宽还会因刻度的亚像素位置不同而分别栅格化为 1 或 2 个像素。新增的 `QwtScaleDraw::drawTicksInside()` 改以设备像素对齐的矩形绘制，任意像素比下厚度都是 `qMax( 1, round( penWidthF ) )` 个设备像素，并从朝向轴线色带的画布边缘开始；选中状态的线宽增量提取为 `QwtAbstractScaleDraw::effectivePenWidthF()`，内外刻度与轴线共用
- 修复轴线 miter 在画布角上被裁剪的问题：只要边框距离不够远——最典型的是最外侧主刻度远离刻度端点、边界距离提示塌缩为 0——轴 widget 就紧贴刻度结束，miter 落在 widget 矩形之外被 paintEvent 裁掉，任意设备像素比下垂直轴线之间都留下 1 逻辑像素的缺口。`QwtPlot::doLayout()` 现在按 widget 边界到垂直轴线带的间隙，把每个可见轴 widget 向共享角点扩展（新增 `qwt_scale_corner.h/.cpp` 辅助函数），在共享画布的整个绘图族（含寄生轴）上统一解算角点，并把扩展量吸收进 `layoutScale()` 使用的边框距离，刻度的位置、长度以及画布与刻度的对齐完全不变；`QwtPlotRenderer` 按自身布局设置同样的状态而不是依赖 widget 几何，导出结果确定且与屏幕一致。预留像素不参与由内容矩形派生的几何计算（新增 `scaleContentsRect()`），色条、内置标题与 `scaleRect()` 保持刻度的实际范围而不会随预留一起变长
- 修复轴边框距离滞后一轮布局的问题：`activate()` 读取已存储的边框距离，而提示值要等几何应用后才稳定，因此新绘图的首轮布局使用默认 widget 尺寸的刻度映射，下一轮激活只修正距离却不重新应用矩形——widget 保留过渡尺寸、刻度跨度偏离画布。`doLayout()` 现在在边框距离仍在变化时重复激活与轴几何处理（最多三轮）；由于角点预留会扩展轴 widget，而 Qt 对隐藏 widget 会推迟 resize 事件，预留后还会显式调用 `layoutScale()`，从未显示过就被 grab 的绘图也能收敛，不再保留过渡几何
- 修复 `QwtPlot::replot()` 之后轴 widget 仍显示旧刻度绘制的问题：replot 只重绘画布，轴 widget 仅作为布局变化的副作用才重绘，因此不改变布局的运行时修改——尤其是 `QwtAbstractScaleDraw::setPenWidthF()`——要等到下一次布局驱动的重绘才可见（真实 200% 缩放下实测：新线宽要等一个无关复选框切换刻度方向后才出现）。replot() 现在会为每个可见轴 widget 调度一次重绘。该缺陷是在 200% 真实缩放下用 `examples/gallery/2D/ticks_inside` 新增的线宽选项在屏幕上验证角点修复时发现的
- 回归测试：`tests/axis_corner_test` 改为逐 widget 合成夹具——每个 widget 单独渲染，合成时像屏幕一样在 widget 边界裁剪——覆盖 HiDPI 问题报告中的刻度朝内贴边配置（边框距离提示塌缩为 0）、`setPenWidthF()` 的设备像素契约、`alignCanvasToScales`/画布边距/画布边框宽度/固定画布尺寸的 72 组矩阵、导出确定性（两次导出之间在屏幕绘制不得改变一个字节）、寄生绘图角点，以及笔宽 1/2/3、设备像素比 1 与 2 下完整的角点方块。CTest 按像素比各跑一次（在构造 `QApplication` 前设置 `QT_SCALE_FACTOR` 为 1.0 与 2.0），像素比不为 1 时的 QSKIP 已移除

### 构建

- 修复 `ctest --test-dir build` 找不到测试的问题：此前只有测试子目录调用 `enable_testing()`，生成的 `CTestTestfile.cmake` 从构建根不可达，CI 的测试步骤实际上什么都没跑。现在在添加 tests 目录之前调用 `enable_testing()`
- 修复 Gitee release 同步工作流：创建 release 时传入 `target_commitish`，分支推送改用抓取到的远程跟踪引用，release 事件（detached HEAD、无本地分支）与手动 `workflow_dispatch` 都能同步 `master`/`dev` 并附加合成文件
- amalgamate 模板加入新增的 `qwt_scale_corner.h/.cpp`，重新生成 `src-amalgamate/QwtPlot.{h,cpp}`，并以 `/bigobj` 按单一翻译单元编译验证

### 文档

- **像素吸附技术报告新增第 7 节**（`docs/tech-report/point-mapper-rounding.md`，中英）：解释 Qwt 6.2 基线为何会吸附（`roundingAlignment` 默认为 true，`isAligning()` 只检查绘制引擎与变换、从不检查 `QPainter::Antialiasing`，所以抗锯齿画布上 `drawLines()` 仍会启用 `RoundPoints`），并记录 QWT 7 的修复：7.x 的降采样族保留亚像素坐标，v7.5.1 之后的策略只在非抗锯齿 painter 下于 `drawLines()`/`drawDots()`/`legendIcon()` 吸附，`WeedOutIntermediatePoints` 与之解耦。实测效果：密集峰肩混合比从 0.284 变为 0.5470（与 `--noround` 一致），稀疏数据保持 0.568，激进路径仍把 199,751 个顶点压缩到 7,384 个
- **README（中英）同步并补充 3D 模块**：Qwt 7.0 标题改为 Qwt 7，修正 CMake/qmake 措辞，加入实时 3D 瀑布截图，扩写 3D 章节（Plot + Item 架构、内置 item、最小曲面示例、滑动窗口瀑布 API、交互/导出与 `QwtFigure` 集成），更新 3D 画廊（qwtplot3d、bar3D、line3D、waterfall3D、figureSurface3D），统一表头，文档链接指向当前的中英文页面结构，示例路径更新为 `examples/gallery/2D`/`examples/gallery/3D`，降采样列表更新为当前六种过滤器并提及 `BreakAtNan`
- **文档风格整理**：落地页与简介改为平实的技术叙述；使用指南（2D、3D、通用、入门，中英）中的勾选/加粗特性模板改为普通条目或段落，移除宣传性措辞并修正 panner 类名；开发指南与构建指南去掉文档定义式开头与勾选列表；技术报告摘要收紧，推导、代码、表格、图与基准数据保持不变；风格指南本身改为明确反对 AI 腔（直接主语、无元介绍、无宣传形容词、不滥用加粗、无 emoji、少用破折号、不复述结论）

## tag:v7.5.1 (2026-10-19)

### 新功能

- **自适应列降采样（`QwtPlotCurve::FilterPointsAdaptive`）**
    - 新增 `QwtPointMapper::AdaptiveColumnReduce` 模式：面向过采样平滑曲线（例如每个峰有大量采样点的光谱）的单遍 O(n) 降采样，所有像素量均按设备像素计算
    - 密度门限：每个设备像素列不超过 2 个可见样本时按 1:1 映射，放大后总能恢复完整精度
    - 超过门限时按设备像素列聚类；簇内保留首样本、每个与上一个保留样本的映射 y 相差至少 1 设备像素的样本以及末样本——保持原始顺序与真实亚像素坐标，斜坡仍是斜坡，不会出现逐列 min/max 包络那种 1 像素阶梯
    - 若某列的保留点数将超过 `4 + 该列 y 跨度（设备像素）`（仅高频噪声会触发），退化为有序的 first/min/max/last 四元组。与原曲线的偏差垂直方向不超过 1 设备像素、水平方向不超过 1 列
    - 优先级高于所有其他降采样标志；默认绘制属性仍为 `ClipPolygons | FilterPointsLTTB`
- **新增示例 `examples/gallery/2D/downsample_demo`**
    - 渲染密集与稀疏两条合成光谱曲线，运行时切换降采样算法：none、`FilterPoints`、`FilterPointsAggressive`、`FilterPointsPixel`、`FilterPointsLTTB`、`FilterPointsMinMaxLTTB`、`FilterPointsAdaptive`
    - `--batch [dir]` 将每种数据集/算法/视图组合离屏渲染为 PNG 并报告映射点数，`--dots` 标出每个保留顶点，`--noround`/`--nosplit` 切换 `QwtPainter::roundingAlignment()`/`polylineSplitting()`，`--dpr` 按指定设备像素比渲染——像素吸附测量的对照工具

### Bug 修复

- 修复 `QwtPointMapper` 的像素量按逻辑像素而非设备像素计算的问题：LTTB/MinMax 降采样的桶数、像素列传的列数以及 `RoundPoints` 的量化步长都忽略了 `devicePixelRatio()`，在 HiDPI 绘制设备上降采样丢失设备分辨率、取整又把折线吸附到 `devicePixelRatio()` 个设备像素的台阶（陡峭曲线段表现为阶梯）。新增 `setDevicePixelRatio()`/`devicePixelRatio()`；`QwtPlotCurve::drawLines()`、`drawDots()`、`drawSymbols()` 传入绘制设备的 `QwtPainter::devicePixelRatio()`，映射坐标仍保持绘制坐标。比值为 1.0 时行为不变（实测逐字节相同的渲染结果）

### 构建

- 修复 MSVC 下 `examples/staticExample` 因“number of sections exceeded object file format limit”构建失败的问题：该目标增加 `/bigobj`
- 修复 Gitee release 同步工作流：release 事件以 detached HEAD 检出 tag，本地不存在 `master`/`dev`，分支推送报 `src refspec master does not match any`，Gitee release 与合成文件附件都没有创建。现在先物化分支引用，支持带 tag 的手动运行（`workflow_dispatch`），并复用已存在的同 tag release 而不是在创建时失败

### 文档

- **新增技术报告《曲线管线中的像素吸附》（`docs/tech-report/point-mapper-rounding.md`，中英）**：形式化 `QwtPointMapper::RoundPoints`，实测吸附会把平滑密集折线的 99.9 % 变成严格的水平/垂直线段（关闭时为 0 %），并量化渲染图像中的抗锯齿混合比例（密集峰肩 0.547 → 0.284，稀疏峰保持 0.568），同时给出 100 万采样点下各降采样路径的开销
- **新增使用指南《曲线像素对齐》（`docs/use-guide/2d/downsampling-pixel-align.md`，中英）**：症状、背后的全局开关、屏幕/导出/像素精确渲染各自的一行设置，以及用 `downsample_demo` 复现对比的操作；渲染性能指南已加入链接

## tag:v7.5.0 (2026-10-14)

### 新功能

- **曲线真 LTTB 降采样（FilterPointsLTTB 重做）**
    - `FilterPointsLTTB` 现在实现真正的 Largest-Triangle-Three-Buckets 算法（新增 `QwtPointMapper::LTTBReduce` 标志、`qwtLttbReduce()`）：可见数据被分成 4 × 画布宽度个等量桶，每桶保留与「上一个已选点和下一桶均值」构成最大三角形面积的样本；首尾样本永远保留
    - 窄高斯峰保持形状、不再塌缩成竖线；激活阈值（可见采样 > 4 × 画布宽度）与输出预算（约每像素列 4 个点）与原 MinMax 桶算法一致
    - MinMax 桶算法移至新增的 `FilterPointsMinMaxLTTB` 绘制属性 —— 它就是 v7.3.2 - v7.4.2 中 `FilterPointsLTTB` 的原有行为
    - 分发优先级：`PixelColumnReduce` > `LTTBReduce` > `MinMaxReduce` > `WeedOutIntermediatePoints` > `WeedOutPoints`；默认值仍为 `ClipPolygons | FilterPointsLTTB`（现在是保形的真 LTTB）
    - 回归测试：`tests/downsampling_test`；`examples/bench/renderbench` 新增 `FilterPointsMinMaxLTTB` 基准模式
- **3D 瀑布图 item（Qwt3DWaterfall）**
    - 新增 `Qwt3DPlotItem`：把一维轨迹序列（频谱、色谱……）沿深度轴堆叠绘制，内置滑动窗口——`pushTrace()` 追加最新轨迹并丢弃最旧轨迹，用户无需自己管理窗口或深度编号
    - 坐标轴遵循模块约定（数值轴朝上，与 `Qwt3DSurface` 一致）：x = bin 值、y = 轨迹在窗口中的位置（深度）、z = 幅度；`Qwt3DTextScale` 放在深度轴上
    - 轨迹的深度坐标即槽位索引，hull 的 z 范围单调增长到 `[0, traceCapacity()-1]` 后保持稳定 —— 实时瀑布不会出现逐帧深度轴自动缩放抖动
    - 四种几何样式：`Ribbon`（填充帘幕，默认）、`RibbonMesh`（帘幕 + 描边，描边固定在填充之后绘制）、`Wireframe`、`Tube`（带光照，与 `Qwt3DLine::Tube` 同一构造方式）
    - 三种上色模式：`ByDepth`（默认）、`ByAmplitude`（按采样值上色）、`Solid`；`setColorRange()` 固定色域让实时幅度颜色稳定；基线、不透明度与描边可调；一个 item 只向图例贡献一条渐变
    - 新增示例 `examples/gallery/3D/waterfall3D`：上图 2D 实时频谱 + 峰值保持，下图 3D 滑动窗口瀑布，两图喂同一帧；工具栏可切换窗口大小/样式/配色/上色模式/不透明度；自动化参数 `--screenshot`、`--selftest`、`--fps`（64 条 × 256 bin、双视图同时刷新实测 51.8 fps）
    - 新增使用指南《3D瀑布图》（中英双语，含截图）；RTTI 值 `Rtti_Plot3DWaterfall = 1004`；`Qwt3DTheme::applyToItem()` 新增分支；classincludes 转发头
- **Qwt3DTextScale：深度轴用户自定义刻度文字**
    - 主刻度标签来自字符串列表的线性 scale，瀑布深度轴可以显示 "-63"、"-48"、……、"0"（距当前帧数）而不是原始数字；越界下标回退为数字标签
- **Qwt3DColorMapColor：可选取色坐标轴**
    - 新增 `Qwt3DColorSource` 枚举（`ColorFromX`/`ColorFromY`/`ColorFromZ`）与 `setSourceAxis()`/`sourceAxis()`；活动范围作用于所选轴。默认 `ColorFromZ` 保持既有 surface/bar/line 渲染逐像素不变；`ColorFromY` 支撑幅度上色。`Qwt3DWaterfall::setColorMode()` 会自动切换 functor 的取色轴
- **Qwt3DPlot：可配置的鼠标视图交互**
    - `setMouseSpeed()`/`mouseSpeed()` 设置拖动速度（每屏旋转圈数、拖动缩放的指数增益、拖动平移的世界单位）；默认值为 (0.5, 5, 2)，即每屏半圈，与 matplotlib 的 3D 旋转灵敏度一致
    - `setRollMouse()`/`rollMouse()` 为 Y 轴旋转（翻滚，普通左键拖动唯一到不了的角度）增加一个手势；默认绑在鼠标中键上，Shift + 左键的原有绑定继续可用
- **曲线渲染的缺口语义（`QwtPlotCurve::BreakAtNan`）**
    - 新增曲线属性：把 NaN/Inf 样本渲染为缺口而非桥接——`Lines` 与 `Steps` 风格下，每个连续有限样本段渲染为独立折线，缺口保持空白（matplotlib 行为）。默认关闭；不开启时缺口照旧以桥接弦跨越
    - 每段独立平滑、拟合、裁剪与填充——平滑核与填充区域都不跨缺口，每段填充独立闭合到基线；降采样预算按段分配。`Dots`/`Sticks` 不受影响（逐样本风格本来就缺口空白）
    - 有限段扫描在每次数据变更时只做一次并缓存（经 `dataChanged()` 失效，与序列 boundingRect 缓存同生命周期），交互式重绘不重复支付 O(n) 扫描
    - 《NaN 数据处理》使用指南（中英）已补充说明；渲染语义与桥接弦的定量测量见 `docs/zh/tech-report/nan-rendering.md`

### Bug 修复

- 修复降采样破坏窄峰视觉形状且无视抗锯齿的问题：默认的 `FilterPointsLTTB`（MinMax 桶，v7.3.2 - v7.4.2）每桶只保留 y 最小/最大的样本，采样点数超过桶容量的峰塌缩成平顶竖线、峰肩全部丢失；且所有降采样路径无视 `RoundPoints` 标志、把映射坐标强制取整到整数像素 —— 开不开抗锯齿画面毫无差别。现在两个降采样算法都遵循 `RoundPoints`（画布不按整数对齐时保留亚像素精度，含低于阈值的回退路径），默认降采样改为保峰形的真 LTTB。回归测试：`tests/downsampling_test`
- 修复单文件合成构建（`src-amalgamate`，`examples/staticExample` 使用）自 3D 瀑布图合入后无法链接的问题：amalgamate 模板从未列入 `qwt3d_waterfall.h/.cpp`，导致 `Qwt3DTheme::applyToItem()` 引用的 `Qwt3DWaterfall` setter 在合成文件内没有定义。已更新模板并重新生成 `src-amalgamate`；同时把 `qwt3d_waterfall.cpp` 中重复的文件级 `clampf()` 辅助函数改名为 `clampFloat()`，使单一翻译单元可以通过编译。另移除 `tests/flat_style_test` 中仅 Qt5 可用的 `QwtPlotGLCanvas` 包含——它在 Qt6 下因不存在 `<qgl.h>` 而编译失败
- 修复坐标轴主线在画布四角不相交、以及 HiDPI 缩放下轴线/刻度线宽度不一致的问题：`QwtScaleDraw` 现在把主线与刻度绘制为设备像素对齐的填充矩形（笔宽截断为整数设备像素，`setPenWidthF(1.0)` 在任意设备像素比下都是 1 像素细线），刻度恰好止于主线内缘而不再与主线交叉；位于刻度范围端点的刻度吸附到垂直轴的主线上，角上不再残留端点刻度与垂直轴线之间 1 像素的台阶；新增 `QwtScaleDraw::setCornerMiter()` 标志——由 `QwtScaleWidget` 按垂直轴的可见性设置——把每条主线向共享的画布角延伸一个笔宽，互相垂直的主线因此交成干净的 L 形，而不是对角台阶（分数缩放下甚至是彻底的缺口）。回归测试：`tests/axis_corner_test`
- 修复 `Qwt3DPlot::attach()` 不重算场景的问题：若数据在 `attach()` 之前装载、且中间没有调用任何 setter（因此未触发 `itemChanged()`），plot 的 hull 停留在 (0,0,0)-(0,0,0)，画面全白且无任何警告。z 排序 + hull 并集 + 坐标系更新被抽取为私有 `recalculateScene()`，`attach()` 与 `detach()` 现在也会调用，detach 后 hull 同步收缩。已加回归测试（`tests/waterfall_test`）
- 修复派生 `Qwt3DScale` 在 `Qwt3DAxis::setScale()` 内被切片的问题：`Qwt3DClonePtr` 赋值经 `clone()` 克隆，未 override `clone()` 的派生 scale 的自定义 `ticLabel()` 静默失效（实测逐像素零差异）。`Qwt3DTextScale` 已 override；`Qwt3DLinearScale` 新增 protected `copyLinearScaleState()` 供派生类复制 autoscaler 状态
- 修复 `Qwt3DWaterfall::pushTrace()` 对短轨迹的越界读取：入帧按已建立的 bin 宽度装填（超长截断、过短零填充）
- 修复 3D 轴标题在实时绘图上不显示的问题：`Qwt3DCoordinateSystem::destroy()`（`init()` 每次重建坐标系时调用）会清空所有轴的标签字符串，且标题绘制默认关闭、必须另行调用 `setLabel(true)`。现在 `setLabelString()` 设置非空标题即启用绘制，`init()`/`destroy()` 不再清除标题；新增 `Qwt3DAxis::label()` 暴露绘制开关
- 修复 `Qwt3DCoordinateSystem::init()` 每次重建时把所有轴的 scale 重置为 `LINEARSCALE`：对 hull 逐帧变化的 item（实时瀑布），用户设置的 `Qwt3DTextScale` 会被静默丢弃、深度轴回退为数字标签。现在 `init()` 只重建几何，并新增 `Qwt3DAxis::scale()` 暴露当前 scale
- 修复 `Qwt3DWaterfall::Tube` 融合成一整块并拖垮帧率的问题：扫掠半径原先在数据空间各向同性，在各向异性视图缩放下相邻轨迹互相重叠、截面被拉成板状，且每帧重建每条轨迹的全部环站。现在半径按各轴 hull 范围取比例（视图空间正圆、上限为半个槽位间距），密集轨迹降采样到 ≤129 个环站（128 条 × 256 bin 实测 17 → 62 fps）
- 修复 3D 视图旋转过快且被取整成整度的问题：鼠标/键盘处理函数保存的是 `int(round(angle)) % 360`，慢速拖动的小数角度被永久丢弃（2000 px 宽的控件上 1 px 只有 0.09°，画面完全不动），角度还会跑出规范区间；拖满整个控件的增益高达 3 整圈（实测 200 px → 220°）。现在角度以 double 保存并折入 [0, 360)，默认增益改为每屏半圈（同一拖动实测 36°）。回归测试：`tests/plot3d_rotation_test`
- 修复 MinMax 桶降采样（`FilterPointsMinMaxLTTB`，即 v7.5.0 重做前的 `FilterPointsLTTB`）对含非有限坐标的数据产出伪顶点的问题：原始指针快速路径的预扫描只用 `isnan` 检查 y 值，x 为 NaN 的样本可能胜出桶极值并经 `qRound(NaN) == 0` 映射为伪顶点（钉在画布左缘的伪尖峰）；±Inf 的 y 值也能穿过预扫描进入 SIMD 路径，产出 `INT_MIN` 像素坐标。现在预扫描以 `!isfinite` 拦截非有限 y 值；SIMD 路径对每桶胜出样本的 x 做后置校验，命中桶改用标量循环重算；标量循环跳过 x/y 非有限的样本——原始指针路径与通用 `sample()` 路径语义对齐。仅 y 数据的索引系列（无原始 x 指针）不受影响。预扫描刻意保持只查 y：实测同时扫描 x 会使 1M 干净点的帧时间回归 +11%（额外内存流量），最终方案实测回归 +1.7%（噪声带内）。回归测试：`tests/nan_curve_test`
- 修复 `qwtToPolylineFiltered`（`FilterPoints`/`WeedOutPoints` 映射路径）对全 NaN 输入返回含 NaN 坐标的单顶点多边形的问题：首非 NaN 扫描停在最后一个样本并无条件将其写入。现在全 NaN 区间返回空多边形（与 Quad 路径的早退一致），调用方"空多边形 = 无数据"的约定恢复。回归测试：`tests/nan_curve_test`

- 修复 `QwtBoxStatisticsCalculator` 的 Percentile 须线水平互换：`whiskerLower` 取第 (100−c) 百分位、`whiskerUpper` 取第 c 百分位，系数 <50 时 wl > wu、样本无效且全部数据被计为离群点（技术报告回归用例 64/64）。现在水平跟随系数（c 为尾部百分比，如 5 表示第 5/95 百分位），`QwtBoxSample` 新增 `mean` 字段并由统计器填入，`QwtPlotBoxChart` 的均值标记画在该字段上（原先重复绘制中位数），同时移除无任何消费方的实例接口（`setWhiskerMethod()`/`setWhiskerCoefficient()`）。新增 `tests/box_statistics_test`
- 修复 `QwtClipper::clipCircle` 在竖直切线上把上方点映到 `3*pi/2`（与 `qwtPolar2Pos` 及自身非竖直分支相反），圆心恰在矩形竖直边线上时多返回 π；扫描同时按小角度容差合并重合切割点（圆过矩形角点时相邻两边各报一次、坐标差几个 ulp），并对每个角度区段独立判定，消除“整圆 vs 零长弧”的 1 ulp 依赖与单位切割点下 `angles[1]` 的越界读。新增 `tests/clipper_test`（定向用例 + 暴力对照）
- 修复 gl2ps 矢量导出的曲面颜色未定义问题：feedback 缓冲记录的是固定功能顶点色，而 GLSL 渲染路径从不写入（原始测量机上填充全部 alpha=0、曲面不可见，其他机器上是与数据无关的颜色）。`Qwt3DSurface`、坐标系网格/轴线与颜色图例在反馈回放时改用即时模式显式提交逐顶点颜色，`Qwt3DPlot::isVectorExportActive()` 由 GL 渲染模式判定，PDF/SVG 导出因此携带数据颜色。新增 `tests/plot3d_vector_export_test` 与 `surface_export_check.cpp` 探针
- 修复 Qwt3DIO 格式注册表大小写敏感：光栅格式键是 `QImageWriter` 的小写名，`savePixmap(file, "PNG")` 静默失败（官方 3D 示例即踩中）。查表、注册与 `saveVector`/`savePixmap` 的格式判定改为大小写不敏感，未注册格式给出 qWarning 警告，示例按文件后缀推导格式。新增 `tests/plot3d_io_test`
- 修复 3D 光照与材质参数被丢弃：`setLightComponent()`/`setMaterialComponent()`/`setShininess()` 现在真正存值，`Qwt3DSurface` 把它们上传为着色器 uniform（光源位置由 `setLightRotation` 推导、ambient/diffuse/specular 逐分量、shininess）；默认值与原先的硬编码逐像素一致，`illuminate()`/`blowout()` 切换唯一那盏灯，5 种主题光照预设因此产生不同效果。新增 getter 与 `tests/plot3d_lighting_test`
- 修复 matplotlib 来源的 colormap 预设色标为手工近似的问题：`inferno`/`magma`/`turbo` 的色标被压缩在前 ~70% 参考曲线上再铺满全区间，`viridis`/`cividis` 最大偏离 17 ΔE00。色标现按 matplotlib 官方 256 级表在预设位置采样（生成脚本 `docs/assets/algorithms/colormap_stops_gen.py`）：色标偏差 0.000、整带偏差 0.445–1.380 ΔE00，`inferno`/`magma` 分级升到 A
- 修复 `QwtScaleDiv::setTicks()` 存入重复刻度值（日期引擎 `qRound(i*minStep)` 塌缩）与 `QwtAbstractScaleDraw::draw()` 重复绘制重合刻度：刻度列表排序去重，与更长刻度类型同值的刻度被跳过，每个位置只画一次且保留最长长度。新增 `tests/scale_draw_test`
- 修复两处与实现不符的注释：`QwtColorMapPreset::presetFromName()` 如实说明未知名回退 Viridis（实现从未返回 −1），`Qwt3DSurface::setResolution()` 如实说明索引步进加全量重建/重上传
- 性能：AVX2 argmin/argmax 内核移入独立编译单元并由 CMake 以 `/arch:AVX2`（MSVC）/ `-mavx2`（GCC/Clang）编译（`qwt_simd_argminmax_avx2.cpp`）。按 x86-64 基线编译时其 256-bit 尾声混入 legacy SSE 且返回时上半 YMM 状态为脏——实测单次调用固定开销 446 ns（n=16），且同线程紧随其后的标量代码慢 16 倍；拆分后单次调用降到 13.5 ns、流式惩罚消失、MinMax 桶判据从约 481 个元素塌缩到 4–8 个。派发方仍在 CPUID 判定后才调用；amalgamate 构建照旧内联该文件
### 文档

- **新增基准示例 `examples/bench/chartbench` 与四库绘图性能对比报告**：该示例用同一套协议驱动 Qwt、仓库内的 QCustomPlot 2.1.0 与 Qt Charts，并以 git submodule 方式引入 QIm；八个测量维度（点数、曲线数、画布尺寸、数据交接 vs 重绘、降采样、帧时间分布、进程内存、启动开销）加图像导出，每个库与后端一对 CSV，另有驱动脚本跑完整个矩阵。协议本身即是结论的一部分——`QOpenGLWidget` 会把普通 `repaint()` 推迟到 Qt 的合成阶段，因此报告记录了改走 `makeCurrent()`/`paintGL()`/`glFinish()` 的做法（朴素协议会把 10 万点曲线测成 0.004 ms），QCustomPlot 副本带有上游 2.1.1 同样采用的 Qt 6 `Q_MOC_RUN`/`Q_NAMESPACE` 最小修复。17 张图与 14 张表由 `docs/assets/bench/chartbench_experiment.py` 从原始 CSV 重新生成；Qt Charts 的 OpenGL 序列路径作为实测阴性结果报告（帧缓冲中无曲线像素）

## tag:v7.4.2 (2026-10-10)

### 新功能

- **曲线渲染平滑**
    - `QwtPlotCurve` 新增 `SmoothAlgorithm` 枚举（`NoSmoothing`/`GaussianSmoothing`/`SavitzkyGolaySmoothing`），配套 `setSmoothAlgorithm()`、`setSmoothWindow()`、`setSmoothPolynomialOrder()` 与 `setSmoothPreserveThreshold()`
    - 两种算法都是作用于降采样并换算到绘制坐标之后的折线的低通滤波器——只修改 y 坐标，所有特征的水平位置保持精确
    - 默认开启的非线性特征保护步骤让显著的峰、谷保持原始位置与高度：像素级噪声带收敛为干净的线，数据不失真
    - 仅对 `QwtPlotCurve::Lines` 生效（含填充曲线），可与 `Fitted` 属性组合使用
    - 新增示例 `examples/gallery/2D/curvesmoothing`：100,000 点带随机抖动频谱，左图为默认渲染、右图为平滑后效果，可运行时切换算法/窗口/阶数/阈值并做 replot 基准测试
    - 新增使用指南《曲线渲染平滑》（中英双语，含截图）

### Bug 修复

- 修复绘图首次绘制时坐标轴轴线错位或不显示的问题 — 用户反馈的两个症状：x 轴最左边一小段没有画出来（x/y 轴线在左下角不相交，直到刷新坐标轴参数后才恢复），以及整条轴线在下次更新绘图前不可见。根因：布局用上一轮存储的 borderDist 摆放 scale widget，而轴线绘制用的是实时计算值；收敛所依赖的补偿性重布局由异步 `LayoutRequest` 驱动，在首次显示时序中经常缺失或迟到。本次修复让"摆放"与"绘制"在一轮布局内使用同一个 borderDist，并保证首帧绘制前一定完成一次布局：
    - `QwtPlotLayoutEngine` 的 `LayoutData::ScaleData::init()` 改用 `qMax(getBorderDistHint(), borderDist)` —— 与 `QwtScaleWidget::layoutScale()` 绘制所用的值完全同源 —— 不再读取过期的存储值，从源头消除滞后一轮的问题
    - `QwtPlot::doLayout()` 在 scale 矩形未变化时也刷新轴的 borderDist（刻度标签内容、格式或字体的变化会改变 hint 但不影响几何）
    - `QwtPlot::event()` 在 `PolishRequest` 的 replot 之后执行一次 `updateLayout()`，保证首帧绘制总是使用以最终字体和刻度划分计算的布局（仅在首次显示多一次布局，稳态无额外开销）
    - `QwtScaleWidget::changeEvent()` 处理 `FontChange`/`ApplicationFontChange`，并在 `LocaleChange` 时重排：字体变化不再导致 extent/borderDist 过期且不重绘
    - `QwtScaleWidget::setMinBorderDist()` 与其它几何 setter 一致地重新计算布局（影响 `QwtPlot::alignAxisBorderDist()` 与 `QwtFigure::alignAxes()`）
- 修复 `QwtScaleDraw::setLength()` 无条件把长度钳制到正的 10 的问题：它会把合法的负长度（`QwtPolarGrid` 左/上轴在用）静默变成 +10 并破坏极坐标网格渲染；已恢复 upstream 的钳制语义（小幅值钳到 ±10，更大的负值保留）
- 修复 `QwtSplineCurveFitter::fitCurve()` 丢弃拟合结果的问题：`subPaths.first()` 的返回值被丢弃、恒返回空多边形，导致 fill + Fitted 组合的曲线完全画不出来；已恢复上游行为（单一子路径时返回该子路径多边形）

## tag:v7.4.1 (2026-09-11)

### 新功能

- **外置坐标轴标题（QwtScaleWidget::TitleOutside）**
    - `QwtScaleWidget` 新增 `TitlePlacement` 枚举（`TitleInside`/`TitleOutside`）与 `setTitlePlacement()`/`titlePlacement()`；`QwtPlot` 提供便捷方法 `setAxisTitlePlacement()`/`axisTitlePlacement()`
    - `TitleOutside` 模式下标题不再画在 scale widget 内部、也不再计入轴维度；布局在 scale widget 相邻处预留字幕条（YLeft/YRight/XBottom 为正下方、XTop 为正上方），标题以水平文字画在字幕条内，并随布局动态跟随 scale widget
    - `QwtPlotLayout` 新增 `scaleCaptionRect()` 公开字幕条几何；多轴（parasite）场景由宿主布局聚合所有层的字幕高度需求，各层字幕在底带内按列以相邻字幕列中心为界分区，互不重叠
    - `QwtPlotRenderer` 新增 `renderScaleCaption()`，PNG/SVG/PDF 导出包含外置标题
    - 新增示例 `examples/gallery/2D/outsideTitle`：单 plot 与宿主+双 parasite 多轴演示，工具栏可运行时切换标题位置并导出验证；`--export <dir>` 参数可无头输出自检图与导出文件

- **坐标轴标题位置与对齐控制**
    - `QwtScaleWidget` 新增 `TitlePosition` 枚举（`TitleCentered`/`TitleAtStart`/`TitleAtEnd`）控制标题沿轴骨干的绘制位置，新增 `setTitleAlignment()`/`titleAlignment()` 控制标题框内的水平对齐；`QwtPlot` 通过 `setAxisTitlePosition()`/`setAxisTitleAlignment()` 转发
    - `TitleCentered`（默认）完全复现旧版布局；`TitleAtStart` 为垂直轴的底端/水平轴的左端，`TitleAtEnd` 为顶端/右端；标题保持自然方向，仅沿骨干的位置变化
    - `parasitePlot` 示例可运行时演示标题位置与对齐

- **QwtPlotLayout 固定画布尺寸模式**
    - `setFixedCanvasSize(axisPos, on)` 将画布尺寸与刻度标签增长解耦：锁定后画布尺寸保持稳定，溢出的标签被 scale widget 绘制区域裁剪（YLeft/YRight 固定画布宽度，XBottom/XTop 固定高度）
    - 自动模式在启用后的首次布局时捕获画布边缘偏移；手动模式 `setFixedCanvasSize(QSize)` 固定精确尺寸（负分量表示该方向自动捕获）；`resetFixedCanvasSize()` 清除捕获的偏移与手动覆盖
    - `alignScales()` 在对齐画布模式会缩小已固定维度时不再扩展画布
    - 主要面向宿主与 parasite 共享画布区域、不希望因标签增长而相互漂移的寄生绘图场景

- **QwtPlotAxisWheelInteraction — 轴级滚轮缩放与平移**
    - 新增交互类，直接在 `QwtScaleWidget`（轴刻度区域）上安装事件过滤器：普通滚轮以光标为中心通过 `QwtPlot::zoomAxis()` 缩放该轴，Ctrl+滚轮通过 `QwtPlot::panAxis()` 平移该轴
    - 无需先点击选中坐标轴（不同于 `QwtPlotScaleEventDispatcher`）；匹配缩放/平移的滚轮事件被消费，其余透传给 dispatcher
    - 完全可配置：缩放/平移修饰键、缩放因子（默认每步 1.2）、平移因子（默认每步 30 像素）、启用/禁用开关
    - 为继承设计，提供三个虚函数覆写点：`handleWheelEvent()`、`wheelZoom()`、`wheelPan()`
    - `parasitePlot` 示例新增 "Axis Wheel" 工具栏动作演示该类

- **QwtTextScaleDraw — 自定义文本刻度标签**
    - 新增 `QwtTextScaleDraw` 类，通过 `QMap` 将数值刻度值映射为自定义字符串标签，为坐标轴显示分类文本或特定文字提供更灵活的方式

- **曲线符号自动配色**
    - `QwtPlotCurve` 未定制的符号（默认无画刷 + `#555555` 画笔）在曲线画笔于 `attach()` 时已自动取色后自动同步为同色（符号画刷取画笔颜色，符号画笔取 `darker(150)`），散点符号跟随颜色循环；用户自定义的符号保持不变

- **3D item：RTTI、序列化与数据访问**
    - 新增 `Rtti3DValues` 枚举（`Rtti_Plot3DItem`、`Rtti_Plot3DSurface`、`Rtti_Plot3DBar`、`Rtti_Plot3DLine`），所有 3D 绘图 item 覆写 `rtti()`，与 2D `QwtPlotItem` 模式对齐；`Qwt3DPlot::attach()`/`detach()` 改为 virtual
    - 新增 `qwt3d_serialize.h/.cpp`：`Triple`、`RGBA`、`ParallelEpiped`、`Qwt3DFunctionData`、`Qwt3DParametricData`、`Qwt3DTheme` 的 `QDataStream` 运算符
    - 3D API 补充公有 getter（颜色类、颜色图例、坐标系、轴、标签、drawable、plot）；`Qwt3DSurface::gridData()`/`cellData()`/`isGridData()` 从 protected 移到 public
    - `Qwt3DBar` 新增 `samples()`、`isGridData()` 及网格元数据 / z 矩阵 getter（`gridZValues()` 等）

- **3D 线条点形状**
    - `Qwt3DLine` 新增 `PointShape` 枚举（Dot、Cube、Tetrahedron、Octahedron、Sphere）及 `setPointShape()`/`pointShape()`，Dots 样式下渲染 3D 标记
    - `line3D` 示例新增标记形状选择器

- **qwtplot 的 PySide6 绑定**
    - 绑定 CMake 重构为多模块编排结构（`bindings/core/`、`bindings/plot/`），Shiboken6 工具垫片参数化
    - 新增约 95 个类的绑定：picker 与 picker machine、zoomer、panner、放大器、rescaler、overlay、`QwtFigure`、寄生绘图框架、工具静态类、样条和 `QwtPointMapper`
    - 全面的测试覆盖：52 个测试（11 core + 41 plot），涵盖离屏渲染、信号与交互（zoomer、panner、magnifier、picker machine）

### Bug 修复

- 修复寄生绘图坐标轴的四个问题：
    - 共享轴拖动后 parasite 曲线被压缩或画到画布外 — parasite 的 `canvasMap()` 现在使用宿主的绘制区间，同时保留 parasite 自身的刻度区间
    - 共享轴上滚轮缩放范围错误或不刷新 — 滚轮位置现在映射到画布坐标，`replotAll()` 刷新宿主与所有 parasite
    - 选中拖动期间 parasite 轴标签被截断 — 新增 `alignAxisBorderDist()`/`alignAllAxisBorderDist()` 计算宿主与所有 parasite 的最大边距并在每次完整重绘后重新对齐
    - `zoomAxis()` 对反转轴无效（如 `setAxisScale(yRight, 500, 0)`）— 检测并处理反转范围，同时修复像素空间始终反转的非线性 Y 轴
- 修复 parasite 布局可能复制到过期宿主矩形的问题：宿主 `doLayout()` 在自身布局完成后刷新各 parasite 的布局，保证 parasite 复制的矩形（及其派生的字幕条）基于本轮宿主的最终布局
- parasite plot 收到 `LayoutRequest` 时同步刷新宿主布局，使 parasite 轴标题/尺寸变化及时进入宿主的带区预留聚合
- `QwtPlot::setAxisScaleDraw()` 不再在 `TickInside` 模式下静默重新启用外侧刻度（此前替换 scale draw 会导致刻度被双重绘制）
- `QwtPlotIntervalCurve` 默认画笔由 `#555555` 改为黑色，使 attach 时的自动配色对默认构造实例也生效
- `Qwt3DBar::setSamples()` 补上缺失的间距与高度属性赋值，保证柱体尺寸正确

### 构建

- 新增 xmake 构建配置（`xmake.lua`）作为 CMake 之外的替代方案，含 core 库所需的 `QWTCORE_MAKEDLL`/`QWTCORE_DLL` 宏定义
- Qt 5 兼容：核心头文件中 `constexpr` 替换为 `Q_DECL_CONSTEXPR`；`QwtPlotBoxChart` 离群点抖动在 Qt < 5.10 回退到 `qrand()`（画布与刻度事件分发头文件增加版本保护）
- 单文件合并源码（`src-amalgamate/QwtPlot.{h,cpp}`）完整再生成并修复合并模板：移除对 3D Plot+Item 重构中已删除文件的引用，纳入新的 `QwtTextScaleDraw`、`QwtPlotAxisWheelInteraction`、`Qwt3DPlotItem`/`Qwt3DSurface`/`Qwt3DBar`/`Qwt3DLine`、`Qwt3DRenderContext` 与序列化源码 — 单文件构建在当前 7.x API 下恢复可编译
- plot3d：gl2ps 矢量导出改为无条件编译，移除 `QWT3D_ENABLE_GL2PS` 宏守卫及 `qwt::plot3d` 对外传播的 PUBLIC 定义（该宏本就是事实必需 —— `qwt3d_plot.h`/`qwt3d_io.cpp` 的 `saveVector()` 无条件引用 `Qwt3DVectorWriter`，不定义宏根本编不过）；合成单文件构建（`staticExample`）不再需要额外定义

### 重构

- plot3d：移除 `Qwt3DSurface::setResolution()` 前无意义的 `public Q_SLOTS:` 段落；`Qwt3DSurface` 不是 `QObject`，现在就是一个普通 public 方法

### 文档

- 新增固定画布尺寸模式使用文档
- 新增外置坐标轴标题（TitleOutside）使用指南

## tag:v7.3.6 (2026-07-31)

### 新功能

- **Qwt3DBar 和 Qwt3DLine — 新增 3D 绘图项**
    - `Qwt3DBar`：3D 柱状图 item，支持 1D 序列 + 2D 网格（`Qwt3DFunctionData`）数据输入，逐柱平面法向量立方体（6 面），支持 Filled/FilledMesh/Wireframe 三种样式，复用 surface 着色器并两遍叠加边线
    - `Qwt3DLine`：3D 线/曲线 item，`setSamples` 接口与 `QwtPlotCurve` 对齐，`LineStyle` 支持 Lines/Tube/Dots；Tube 使用平行传输标架（parallel-transport framing）生成扫掠圆柱体并支持光照（直线段也稳健），Lines/Dots 复用共享 line/point 着色器
    - 主题集成：`Qwt3DTheme::applyToItem()` 扩展支持 Qwt3DLine/Qwt3DBar 分派（此前仅支持 Qwt3DSurface）
    - 新增示例：`examples/gallery/3D/bar3D`（高斯峰网格）和 `examples/gallery/3D/line3D`（螺旋管）

- **3D 坐标盒纵横比模式**
    - 为 3D 坐标盒新增 `AUTOFILL`/`DATARATIO` 纵横比模式

- **qwtplot3d 综合演示示例**
    - 新增示例项目位于 `examples/gallery/3D/qwtplot3d`，包含 MainWindow 和可停靠设置面板，支持曲面样式、坐标轴、图例、视图/光照和装饰的交互配置
    - 设置面板 UI 与已应用主题同步（`syncFromTheme` 方法）
    - 图例位置组合框根据方向动态更新选项（垂直显示 Left/Right，水平显示 Top/Bottom）

### Bug 修复

- 修复缩放处理后滚轮事件未被消费的问题 — `QwtPlotScaleEventDispatcher::handleWheelEvent` 在缩放选中的坐标轴后现在会 accept 滚轮事件；`QwtMagnifier::widgetWheelEvent` 返回值改为 bool（签名变更：`void` → `bool`），使事件过滤器能够 accept 并消费事件；此前滚轮事件会继续向父窗口传播（例如 QScrollArea 视口在坐标轴/画布缩放的同时发生滚动）
- 修复悬空指针：`reapplyAll()` 中重建 `Qwt3DColorMapColor`，因 `applyTheme()` 会替换并销毁旧 functor
- 稳定暴露轴标签锚点定位 — 用从坐标盒中心到轴中点的外向屏幕向量替代角度启发式，在视口纵横比变化时仍保持一致
- 修复各向异性 tic 长度模型 — tic 长度原为单一世界空间值，每次数据变化时被 `init()` 覆盖；现为逐轴自动模式（scale × 该轴自身数据范围），手动 `setTicLength()` 为持久覆盖，新增 `setTicLengthScale()`/`setAutoTicLength()` API（默认 scale 0.015）

### 重构

- **3D 颜色类变为纯值对象**
    - 移除 `Qwt3DColor`/`Qwt3DStandardColor`/`Qwt3DColorMapColor` 的 `Qwt3DSurface*`/`Qwt3DPlot*` 反向指针与 `notifyColorChanged()`，mutator 变为静默；z 范围由 surface 经 `setActiveRange()` 推入；颜色头文件不再 include/前向声明 `qwt3d_surface.h`/`qwt3d_plot.h`；就地修改已挂载 functor 后需调用 `surface->invalidateColors()`
- **消除反向指针违规（两项遗留 smell 解决）**
    - 引入 `Qwt3DRenderContext` 值结构体（封装着色器、矩阵、视口和坐标转换方法），`Qwt3DDrawable::draw()` 改为接收 `const Qwt3DRenderContext&`；移除 `Qwt3DDrawable` 的 `m_plot`/`plot()`/`setPlot()`
    - `Qwt3DFunction::create()` 和 `Qwt3DParametricSurface::create()` 改为返回数据（`Qwt3DFunctionData`/`Qwt3DParametricData`），不再通过反向指针推入；移除 `Qwt3DGridMapping` 的 `m_surface`；为 `Qwt3DSurface` 新增基于 vector 的 `loadFromData()` 重载
    - 移除 `Qwt3DEnrichment` 中 `plot` 死代码回指

### 文档

- 新增 3D 模块重构开发者指南（双语）：阐述 3D 模块重构为 Plot+Item 架构的原因与方法、分层设计、迁移表
- 新增 Qwt3DBar 和 Qwt3DLine 专属使用指南（双语）：包含关键特性、数据形状/样式表、类图、方法表、技巧和示例链接
- 精简 3D 绘图简介概述（双语），替换内联 bar/line 使用子节为指向专属页面的链接

## tag:v7.3.5 (2026-07-24)

### 破坏性变更

- **3D模块架构重构 — Plot + Item 模式**
    - 将 3D 模块从旧的 widget-per-plot 模式完全重构为 **Plot + Item** 架构，与 2D 模块（`QwtPlot` + `QwtPlotItem`）对称：
        - `Qwt3DPlot`（QOpenGLWidget）：纯渲染窗口，管理 GL 上下文、视图变换、光照、坐标系统和 item 列表。不再持有绘图数据。
        - `Qwt3DPlotItem`（新增）：所有 3D 绘图 item 的抽象基类（attach/detach/draw/hull/z/title），与 `QwtPlotItem` 对称。
        - `Qwt3DSurface`：曲面 item，使用 VBO/VAO + GLSL 3.3 Core 着色器渲染。合并了旧 `gridplot.cpp` 和 `meshplot.cpp` 的逻辑。
    - 移除 `namespace Qwt3D` — 所有类使用 `Qwt3D` 前缀定义在全局作用域（如 `Qwt3DPlot`、`Qwt3DSurface`、`Qwt3DFunction`）。
    - 重命名所有 3D 类：`Plot3D` → `Qwt3DPlot`，`SurfacePlot` → `Qwt3DSurface`，`Function` → `Qwt3DFunction`，`CoordinateSystem` → `Qwt3DCoordinateSystem`，`Axis` → `Qwt3DAxis`，`ColorLegend` → `Qwt3DColorLegend`，`Color` → `Qwt3DColor`，`StandardColor` → `Qwt3DStandardColor`，`ColorMapColor` → `Qwt3DColorMapColor`，`Qwt3DTheme`（已有前缀，仅去命名空间），`Mapping` → `Qwt3DMapping`，`GridMapping` → `Qwt3DGridMapping`，`ParametricSurface` → `Qwt3DParametricSurface`，`Scale` → `Qwt3DScale`，`AutoScaler` → `Qwt3DAutoScaler`，`Enrichment` → `Qwt3DEnrichment`，`Drawable` → `Qwt3DDrawable`，`Label` → `Qwt3DLabel`。
    - 删除 stub 类：`GraphPlot`、`MultiPlot`、`VolumePlot` — 如需要后续作为 `Qwt3DPlotItem` 子类重新实现。
    - 绘图方法从 `Qwt3DPlot` 移至 `Qwt3DSurface`：`setPlotStyle()`、`setDataColor()`、`loadFromData()`、`setResolution()`、`setMeshColor()`、`addEnrichment()`、`setFloorStyle()`、`setShading()`、`showNormals()`。
    - 移除 `updateData()` — 改用 `plot->update()` 或 `item->itemChanged()`。
    - 移除 `setCoordinateStyle()` — 直接使用 `Qwt3DCoordinateSystem` API。
    - `Qwt3DFunction` 和 `Qwt3DParametricSurface` 的 target 从 `SurfacePlot*`（widget）改为 `Qwt3DSurface*`（item）。

- **3D模块：现代 OpenGL 迁移**
    - 将所有旧版 OpenGL 调用（立即模式、显示列表、固定管线、GLU 二次曲面）替换为现代 OpenGL：
        - VBO（`QOpenGLBuffer`）+ VAO（`QOpenGLVertexArrayObject`）管理顶点数据。
        - GLSL 3.30 Core 着色器用于所有渲染（surface、line、point、polygon、text）。
        - CPU 端 `QMatrix4x4` 矩阵计算（不使用 GL 矩阵栈）。
        - `QOpenGLTexture` 用于文本标签（替代 `glRasterPos3d` + `glDrawPixels`）。
        - CPU 生成的三角网格几何体用于 Cone/Arrow 装饰（替代 `gluCylinder`/`gluDisk`）。
    - 删除 `qwt3d_openglhelper.h`（旧版 GL 状态管理工具）。
    - gl2ps 矢量导出封装在 `QWT3D_ENABLE_GL2PS` 条件编译宏下（Compatibility Profile 回退）。
    - 新增 10 个 GLSL 着色器文件在 `src/plot3d/shaders/`（surface、polygon、line、point、text — vert+frag 配对）。

- **3D主题系统：Plot级/Item级拆分**
    - `Qwt3DTheme::apply()` 现在将 plot 级属性（背景、坐标颜色、标题、光照）应用到 `Qwt3DPlot`，将 item 级属性（meshColor、dataColorPreset、plotStyle、shading、smoothMesh）通过 `dynamic_cast` 应用到已挂载的 `Qwt3DSurface` item。

- **3D IO系统适配**
    - `Qwt3DNativeReader` 现在搜索 `plot->itemList()` 中的 `Qwt3DSurface` item（如不存在则创建），替代 `dynamic_cast<SurfacePlot*>(plot)`。
    - 重命名 IO 类：`IO` → `Qwt3DIO`，`PixmapWriter` → `Qwt3DPixmapWriter`，`VectorWriter` → `Qwt3DVectorWriter`，`NativeReader` → `Qwt3DNativeReader`。

- **3D示例更新**
    - `examples/gallery/3D/` 下全部 6 个示例更新为新的 Plot + Item API。
    - `SIGNAL()/SLOT()` 连接迁移为新式 `connect()` 语法。
    - 示例装饰中的旧版 GL 调用替换为 VBO + 着色器渲染。

## tag:v7.3.4 (2026-07-12)

### 新功能

- **全 2D 模块统一 NaN/Inf 处理**
    - 将 5 种混用的 NaN 检测方式（`qwt_is_nan_or_inf`、`!std::isfinite`、`qIsNaN`、`std::isnan`、本地位级 `qwtIsNaN`）统一为 `qwt_is_nan_or_inf()`，覆盖 `src/plot/` 和 `src/core/`
    - 将 `isSampleNanOrInf()` 从匿名命名空间提升为 `qwt_series_data.h` 中的公共导出 API，供所有绘图项使用
    - 为 10+ 个原先缺失 NaN 处理的绘图项添加 NaN/Inf 跳过：
        - `QwtPlotBarChart`、`QwtPlotHistogram`、`QwtPlotIntervalCurve`、`QwtPlotMultiBarChart`
        - `QwtPlotTradingCurve`、`QwtPlotVectorField`、`QwtPlotBoxChart`、`QwtPlotSpectroCurve`
        - `QwtPolarCurve`、`QwtPlotSpectrogram`（替换本地位级 `qwtIsNaN`）、`QwtPolarSpectrogram`
    - 补全 `QwtPlotCurve` 中 4 处缺失的 NaN 跳过路径
    - `QwtColorMap::rgb()` 和 `colorIndex()` 对 NaN/Inf 输入值返回透明色
    - `QwtBoxStatistics` 在排序和统计计算前预过滤 NaN/Inf
    - 新增双语 NaN 处理用户指南（`docs/use-guide/nan-handling.md`）

- **nanperf — NaN 性能基准测试示例**
    - 新增示例位于 `examples/gallery/2D/nanperf/`，用于基准测试 NaN 处理性能
    - `NanDataGenerator` 支持可配置的 NaN 分布模式，附带单元测试
    - `BenchmarkRunner` 提供计时框架，跨过滤模式和数据量进行分析
    - `MainWindow` 采用 2×2 网格布局、控制栏、扫描编排和 Markdown 报告导出
    - `FilterModes` 和 `PlotPanel` 组件用于并排对比

- **PySide6 绑定（POC）**
    - 初始 PySide6/Shiboken6 绑定，覆盖 `qwt::core` 类
    - 类型系统扩展至全部 core 模块类
    - 完整功能测试套件（`bindings/tests/test_core.py`）
    - CMake 集成，包含 `FindPySide6Shiboken.cmake` 和 `Shiboken6Tools`

- **QwtDate 现代化**
    - 将 `QwtDate` 内部实现从已弃用的 `Qt::TimeSpec` 迁移至 `QTimeZone`
    - 在 `qwt_qt5qt6_compat.hpp` 中新增 `qwt::compat::` 时区辅助函数，保持 Qt 5.12+/Qt6 双兼容
    - 更新 `qwt_date_scale_draw.cpp` 和 `qwt_date_scale_engine.cpp` 使用新 API

### Bug 修复

- 修复 `QwtVectorFieldSample` NaN 检查 — 原先检查 `vx` 两次，漏检 `vy`
- 修复 `QwtInterval::contains(NaN)` — 原先错误返回 `true`，现正确返回 `false`
- 修复 `qwtBoundingRect` 越界访问和 NaN 传播 bug
- 修复 `QwtLinearColorMap::colorIndex()` — 注释声称处理 NaN 但实现未处理
- 修复 `QwtGridData::findValueRange` NaN 传播和 `dyMin` 计算 bug
- 修复 `QwtPolarSpectrogram` Indexed 路径缺失 NaN 守卫

### 构建

- 确保 MinGW 下 UTF-8 窄字符串字面量正确（CMake `target_compile_definitions` 添加 `UNICODE`/`_UNICODE`）
- 新增 `qmakeExample` — 演示使用 qmake 进行单文件合并构建

### 文档

- 新增 qmake 单文件构建指南（中文，`docs/zh/build-guide/qmake-single-file.md`）
- 在双语 README 中添加 qmake 使用说明
- 修复曲线文档和头文件注释中错误的默认 `PaintAttribute` 描述
- 更新双语曲线文档中的降采样算法推荐说明

## tag:v7.3.2 (2026-06-20)

### 新功能

- **QwtColorMapPreset 应用于光谱图**
    - `QwtPlotSpectrogram` 和 `QwtPolarSpectrogram` 默认使用 Viridis 色彩映射替代旧的蓝-黄线性映射
    - 光谱图和极坐标光谱图示例新增预设切换 UI 控件
    - 经典色彩映射类型保留向后兼容

- **QwtPolarPlot 背景统一**
    - 统一 `QwtPolarPlot` 背景行为与 `QwtPlot` 一致

### 变更

- **3D 默认色彩映射迁移至 viridis**
    - `StandardColor::reset()` 从蓝-红渐变改为 viridis 预设
    - `Qwt3DTheme` 默认预设从 "jet" 改为 "viridis"，符合现代可视化标准
    - 刷新 3D 截图资源以反映新的默认色彩映射

### 文档

- **文档结构重组** — 扁平化目录层级，新增 40+ 篇用户指南
    - 覆盖曲线、图表、3D 绘图、交互工具和控件等全部主要功能
    - 新增开发者指南：编码规范、注释规范、PIMPL 模式用法
    - 更新 mkdocs.yml 导航，反映新的扁平结构和 i18n 文件夹组织
    - 统一截图和示例路径链接

## tag:v7.3.1 (2026-06-17)

### 新功能

- **qwt::core 共享库**
    - 提取 `qwt::core` 共享库（`qwtcore.dll`），包含颜色映射和调色板公共功能
    - `QwtColorMap` 重构：移除 `QwtInterval` 依赖，新签名 `rgb(vMin, vMax, value)`
    - `QwtColorCycle` 从 plot 模块迁移至 core
    - 新增 `QwtColorMapPreset` 类，提供 22 种科学可视化色彩映射预设（viridis、plasma、inferno、magma、cividis、jet、hot、cool、spring、summer、autumn、winter、gray、bone、copper、rainbow、hsv、turbo、coolwarm、rdylbu、rdylgn、spectral）
    - `src/plot/qwt_colormap_compat.h` 提供向后兼容的 `QwtColorMapCompat` 命名空间，包含基于 `QwtInterval` 的重载函数

- **3D 主题系统**
    - 新增 `Qwt3DTheme` 类，提供 10 种预设主题：Default、Dark、Scientific、Warm、Cool、Matplotlib、EarthTones、Ocean、HighContrast、Presentation
    - 新增 `ColorMapColor` 适配器，桥接 2D 色彩映射到 3D 颜色函数
    - 5 种光照预设：NoLighting、FlatLight、Studio、Outdoor、Soft
    - `Plot3D::setTheme()`、`Plot3D::applyTheme()` 一键应用主题
    - `StandardColor::setPreset()` 快速切换色彩映射预设

### 架构变更

- 三模块架构：`qwtcore.dll` → `qwtplot.dll` + `qwtplot3d.dll`
- `plot` 和 `plot3d` 都依赖 `core`，但彼此独立
- 运行时需要 `qwtcore.dll` + `qwtplot.dll`（+ `qwtplot3d.dll` 如果启用 3D）
- `src/plot/` 中保留向后兼容的转发头文件，支持现有 `#include "qwt_color_map.h"` 路径
- **Core 模块扩展**：将 24 个通用工具模块从 `plot` 迁移至 `core`，core 模块从 4 个模块（颜色 + 全局导出）扩展为包含 28 个模块的完整基础工具库：
    - 数学工具：`qwt_math.h/.cpp`、`qwt_simd_argminmax.h/.cpp`
    - 数据类型：`QwtInterval`、`QwtPoint3D`、`QwtPointPolar`、`QwtSamples`、`QwtBoxStatistics`
    - 几何算法：`QwtBezier`、`QwtClipper`
    - 坐标变换：`QwtTransform`、`QwtScaleMap`、`QwtScaleDiv`、`QwtScaleEngine`
    - 时间处理：`QwtDate`、`QwtSystemClock`
    - 通用算法与兼容层：`qwt_algorithm.hpp`、`qwt_qt5qt6_compat.hpp`
    - 数据容器：`QwtGridData`
    - 数据系列：`QwtSeriesData`、`QwtPointData`、`QwtSeriesStore`
    - 栅格数据：`QwtRasterData`、`QwtMatrixRasterData`、`QwtGridRasterData`

### 构建系统

- 新增 `src/core/CMakeLists.txt` 用于 core 库目标
- 更新 `src/plot/CMakeLists.txt` 链接 `qwt::core`
- 更新 `src/plot3d/CMakeLists.txt` 链接 `qwt::core` 并包含主题源文件
- 更新 amalgamate 工具模板以包含 core 模块文件
- 更新 `classincludes/` 头文件指向 core 模块路径
- 更新 `tools/make-classinclude.py` 适配新模块结构

### 示例

- **figureSurface3D** — 新增主题切换 UI 并修复主题切换时颜色图例的刷新问题

### Bug 修复

- 修复 3D 动画自动启动崩溃问题：将动画定时器延迟到 `showEvent()` 中启动，避免在控件可见前访问 GL 上下文
- 修复 `figureSurface3D` 切换主题时颜色图例不刷新的问题

## tag:v7.3.0 (2026-06-12)

### 新功能

- **QwtColorCycle 颜色循环系统**
    - 新增`QwtColorCycle`类，管理颜色调色板并支持循环使用，内置7种预设调色板及自定义调色板
    - 与`QwtPlot`集成，绘图项在`attach()`时自动从颜色循环中获取颜色
    - 支持的绘图项：`QwtPlotCurve`、`QwtPlotMultiBarChart`、`QwtPlotBoxChart`、`QwtPlotHistogram`、`QwtPlotIntervalCurve`、`QwtPlotBarChart`
    - 新增颜色循环测试用例

- **曲线降采样过滤器**
    - `QwtPlotCurve`新增`FilterPointsPixel`和`FilterPointsLTTB`两种绘制属性
        - `FilterPointsPixel`：基于像素列的降采样，适用于超大数据集的极速渲染
        - `FilterPointsLTTB`：简化版LTTB（MinMax桶）算法，在降采样同时更好地保留视觉形状
    - 默认绘制属性由`FilterPoints`改为`FilterPointsAggressive`
    - `qwtMapPointsQuad`优化NaN/Inf值跳过逻辑和多边形内存预分配

- **SIMD加速的MinMax桶降采样**
    - 新增`qwt_simd_argminmax`模块，提供SIMD加速的argmin/argmax计算
    - 支持SSE2/AVX2/NEON指令集，自动检测并选择最优指令集
    - 显著提升MinMax桶降采样的性能

- **Picker增强**
    - `QwtPlotSeriesDataPickerGroup`增加点击位置获取功能，支持在点击时获取屏幕坐标和数据坐标
    - `QwtPlotSeriesDataPicker`扩展支持所有`QwtPlotSeriesItem`子类型的数据拾取：
        - 交易曲线(K线图)、区间曲线、直方图、向量场
        - 柱状图、箱线图、光谱曲线
    - `FeaturePoint`新增`sampleData`字段（QVariant），可携带完整样本数据（OHLC、区间、向量等）
    - 通过`Q_DECLARE_METATYPE`注册样本类型，支持跨模块传递

- **扁平化风格控件**
    - `QwtSimpleCompassRose`新增`flatStyle`属性，启用后用纯色替代经典双色3D效果
    - `QwtWheel`新增`flatStyle`属性，启用后用扁平颜色和简单线条替代3D渐变
    - `QwtSlider`、`QwtThermo`新增`flatStyle`属性支持现代扁平化UI
    - `QwtDialNeedle`增加多种扁平化指针样式
    - `QwtKnob`默认使用`Flat`模式

### 性能优化

- `qwtProbeOrientation`和`qwtFindVisibleRange`优化采样策略，最多检查50个采样点并确保最小步长为1
- `qwtPixelColumnReduce`优化：预分配polyline向量、使用直接指针赋值替代动态追加
- bins初始化使用`QVector`构造函数简化

### 代码重构

- **PIMPL宏统一迁移**（涉及180+文件）
    - 所有类从手动PIMPL（裸指针`PrivateData* m_data`）迁移至标准宏模式
    - 头文件使用`QWT_DECLARE_PRIVATE(ClassName)`，实现使用`QWT_DECLARE_PUBLIC` + `QWT_PIMPL_CONSTRUCT` + `QWT_D/QWT_DC`
    - 使用`unique_ptr`自动管理生命周期，移除所有`delete m_data`
    - 覆盖绘图核心、坐标轴、文本/图例、颜色映射、画布、柱状图、交互类、数据类、样条、控件、极坐标等全部模块

- **3D绘图模块重构**（涉及53文件）
    - 添加`override`说明符到所有虚函数和析构函数
    - `nullptr`替代`0`作为空指针常量
    - `SurfacePlot`重构为PIMPL模式（`QWT_DECLARE_PRIVATE`）
    - `qwt3d_ptr`重命名为`ClonePtr`，统一include guards

- **现代C++特性**
    - 使用`auto`关键字和基于范围的for循环进行代码现代化
    - 添加移动语义和C++11默认成员初始化器
    - 为简单getter/setter和构造函数添加`noexcept`
    - 扩展`constexpr`到区间、坐标轴、刻度映射和数学工具函数
    - 跨`src/plot`和`src/plot3d`模块进行C++惯用法现代化

### 新增示例

- **renderbench** - 曲线渲染性能基准测试
    - 窗口化数据系列（`WindowedSeriesData`），支持实时数据流模拟
    - 控制面板可调整数据量、降采样模式、线宽等参数
    - 支持生成Markdown格式的性能报告
    - 位于`examples/bench/renderbench/`
- **staticExample** - 重写为Qwt综合特性展示示例
    - 演示曲线、频谱图、柱状图、箱线图、向量场等多种绘图类型
    - 统一更新所有2D示例的颜色调色板和画布背景风格

### 文档

- 新增曲线降采样算法完整文档（中文）
- 新增`QWEN.md` AI Agent指引文件，更新构建说明
- 添加英文文档并重构双语文档站点结构
- 统一执行英文注释规范，所有源码注释改为纯英文Doxygen格式
- 大批量Doxygen双语注释补全（40+批次），覆盖所有核心头文件

### Bug修复

- 修复Qt6下legend图标因`QwtNullPaintDevice::metric()`返回0（设备像素比）导致的空白问题
- 修复`QwtPlotMarker`箭头首尾端点反转问题，改进图例图标渲染
- 修复绘图背景渲染问题，改用`QPalette::Base`动态`backgroundRole`，确保主题切换时背景色正确

## tag:v7.2.1

- 新增刻度朝内显示功能
    - 新增`QwtPlot::TickDirection`枚举，支持`TickOutside`（刻度朝外，默认）和`TickInside`（刻度朝内）
    - 新增`QwtPlot::setAxisTickDirection()`和`QwtPlot::axisTickDirection()`方法，可独立控制每个坐标轴的刻度方向
    - 刻度朝内时，刻度线从画布边缘向内延伸，主干和标签保持在画布外
    - 朝内刻度与朝外刻度共享相同的样式设置（长度、颜色、线宽）
    - 新增示例程序：`examples/gallery/2D/ticks_inside/`
    ![ticks_inside](./docs/assets/screenshots/ticks_inside.png)

## tag:v7.2.0

- 新增箱线图(Box Chart)支持
    - 新增`QwtPlotBoxChart`类，用于绘制箱线图（Box-and-Whisker Plot）
    - 新增`QwtBoxStatisticsCalculator`类，用于自动计算统计量
    - 新增数据结构：`QwtBoxSample`、`QwtBoxOutlierSample`、`QwtBoxChartData`、`QwtBoxOutlierChartData`
    - 支持预计算数据和原始数据两种输入方式
    - 支持多种箱体样式：矩形(Rect)、菱形(Diamond)、缺口形(Notch)
    - 支持多种须须计算方法：Tukey(1.5×IQR)、百分位数、最小最大值、标准差、标准误
    - 支持垂直和水平两种显示方向
    - 支持异常值自动检测、自定义符号和抖动显示
    - 新增示例程序：`examples/gallery/2D/boxchart/`
	![Box Chart](./docs/assets/screenshots/BoxChart.png)

## tag:v7.0.8

- `QwtFigure`增加`addAxisAlignment`等坐标轴对齐功能，可以指定子绘图的坐标轴进行对齐
	坐标轴对齐的效果如下：
	![axis-alignment](./docs/assets/picture/figure-scale-aligment.png)

- `QwtPointMapper`添加对`NaN`和`Inf`值的异常处理，在数据存在异常值时不会导致坐标映射异常
- `qwt_series_data.cpp`的数据范围判断增加对`NaN`和`Inf`值的异常处理
- 解决合并文件漏了QwtSlider类的问题（Issue #4）

## tag:v7.0.7

- v7.0.5~v7.0.6新增的`QwtScaleWidget::panScale`函数移动到`QwtPlot`中，并改名为`panAxis`，并修复了在对数坐标轴移动异常的问题，解决对数坐标轴坐标移动问题
- 原来`QwtPanner`类改名为`QwtCachePanner`,代表带缓存的`Panner`。Qwt6.0的Panner为了避免频繁刷新使用了一个pixmap进行缓存，因此把这类Panner统称为`CachePanner`
	- 同步`QwtPlotPanner`类改名为`QwtPlotCachePanner`
	- 同步`QwtPolarPanner`类改名为`QwtPolarCachePanner` 
	
	`QwtPlotPanner`效果如下：
	![series-data-picker-yvalue](./docs/assets/screenshots/qwt-realtime-panner.gif)
	
- 重写`QwtPlotPanner`类，继承`QwtPicker`，可实现拖动过程能实时刷新，如果想要原来的带缓存的panner，可使用`CachePanner`相关类
- 新增`QwtCanvasPicker`针对canvas的picker操作都继承此类
- `QwtPlotPanner`支持线性坐标轴、对数坐标轴、多坐标轴的实时平移
- 针对`QwtPlotZoomer`只能绑定2个坐标轴问题，新增`QwtPlotCanvasZoomer`类
	- `QwtPlotCanvasZoomer`无需绑定坐标轴，直接对整个cavas进行缩放
	- `QwtPlotCanvasZoomer`支持多坐标轴的缩放
- 原`QwtPlotZoomer`更名为`QwtPlotAxisZoomer`
- `QwtPlotSeriesDataPicker`将直接继承`QwtPicker`，不再继承`QwtPlotPicker`
- `QwtPlotMagnifier`支持多坐标轴的缩放
- `QwtScaleMap`增加移动语义
- 新增`make-classinclude.py`,可以导出`classincludes`目录，使用方法见`make-classinclude.py`
--

v7.0.7对Qwt的命名进行了调整

|原名称|新名称|备注|
|:--|:--|:--|
|QwtPlotZoomer|QwtPlotAxisZoomer|由于原QwtPlotZoomer只能绑定2个坐标轴，故改名为QwtPlotAxisZoomer|
|新增|QwtPlotCanvasZoomer|针对整个画布缩放的zoomer|
|QwtPanner|QwtCachePanner|原Panner无法实时拖动，故名Cache Panner|
|QwtPlotPanner|QwtPlotCachePanner|原Panner无法实时拖动，故名Cache Panner|
|QwtPolarPanner|QwtPolarCachePanner|原Panner无法实时拖动，故名Cache Panner|
|新增|QwtPlotPanner|原QwtPlotPanner改名为QwtPlotCachePanner后新增QwtPlotPanner|

## tag:v7.0.6

- 新增`QwtPlotSeriesDataPicker`类，提供了绘图数据的拾取
    `QwtPlotSeriesDataPicker`效果如下：
    ![series-data-picker-yvalue](./docs/assets/picture/series-data-picker-yvalue.gif)
    ![series-data-picker-nearest-value](./docs/assets/picture/series-data-picker-nearest-value.gif)
- 完善了寄生绘图的刷新机制，不会在构造时无法完全更新
- 有些接口的索引类型由int改为size_t
- `QwtPlotSeriesDataPicker`支持日期坐标轴的正常显示
- 修正了`QwtFigureWidgetOverlay`的一些事件处理会和坐标轴动作冲突的问题

## tag:v7.0.5

- `QwtScaleWidget`增加坐标轴内置动作功能，实现坐标轴的pan和zoom两种内置动作
	- `QwtScaleWidget`增加`scaleRect`函数，可以获取坐标刻度所在矩形，也就是用来绘制刻度的区域
	- `QwtScaleWidget`增加`QwtScaleWidget::BuiltinActions`枚举，目前包含了两个内置动作
	- 增加`requestScaleRangeUpdate`信号，用于请求绘图刷新坐标轴范围
	- 增加`setSelected`/`isSelected`函数，让坐标轴可选中，增加信号：`selectionChanged`
	- 增加坐标轴动作相关的一些属性设置如：`zoomFactor`、`panScale`等函数
- 增加`QwtPlotScaleEventDispatcher`类，实现绘图上处理坐标轴的相关事件
- `QwtPlot`的寄生绘图相关接口进行了一定调整
- `QwtPLot`增加`setEnableScaleBuildinActions`/`isEnableScaleBuildinActions`/`setupScaleEventDispatcher`等函数用于控制坐标轴的缩放和平移
- `QwtPLot`增加`plotList`函数，能获取所有绘图对象，包括寄生绘图和宿主绘图

## tag:v7.0.4

- 实现寄生绘图功能
- 增加寄生绘图的例子
- `QwtPlot`添加`updateAxisEdgeMargin`函数，让寄生绘图可以自动调整坐标轴位置

## tag:v7.0.2

- 抽取出`QwtPlotLayoutEngine`类
- 增加`QwtPlotParasiteLayout`类，用于实现寄生轴的布局
- 增加`QwtPlotTransparentCanvas`类，用于实现一个完全透明的画布
- `QwtFigure`类实现寄生轴功能
- `QwtScaleWidget`添加了`setEdgeMargin`和`edgeMargin`方法，可以实现刻度和绘图边缘的距离设置
- 调整了`QwtScaleWidget`的布局方案，能支持`edgeMargin`
- 例子增加`parasitePlot`演示如何使用寄生轴
- `QwtPlot`增加`rescaleAxes`,`syncAxis`等方法，用于实现快速调整坐标轴
- 针对nan和inf值的异常处理

## tag:v7.0.1

- 增加`QwtFigure`类，`QwtFigure`用于管理多个QwtPlot，实现类似Matplotlib的Figure功能，支持网格化布局

`QwtFigure`类的效果如下：

![figure](docs/assets/screenshots/qwt_figure.png)

- example增加figure例子，用于演示`QwtFigure`的使用
- 新增`QwtFigureWidgetOverlay`，可以实现在`QwtFigure`上面进行一些动作，目前支持拖动绘图，缩放绘图的功能

## tag:v7.0.0

- 把整个工程合并为QwtPlot.h和QwtPlot.cpp，直接可以引入，文件位于src-amalgamate
- 例子增加staticExample
- 增强`QwtPlotBarChart`的接口以支持pen和brush的设置.
- 增加`QwtGridRasterData`类，相比`QwtMatrixRasterData`，它支持一个二维数据表，以及x,y轴进行网格插值
- `QwtLinearColorMap`增加stopColors函数，修改`QwtLinearColorMap`的`colorStop`函数为`stopPos`
- `Qwt`的初始化参数进行了调整，让默认绘图更符合当前绘图的审美

`QwtPlotCanvas`初始化如下：
```cpp
QwtPlotCanvas::QwtPlotCanvas(QwtPlot* plot) : QFrame(plot), QwtPlotAbstractCanvas(this)
{
    ...

    setLineWidth(0);
    setFrameShadow(QFrame::Plain);
    setFrameShape(QFrame::Box);
}
```

`QwtPlotLayout`初始化调整如下

```cpp
QwtPlotLayout::QwtPlotLayout()
{
...
    setCanvasMargin(-1);
...
}
```

- 去除QWT_MOC_INCLUDE
- 调整了一些类的实现，以便能合并到一个文件中

------

**Qwt 7.0** is my modified version based on Qwt 6.2.0 source code. It complies with Qwt's open-source license, and I'm releasing these modifications as open-source.

Starting from this version, Qwt will support:
- The latest **C++11 standard**
- **CMake build system**

**Modifications in this version:**
1. Enhanced `QwtPlotBarChart` interface to support **pen and brush configuration**  
2. Added `QwtGridRasterData` class – supports **2D data tables** with **grid interpolation** on X/Y axes (vs. `QwtMatrixRasterData`)  
3. Added `stopColors()` function to `QwtLinearColorMap` and renamed `colorStop()` to `stopPos()`  


> **Qwt7.0**是我基于Qwt6.2.0版本对源码进行修改后的版本，遵循Qwt的开源协议，我将修改进行开源
>
>从此版本的Qwt，将有如下改动:
>	
>- 支持最新的**C++11标准**
>- **支持CMake构建**
>
>下面是此版本的修改内容：
>- 增强`QwtPlotBarChart`的接口以支持pen和brush的设置.
>- 增加`QwtGridRasterData`类，相比`QwtMatrixRasterData`，它支持一个二维数据表，以及x,y轴进行网格插值
>- `QwtLinearColorMap`增加stopColors函数，修改`QwtLinearColorMap`的`colorStop`函数为`stopPos`



Qwt 6.2.0

------

0) Requirement for Qt >= 4.8

1) Class Includes added

Include files, that match the class names are available now. So
it is possible to write "#include <QwtPlot>" now instead of "include qwt_plot.h"

2) BSD License for examples

Where possible the code of the examples is available under the 3-clause BSD License 

3) MathML text renderer removed

The code can be found at https://github.com/uwerat/qwt-mml-dev now and is intended
to become a standalone lib. Anyone who is interested to workon it, please let me know.

4) Spline interpolation

The broken implementation of QwtSpline has been replaced by a bunch of classes
offering all sort of functionalities around splines.

The most popular spline approximation/interpolation algos have been implemented:

	- Basis
	- Cardinal
	- ParabolicBlending
	- Akima
	- The one used in MS Excel
	- Cubic

An implementation of the de Casteljau’s algorithm has been added

	- QwtBezier

5) New plot items

	- QwtPlotVectorField
      A new type of plot item for vector fields

    - QwtPlotGraphicItem
      An item displaying a QwtGraphic image ( f.e used by QwtPlotSvgItem )

6) Plot Canvas

	- QwtAbstractPlotCanvas introduced
	- QwtPlotOpenGLCanvas added to support QOpenGLWidget

7) QwtPlotCurve

	- QwtPlotCurve::FilterPointsAggressive mode added - a fast weeding algo
      for huge datasets with increasing x or y values

	- QwtPlotCurve::closestPoint is virtual now
	- QwtPlotCurve: polygon clipping includes the painter clip
	- QwtPlotCurve::setLegendAttributes added
	- QwtValuePointData added for curves, where the x values are the index
	- a couple of new QwtPlotCurve::setSamples alternatives

8) QwtPlotSpectrogram

	- QwtPlotSpectrogram::setColorTableSize added
	- QwtRasterData::setInterval/interval changed into a pure virtual getter
	- QwtMatrixRasterData::BicubicInterpolation added
	- QwtMatrixRasterData::interval: API cleanup
	- QwtHueColorMap, QwtSaturationValueColorMap added

9) QwtPlotRenderer

	- using QPdfWriter where possible

10)
	- LOG_MIN/LOG_MAX removed, use QwtTransform::LogMin/LogMax instead ( values differ ! )
	- qwt_compat.h removed
	- qwtFuzzyGreaterOrEqual/qwtFuzzyLessOrEqual removed
	- qwtGetMin/qwtGetMax removed

11)
    - Not aligning unknown paint engines ( f.e EMF )
    - QwtNullPaintDevice is using a different type than QPaintEngine::User now

12) Many other changes ...
