# 署名与上游

本页说明本仓库代码的来源、做过哪些修改，以及本项目与上游 Qwt 的关系。它是对仓库根目录许可证文件的补充，不替代许可证文件本身。

## 与上游 Qwt 的关系

Qwt 由 **Uwe Rathmann** 开发，托管在 SourceForge：<https://sourceforge.net/projects/qwt/>（文档：<https://qwt.sourceforge.io/>）。2026 年 12 月起，上游 git 仓库维护在 <https://github.com/uwerat/qwt>，详见 [SourceForge 新闻公告](https://sourceforge.net/p/qwt/news/2026/12/git-repository-moved-to-github/)。

上游 Qwt 仍在**积极维护**。Uwe 目前正在开发 Qwt 6.4 与上游的 Qwt 7.0，计划中的工作记录在[上游 GitHub Issues](https://github.com/uwerat/qwt/issues)中，CMake 也已是上游的一部分。

本项目从 Qwt 6.2.0 出发，是独立分叉，**与 Qwt 项目及其作者没有隶属、赞助或背书关系**。它不是上游 Qwt 6.x 的直接替代品，也不是上游的 Qwt 7.0。v7.9.0 选择性合并了上游 Qwt 6.3.0 的部分改动，整体仍保持基于 Qwt 6.2 的架构。

### 后续改名

本项目与上游的关系及项目名称已在 [uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30) 中与 Uwe Rathmann 沟通。Uwe 指出，“Qwt 7” 容易被误认为 Qwt 官方版本，尤其是在上游正在开发 Qwt 7.0 的情况下。因此本项目后续将会改名，不再使用 “Qwt 7” 或类似名称。

新名称尚未确定。仓库、CMake package、库名、头文件名以及 `Qwt*` 类名目前都保持不变，避免现有用户再经历一次源码或二进制层面的破坏性变更。改名完成后，[README](https://github.com/czyt1988/QWT/blob/dev/README-CN.MD) 与本页会同步更新。

### 与上游的合作

我们已在 [uwerat/qwt#30](https://github.com/uwerat/qwt/issues/30) 中说明了分叉的历史、更正了本仓库 README 此前“上游停止维护”的错误说法，并就命名与署名问题征求了意见。上游 Qwt 欢迎小而聚焦的 Pull Request；本分叉中具有普遍价值的独立改进也会以同样方式逐步提交上游，而不是要求上游合并整个分叉。

## Qwt 的来源与改动

本仓库中源自 Qwt 的部分基于 Qwt 6.2.0：

- 版权：Josef Wilgen（1997）、Uwe Rathmann（2002）
- 许可证：Qwt License, Version 1.0 —— 见 [`COPYING`](https://github.com/czyt1988/QWT/blob/dev/COPYING)

这是**经过修改的 Qwt 衍生版本**：大量已有文件被修改，并新增了许多文件；上游版权与许可证声明均予保留。相对 Qwt 6.2.0 的主要改动包括：

- **构建与结构**：CMake package 与三个库（`qwt::core`、`qwt::plot`、`qwt::plot3d`），兼容 Qt 5.12+ 与 Qt 6，C++11/C++17，以及全量与分模块的合并源文件。
- **2D 绘图**：`QwtFigure` 布局容器与保留式网格轨道、寄生轴与多坐标轴、重构的平移/缩放类、覆盖所有系列类型的数据拾取、坐标轴内置交互、箱线图、刻度朝内、`QwtPyPlot` 高层接口、科学 colormap 预设、颜色循环、SIMD 加速降采样和显式的 NaN 处理。
- **3D 绘图**：3D 模块的完整重构，见下一节。
- **上游 6.3.0 改动**：v7.9.0 选择性合并了单调曲线查询接口（`QwtPlotCurve::adjacentPoint()` / `interpolatedValueAt()`）、`QwtPlotIntervalCurve::TubeAsLines` 渲染器、`QwtSeriesData::firstSample()` / `lastSample()`、栅格折线无条件分段和 `QwtPlotOpenGLCanvas` 采样数处理。这是一次选择性合并，不是完整升级。

功能总览见 [Qwt 7.0 新特性](use-guide/qwt7-new-features.md)。

## QwtPlot3D 的来源与大幅重写

3D 模块最初是 Qt 3/4 时代由 **Michael Bieber** 编写的独立库 `QwtPlot3D`，代码取自 [SciDAVis/qwtplot3d](https://github.com/SciDAVis/qwtplot3d) 仓库，于 v7.1 合入本项目。

- 版权：Michael Bieber（2003–2005）
- 许可证：QwtPlot3D 许可证 —— 见 [`COPYING-qwtplot3D`](https://github.com/czyt1988/QWT/blob/dev/COPYING-qwtplot3D)

QwtPlot3D 许可证要求不得歪曲软件来源、修改后的版本必须明确标注为已修改且不得冒充原始软件，并且不得移除该声明。因此本页、README 与 3D 文档都将该模块明确标注为**经过大幅修改**，原始许可证与版权声明继续保留在仓库中。

自 7.3 系列起，该模块经历了大幅重写：

- 移除了 `Qwt3D` 命名空间；所有类位于全局作用域并使用 `Qwt3D` 前缀。
- 以 widget 为中心的“一个窗口一个数据集”设计改为 **Plot + Item** 架构：`Qwt3DPlot` 是渲染窗口，负责 GL 上下文、视图、光照和坐标系统，不持有绘图数据；`Qwt3DPlotItem` 是可绘制 item 的基类，通过 `attach()` / `detach()` 挂载。`Qwt3DSurface`、`Qwt3DBar`、`Qwt3DLine`、`Qwt3DWaterfall` 是具体 item，一个绘图可同时挂载多个 item。
- 渲染迁移到 VBO/VAO 与 GLSL 3.3 Core 着色器，使用 CPU 侧矩阵、纹理标签和 CPU 生成的几何；正常绘制不再使用固定管线，gl2ps 仅作为矢量导出时使用的兼容性路径保留。
- 移除了 drawable、mapping、color functor 指向顶层 widget 的原始反向指针；mapping 直接返回数据，颜色与主题对象改为值对象，drawable 接收渲染上下文。
- 新增了新的 item 类型、带预设的主题系统，以及把 core 的 colormap 预设接入 3D 曲面的 `Qwt3DColorMapColor` 适配器。网格索引约定也从旧版的 `z[column][row]` 改为行主序的 `data[row][column]`。

当前 3D 模块**已不是原始的 QwtPlot3D**，与早期 3D API 源码不兼容。原库的一些数据约定与数学代码仍在使用，Michael Bieber 的版权与许可证继续适用。参见 [3D 绘图简介](use-guide/3d/3d-plot.md)、[3D 绘图架构](use-guide/3d/3d-architecture.md)与 [3D 模块重构说明](dev-guide/plot3d-refactor.md)。

如果你是 Michael Bieber 或 QwtPlot3D 的维护者，希望调整这里的署名方式，请提交 issue。

## 内置的 gl2ps

3D 模块在 `src/plot3d/3rdparty/gl2ps/` 中内置了 **gl2ps**，用于 PDF/SVG/EPS 矢量导出：

- 版权：Christophe Geuzaine（1999–2020）
- 许可证：GL2PS License, Version 2 —— 见 [`src/plot3d/3rdparty/gl2ps/COPYING.GL2PS`](https://github.com/czyt1988/QWT/blob/dev/src/plot3d/3rdparty/gl2ps/COPYING.GL2PS)

gl2ps 源码采用 GNU LGPL v2 或更高版本与 GL2PS License 双许可；本仓库以 GL2PS License 分发。

## 许可证文件

| 文件 | 覆盖内容 |
|:-----|:---------|
| [`COPYING`](https://github.com/czyt1988/QWT/blob/dev/COPYING) | Qwt License, Version 1.0（源自 Qwt 的代码） |
| [`COPYING-qwtplot3D`](https://github.com/czyt1988/QWT/blob/dev/COPYING-qwtplot3D) | QwtPlot3D 许可证（3D 模块的来源） |
| [`src/plot3d/3rdparty/gl2ps/COPYING.GL2PS`](https://github.com/czyt1988/QWT/blob/dev/src/plot3d/3rdparty/gl2ps/COPYING.GL2PS) | GL2PS License, Version 2（内置的 gl2ps） |

如果你发现署名有误或不完整，请在 [GitHub](https://github.com/czyt1988/QWT/issues) 提交 issue，我们会尽快更正。
