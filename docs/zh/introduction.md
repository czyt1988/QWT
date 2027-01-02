---
title: QWT 简介
description: QWT 是一个基于 Qt 的高性能绘图库，支持 Qt6，采用 LGPL 协议，适用于科学计算和工程应用中的数据可视化。
keywords: [QWT, Qt绘图库, 科学图表, 数据可视化, Qt6, LGPL协议, C++绘图]
---

# QWT — Qt 绘图库

QWT（Qt Widgets for Technical Applications）是一个基于 Qt 的 2D/3D 绘图库，用于科学计算和工程应用中的数据可视化。

> **重要 — 项目后续将会改名**
>
> 在与 Qwt 作者 Uwe Rathmann 沟通后（[uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30)），本项目将不再使用 “Qwt 7” 作为项目名，而会另起新名。上游 Qwt 仍在积极维护，目前正在开发 Qwt 6.4 与上游自己的 Qwt 7.0。新名称尚未确定；仓库、CMake package、库名和 `Qwt*` 类名目前保持不变。详见[署名与上游](attribution.md)。

## 与其它 Qt 绘图库的比较

Qt 生态里能画图的库不多，主流的有 `QCustomPlot`、`Qwt`、`Qt Charts` 和 `KDChart`。Qt 6.8 之后把原来的 `Qt Charts`（2D）与 `Qt DataVisualization`（3D）合并为统一的 Qt Graphs 模块，底层全部基于 Qt Quick Scene Graph + Qt Quick 3D，放弃了老旧的 Graphics-View/QPainter 管线。不过 Qt Graphs 必须通过 QQuickWidget 或 QQuickWindow 嵌入，必须带 QML runtime，C++ 支持不足，且不支持 Win7 等老系统，对嵌入式也不友好。

| 库 | 协议 | 优势 | 劣势 |
|---|---|---|---|
| **QCustomPlot** | GPL | 接口简单，使用广泛 | GPL 要求开源，商业项目不便使用 |
| **Qwt** | LGPL | 渲染速度快，架构清晰 | 经典 Qwt 6 风格，部署配置较繁琐 |
| **Qt Charts** | GPL | Qt 官方模块 | 渲染性能较低，GPL 协议 |
| **KDChart** | MIT (3.0+) | 商业友好 | 渲染效果一般 |

本项目是基于 Uwe Rathmann 的 Qwt 6.2.0 的独立分叉（上游：<https://sourceforge.net/projects/qwt/>，git 仓库：<https://github.com/uwerat/qwt>），与上游 Qwt 项目没有隶属或背书关系；它不是上游 Qwt 6.x 的直接替代品，也不是上游的 Qwt 7.0。上游 Qwt 仍在积极维护；本项目从 Qwt 6.2.0 出发，v7.9.0 选择性合并了 Qwt 6.3.0 的部分改动。Qwt 7 保留原有架构，并加入 CMake 支持、Qt 6 兼容、全量与分模块的合并源文件、3D 绘图和大数据量渲染等改进与修复。完整来源与后续改名计划见[署名与上游](attribution.md)。

## Qwt 7.0 新特性

- 支持 CMake：一行 `find_package(qwt)` 即可引入
- 支持 Qt 6，兼容 Qt 5.12+ 和 Qt 6.x
- 合并源文件引入：可以加入全量的 `QwtPlot.h` + `QwtPlot.cpp`，也可以只从 `src-amalgamate/modules/` 中选取需要的 core、2D 和 3D 模块（[使用说明](https://github.com/czyt1988/QWT/blob/dev/src-amalgamate/README-CN.md)）
- 扁平化视觉风格，去掉旧版浮雕效果
- Figure 容器，支持类似 matplotlib 的多绘图布局
- 寄生轴架构，坐标轴数量不受限制
- 坐标轴支持鼠标拖动和滚轮缩放
- 内置 3D 绘图模块
- 全面使用 C++11：`override`、`nullptr`、智能指针、范围 for 循环
- 4 种曲线降采样算法与 SIMD 加速
- 颜色循环系统，自动为系列分配颜色
- `QwtPlotBoxChart` 箱线图，用于展示统计分布
- 滑块、旋钮、刻度盘等控件支持扁平化样式

## 快速集成

使用 CMake（推荐）：


```cmake
find_package(qwt REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE qwt::plot)
# 3D 绘图
target_link_libraries(${PROJECT_NAME} PRIVATE qwt::plot3d)
```

使用全量合并版本：


```cpp
// 全量入口：将 src-amalgamate/QwtPlot.h 和 QwtPlot.cpp 加入项目
#include "QwtPlot.h"

auto* plot = new QwtPlot("My Plot");
auto* curve = new QwtPlotCurve("Data");
```

想按模块引入？`src-amalgamate/modules/` 还提供 `QwtCore`、`QwtPlot2D`（2D，含 widgets）和 `QwtPlot3D`（只依赖 core）三组文件。选择方式和 CMake 配置见 [合并文件使用说明](https://github.com/czyt1988/QWT/blob/dev/src-amalgamate/README-CN.md)。

## 项目地址

- **GitHub**: [https://github.com/czyt1988/QWT](https://github.com/czyt1988/QWT)
- **Gitee**: [https://gitee.com/czyt1988/QWT](https://gitee.com/czyt1988/QWT)
- **在线文档**: [https://czyt1988.github.io/QWT/zh/](https://czyt1988.github.io/QWT/zh/)
- **署名与上游**: [署名与上游](attribution.md)

## 示例图库

所有交互式 2D/3D 示例都是同一个应用 `qwt_examples` 的页面。构建时开启
`QWT_CONFIG_BUILD_EXAMPLE=ON`，即可按分类浏览导航，或用
`qwt_examples --page 2d/sinusplot` 直接打开某一页。页面 id 与注册方式见
[示例图库指南](../../examples/README.md)，文档截图流程见
[截图工作流](../../examples/SCREENSHOTS.md)。

## 效果展示

### 基本图表

<div class="grid cards" markdown>

- ![Figure Widget](../assets/screenshots/qwt_figure.png)
  `examples/gallery/2D/figure`

- ![Retained Grid](../assets/screenshots/figure-grid.png)
  `examples/gallery/2D/figureGrid`

- ![Simple Plot](../assets/screenshots/simpleplot.png)
  `examples/gallery/2D/simpleplot`

- ![Bar Chart](../assets/screenshots/BarChart-grouped.png)
  `examples/gallery/2D/barchart`

- ![Scatter Plot](../assets/screenshots/scatterplot.png)
  `examples/gallery/2D/scatterplot`

- ![Curve Demo](../assets/screenshots/curvedemo.png)
  `examples/gallery/2D/curvedemo`

- ![Box Chart](../assets/screenshots/BoxChart.png)
  `examples/gallery/2D/boxchart`

</div>

### 实时可视化

<div class="grid cards" markdown>

- ![CPU Monitor](../assets/screenshots/cpuplot.png)
  `examples/gallery/2D/cpuplot`

- ![Real-Time Plot](../assets/screenshots/realtime.png)
  `examples/gallery/2D/realtime`

- ![Oscilloscope](../assets/screenshots/oscilloscope.png)
  `examples/gallery/2D/oscilloscope`

- ![Radio](../assets/screenshots/radio.png)
  `examples/gallery/2D/radio`

- ![Sysinfo](../assets/screenshots/sysinfo.png)
  `examples/gallery/2D/sysinfo`

- ![Animated](../assets/screenshots/animated.png)
  `examples/gallery/2D/animation`

</div>

### 高级图表

<div class="grid cards" markdown>

- ![Spectrogram](../assets/screenshots/spectrogram.png)
  `examples/gallery/2D/spectrogram`

- ![Vector Field](../assets/screenshots/vectorfield.png)
  `examples/gallery/2D/vectorfield`

- ![Stock Chart](../assets/screenshots/stockchart.png)
  `examples/gallery/2D/stockchart`

- ![Polar Demo](../assets/screenshots/polardemo.png)
  `examples/gallery/2D/polardemo`

- ![Parasite Plot](../assets/screenshots/parasite-plot.png)
  `examples/gallery/2D/parasitePlot`

- ![Bode Plot](../assets/screenshots/bode.png)
  `examples/gallery/2D/bode`

- ![Shapes](../assets/screenshots/shapes.png)
  `examples/gallery/2D/shapes`

- ![Scale Engine](../assets/screenshots/scaleengine.png)
  `examples/gallery/2D/scaleengine`

- ![PyPlot](../assets/screenshots/pyplot.png)
  `examples/gallery/2D/pyplot`

</div>

### 其他示例

<div class="grid cards" markdown>

- ![Distrowatch](../assets/screenshots/distrowatch.png)
  `examples/gallery/2D/distrowatch`

- ![Friedberg Bar](../assets/screenshots/friedberg-bar.png)
  `examples/gallery/2D/friedberg`

- ![Friedberg Tube](../assets/screenshots/friedberg-tube.png)
  `examples/gallery/2D/friedberg`

- ![Item Editor](../assets/screenshots/itemeditor.png)
  `examples/gallery/2D/itemeditor`

- ![Rasterview 1](../assets/screenshots/rasterview-1.png)
  `examples/gallery/2D/rasterview`

- ![Rasterview 2](../assets/screenshots/rasterview-2.png)
  `examples/gallery/2D/rasterview`

- ![Refresh Test](../assets/screenshots/refreshtest.png)
  `examples/gallery/2D/refreshtest`

- ![Spline Editor](../assets/screenshots/splineeditor.png)
  `examples/gallery/2D/splineeditor`

- ![TV Plot](../assets/screenshots/tvplot.png)
  `examples/gallery/2D/tvplot`

- ![Curve Tracker](../assets/screenshots/curvetracker.png)
  `examples/gallery/2D/curvetracker`

- ![Graphic Scale](../assets/screenshots/graphicscale.png)
  `playground/graphicscale`

- ![Plot Matrix](../assets/screenshots/plotmatrix.png)
  `examples/gallery/2D/plotmatrix`

- ![Rescaler](../assets/screenshots/rescaler.png)
  `examples/gallery/2D/rescaler`

- ![SVG Map](../assets/screenshots/svgmap.png)
  `playground/svgmap`

- ![Time Scale](../assets/screenshots/timescale.png)
  `examples/gallery/2D/timescale`

</div>

### 交互演示

<div class="grid cards" markdown>

- ![Axis Pan](../assets/screenshots/qwt-scale-builtin-action-pan.gif)
  坐标轴拖动

- ![Axis Zoom](../assets/screenshots/qwt-scale-builtin-action-zoom.gif)
  坐标轴缩放

- ![Figure Overlay](../assets/screenshots/figure-widget-overlay.gif)
  Figure 交互蒙版

- ![Series Data Picker](../assets/screenshots/series-data-picker.png)
  数据拾取器

</div>

## 版权信息

Qwt 基于 Qwt License 1.0 发布，完整版权声明如下：

```
Qwt Widget Library
Copyright (C) 1997   Josef Wilgen
Copyright (C) 2002   Uwe Rathmann

Qwt is published under the Qwt License, Version 1.0.
```
