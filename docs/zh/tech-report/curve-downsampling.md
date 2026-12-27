# LTTB 降采样算法原理与 QWT7 的 MinMax 桶实现

> **摘要** —— 当一条曲线的采样数远超画布的像素列数时，继续把每一个点交给光栅化器既昂贵又没有意义：绝大多数点共享同一个像素列，属于信息论意义上的冗余采样。屏幕的带宽瓶颈决定了能保留多少信息，保真度按像素列定义，用列包络度量。经典 LTTB（Largest Triangle Three Buckets）算法的三角形面积准则得到完整推导；QWT7 采用的 MinMax 桶变体把 LTTB 的"最大三角形"启发式替换为"每桶保留极值"的确定性规则，从而获得可证明的包络性质与 SIMD 友好的计算结构（AVX2/SSE4.2 运行时派发）。一组可复现的实验（8× 超采样光栅化度量）量化四种降采样策略在五种典型信号上的像素级保真度，后文再给出对应的代码实践。

> **摘要 — 核心结论**
>
> - 对百万级曲线，`FilterPointsMinMaxLTTB`（MinMax 桶，v7.4.2 及之前的 `FilterPointsLTTB` 默认）在 1,000,000 点上把重绘耗时从 262 ms/帧（3.8 FPS）降到 133 ms/帧（7.5 FPS），且在等输出预算的策略中保真度最高（`clean` 列占比 29%–97%，取决于信号）
> - MinMax 桶保留了经典 LTTB 的"视觉形状保持"优点，但提供了经典算法没有的确定性极值保留保证，并可使用 SIMD 指令加速逐桶 argmin/argmax（当前默认 `FilterPointsLTTB` 也带极值守卫，见 5.6、6.4 节）
> - 桶数的选择 $N_b = 2W$（每个像素列 2 个桶、4 个输出点）对应可视化的奈奎斯特极限：低于每列 0.5 周期的内容可被无失真复现

---

> **更新（v7.5.0）** —— `FilterPointsLTTB` 现在映射到真 LTTB 实现（`QwtPointMapper::LTTBReduce`，`qwtLttbReduce()`，见第 3 节）：最大三角形选择在映射后的屏幕坐标上进行，永远保留首尾样本，并能保住 MinMax 桶规则容易塌缩成竖线的窄峰形状。第 4 节分析的 MinMax 桶变体移到新增的 `FilterPointsMinMaxLTTB` 属性（`MinMaxReduce`）；下文的基准数据均由它测得。此外，当绘制不按整数像素对齐（例如开启抗锯齿）时，两个算法现在都保留亚像素精度，不再把降采样后的折线吸附到整数像素。

> **更新（当前开发版）** —— 默认 `FilterPointsLTTB` 在经典 LTTB 之上增加了**极值守卫**：第 1 趟分桶时同时记录每桶 y 最小/最大样本；第 2 趟面积选点后，把相对相邻选中点连线竖直偏离超过 1 设备像素的极值按原样本顺序补回，全局可见极值优先，补点总数不超过 `max(2, xPixels)`。主预算仍是 4W，输出上限为 `4*xPixels + max(2, xPixels)`（宽度正常时不超过 5W）。因此下文“经典 LTTB 无局部极值保证”描述的是不带守卫的经典算法；当前默认实现见 5.5、5.6 节。本文档同时补充了 AdaptiveColumnReduce 的原理（5.5 节）以及当前实现的整帧性能对比与选型指南（6.4 节）。

## 1. 引言：可视化带宽的瓶颈

### 1.1 问题陈述

设时间序列（或任意按 $x$ 单调排列的曲线）为

$$
P = \left\{ (x_i,\, y_i) \right\}_{i=0}^{N-1}, \qquad x_0 < x_1 < \cdots < x_{N-1}
$$

曲线最终要画在宽度为 $W$（像素列）的画布上。坐标映射是仿射变换：

$$
X_i = x_0' + (x_i - x_{\min})\, \frac{x_1' - x_0'}{x_{\max} - x_{\min}},
\qquad Y_i = y_0' + (y_i - y_{\min})\, \frac{y_1' - y_0'}{y_{\max} - y_{\min}}
$$

其中 $x_0', x_1'$ 是画布左右边缘的像素坐标。**降采样问题**是：给定 $P$ 与输出预算 $M \ll N$，求子序列 $P' = \{(x_{j_k}, y_{j_k})\}_{k=0}^{M-1}$（或一般折线），使得绘制 $P'$ 与绘制 $P$ 在视觉上不可区分，即"视觉等价"：

$$
P' \approx_{\text{visual}} P \quad \Longleftrightarrow \quad \mathcal{R}(P') \approx \mathcal{R}(P)
$$

其中 $\mathcal{R}(\cdot)$ 是光栅化算子（把折线变换到像素集合）。由于像素是离散的，视觉等价实质上要求两条折线在每个像素列内的竖直覆盖范围一致（下文第 2 节给出精确定义）。

### 1.2 输入有多冗余：可视化的奈奎斯特极限

一个像素列只能表现约 $\pm 0.5$ 列宽的空间频率。把数据视为以像素为单位的序列，其可分辨的最高频率（奈奎斯特频率）为

$$
f_{\text{Nyquist}} = \frac{1}{2 \cdot \Delta x_{\text{pixel}}} \quad \text{[周期/像素列]}
$$

当 $N \gg W$ 时，平均每个像素列落入 $N/W$ 个采样点。这些点携带的空间频率远高于 $f_{\text{Nyquist}}$，对最终的像素输出没有贡献，只会让光栅化器做无用功：坐标变换、浮点运算、线段求交、抗锯齿混合，全部按 $N$ 次计算。实测（[`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench)，680×490 画布、100 万点、100 帧）：

| 方法 | 总耗时 (ms) | 单帧 (ms) | FPS |
|------|------------|-----------|-----|
| 无降采样 | 26,212 | 262.1 | 3.8 |
| `FilterPoints`（去重复） | 44,472 | 444.7 | 2.2 |
| `FilterPointsAggressive`（Quad 归并） | 17,539 | 175.4 | 5.7 |
| `FilterPointsPixel`（像素列归并） | 23,216 | 232.2 | 4.3 |
| **`FilterPointsMinMaxLTTB`（MinMax 桶）** | **13,349** | **133.5** | **7.5** |

（数据来自 QWT7.2.1 + Qt 5.15.16 的 renderbench 示例；不同硬件上绝对数值有差异，相对关系一致。）

上表的数字由独立仓库 [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark) 中的基准程序 [`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench) 实测而来，它专门用于对比各种降采样算法：

![renderbench 示例：五种降采样算法的实时基准对比](../../assets/screenshots/renderbench.png)

界面从左到右分别是：

- **控制面板**：`Points`（1,000 – 10,000,000，默认 1,000,000）、`Frames`（10 – 1000，默认 100）、`Wave`（平滑波 / 白噪声）、`Method`（`None` / `FilterPoints` / `FilterPointsAggressive` / `FilterPointsPixel` / `FilterPointsLTTB` / `FilterPointsMinMaxLTTB` 六种绘制方式），以及 `Run`（单跑当前方法）与 `Run All (Compare)`（批量对比；当前实现只遍历前 5 种方法，`FilterPointsMinMaxLTTB` 需单独运行）；
- **绘图区**：数据由 `WindowedSeriesData` 在滚动的窗口内按需生成，X 轴跟随窗口，因此每次重绘的工作量与真实的滚动场景一致；
- **报告对话框**：跑完自动弹出 Markdown 报告，含环境（QWT/Qt 版本、画布尺寸）、参数与所跑各方法的耗时 / 帧率汇总，可一键复制。

除了测速，这个例子的更大价值是肉眼对比：把 `Method` 在 `FilterPointsLTTB` 与 `FilterPointsPixel` 之间反复切换，同一批数据下窄峰的保存方式差异（见第 4.4 节与第 6 节表 1）会直接显现在眼前。

`FilterPoints` 反而比不降采样更慢：它只剔除完全重合的像素点，百万点里几乎没有完全重合的点，过滤检查本身成了额外开销。降采样必须真正做出合并决策，而不是筛选。

### 1.3 降采样算法的一般框架

绘制管线中的降采样分为两个阶段：

1. **可见区间裁剪**：通过二分把数据索引范围 $[\,\text{from}, \text{to}\,]$ 缩窄到落入画布的 $[\,\text{visFrom}, \text{visTo}\,]$（对单调 $x$ 数据，$O(\log N)$）；
2. **桶化缩减**：把可见区间划分成 $N_b$ 个桶，每个桶输出少量代表点。

两种主流思路：

- **像素域分桶**（`FilterPointsPixel`）：桶 = 像素列（空间均匀），输出每列首/最小/最大/末 4 点；
- **索引域分桶**（`FilterPointsLTTB` / `FilterPointsMinMaxLTTB`）：桶 = 等样本数段（索引均匀）；LTTB 每桶输出最大三角形面积点，MinMax 每桶输出极值点。

第 3、4 节分别展开这两种思路；二者在"给每个像素列多少输出点"上共享同一个预算 $4W$（每列 4 点），差别在于桶的形状与代表点的选取方式。

下图把四种策略在同一窄峰附近放大对比（左上为全量光栅化的参考结果）：

![四种降采样策略在窄峰处的像素级对比：参考、均匀抽样、经典 LTTB、MinMax 桶](../../assets/algorithms/fig_lttb_overview.png)


## 2. 保真度度量：列包络（envelope）

像素化的直接后果：人类无法分辨同一像素列内的水平细节，因此按像素列定义保真度是自然的。

**定义（列包络）** 设折线 $L$ 在画布上的覆盖像素为 $\mathcal{C}(L) \subseteq \mathbb{Z}^2$，则像素列 $c$ 的包络为

$$
\mathrm{Env}_c(L) = \left[\, \min_{(c,r)\in\mathcal{C}(L)} r,\; \max_{(c,r)\in\mathcal{C}(L)} r \,\right]
$$

即折线在该列实际涂到的行范围（把曲线涂成 1 像素宽的线）。两条折线视觉等价的必要条件是其列包络一致。

**定义（覆盖率）** 给定参考折线 $L^*$（即原始 $N$ 点折线的光栅化结果），降采样折线 $L'$ 在该列的**覆盖率**定义为包络的重叠比例：

$$
\mathrm{Cov}_c = \frac{\left|\, \mathrm{Env}_c(L^*) \cap \mathrm{Env}_c(L') \,\right|}{\left|\, \mathrm{Env}_c(L^*) \,\right|}
$$

**定义（干净列）** 若 $\mathrm{Env}_c(L^*)$ 与 $\mathrm{Env}_c(L')$ 的上下界之差都不超过 1 个像素行，称该列为**干净列**。`clean` 指标 = 干净列占所有有内容列的比例。这是一个"像素级精确"的强指标。

下文的数值一律按 8×8 超采样光栅化计算（见第 6 节），以消除像素边界归因的伪差。

## 3. 经典 LTTB 算法

### 3.1 来源与直觉

LTTB（Largest Triangle Three Buckets，三桶最大三角形）由 Steinarsson 于 2013 年在冰岛大学的硕士论文 *Downsampling Time Series for Visual Representation* 中提出，是目前时序可视化领域最常用的降采样算法之一。

核心直觉：一个点对视觉形状的贡献，可以用它与前后两个"骨架点"围成的三角形面积来衡量。面积越大，说明该点偏离了由前一点和下一段趋势所确定的直线，越值得保留。LTTB 是一个贪心算法：每次只为一个桶选点，且只依赖"上一个已选点"与"下一个桶的质心"。

### 3.2 三桶几何

![LTTB 三桶几何：当前桶的每个候选点与上一点 a、下一桶质心 c 构成一个三角形](../../assets/algorithms/fig_lttb_triangle.png)

设已选出的上一点为 $a$。当前桶 $B_i$ 内所有点都是候选；下一个桶 $B_{i+1}$ 不参与选点，但它的**质心** $c$（重心）充当"未来趋势的方向"：

$$
c = \left( \bar{x}_{B_{i+1}},\, \bar{y}_{B_{i+1}} \right) = \left( \frac{1}{|B_{i+1}|}\sum_{j\in B_{i+1}} x_j,\; \frac{1}{|B_{i+1}|}\sum_{j\in B_{i+1}} y_j \right)
$$

> 用质心而不是单点，是为了让"趋势"对桶内噪声稳健：单个代表点可能恰在噪声尖峰上，质心则平滑掉了它。

对每个候选 $p \in B_i$，构造三角形 $\triangle(a, p, c)$，其面积由**鞋带公式**（shoelace formula）给出：

$$
A(p) = \frac{1}{2} \left| a_x c_y + p_x a_y + c_x p_y - a_y p_x - c_y a_x - p_y c_x \right|
$$

实践中更常用的等价形式（以 $a$ 为参照点展开）：

$$
A(p) = \frac{1}{2} \left| (a_x - c_x)(p_y - a_y) - (a_x - p_x)(c_y - a_y) \right|
$$

几何意义：面积 = $\frac{1}{2}\left| \overrightarrow{ac} \right| \times$ 点 $p$ 到直线 $ac$ 的距离。因此最大化面积 = 选择偏离"上一点 → 未来质心"连线最远的点，也就是对形状贡献最大的点。数学上，三点围成的有向面积等于叉积：

$$
2A = \left| \det \begin{pmatrix} a_x & a_y & 1 \\ p_x & p_y & 1 \\ c_x & c_y & 1 \end{pmatrix} \right|
= \left| (a - c) \times (p - a) \right|
$$

### 3.3 算法

除首尾点固定保留外，把中间 $N-2$ 个点划分为 $M-2$ 个尽量等长的桶：

**算法 1**：经典 LTTB

```text
输入: 序列 P[0..N-1]，输出预算 M（2 <= M <= N）
输出: 保留点的索引序列

1. 保留 P[0]；令 every = (N-2) / (M-2)
2. 对 i = 0 .. M-3：
   a. 下一桶范围为 [ floor((i+1)*every)+1, floor((i+2)*every)+1 )，计算质心 c
   b. 当前桶范围为 [ floor(i*every)+1, floor((i+1)*every)+1 )
   c. 在 B_i 中选取使 A(p) 最大的点 p*，加入输出，令 a = p*
3. 保留 P[N-1]
```

**复杂度**：单遍扫描，$O(N)$ 时间、$O(M)$ 输出空间；每步需要下一桶的质心，因此是"桶对桶"的两阶段滑窗，常数因子很小。

### 3.4 性质

1. **贪心最优性**：在每个桶内，LTTB 选择局部"形状贡献"最大的点。它不保证全局最优（全局最优需要对所有 $M$ 元组比较，是指数级问题），但经验上在所有简单策略中最接近原始形状。
2. **极值不保（仅指经典算法）**：经典 LTTB 不保证保留任何局部极值，一个孤立尖峰只有当它的三角形面积足够大时才会被选中，这是它最危险的失效模式。QWT 当前默认的 `FilterPointsLTTB` 在面积选择之后增加极值守卫（见 5.6 节），对可见的显著极值与全局极值提供有界补点保护；经典算法本身仍如上所述。
3. **索引均匀分桶**：桶按索引等分，因此数据密集区域与稀疏区域获得相同的桶数，输出点在 $x$ 方向上自适应分布，这是它与按像素分桶的本质区别。

### 3.5 失效模式：尖峰对

考虑间隔 2 个样本的上冲/下冲尖峰对（±3.5，宽度 2 个采样）：

![经典 LTTB vs MinMax 桶：尖峰对](../../assets/algorithms/fig_lttb_spikes.png)

当一对尖峰落入同一个桶时，向上尖峰与向下尖峰各自构成面积相近的三角形，但 LTTB 每个桶只选一个点，两个方向中必有一个被丢弃：绘制结果要么只剩上冲、要么只剩下冲，尖峰对的包络被拦腰截断。实验测量（第 6 节）：在 100,000 点、含 24 个尖峰对的信号上，经典 LTTB 的列包络误差 p99 达 228 像素行（整根尖峰丢失），只有 59% 的列是干净列。

> 这直接促成了 QWT7 的 MinMax 桶变体：把"每桶一个最大面积点"换成"每桶两个极值点"，从机制上消除这类失效。

## 4. QWT7 的 MinMax 桶变体

### 4.1 定义

`QwtPlotCurve::FilterPointsMinMaxLTTB` 在内部映射为 `QwtPointMapper::MinMaxReduce`，调用 `qwtMinMaxBucketReduce()`。（v7.4.2 及之前的 `FilterPointsLTTB` 默认也走该标志；自 v7.5.0 起它改映射到 `LTTBReduce` / `qwtLttbReduce()`。）它与经典 LTTB 共享"索引域等样本数分桶"的骨架，但代表点从"最大三角形面积点"改为桶内 $y$ 的最小值与最大值：

设可见样本数为 $n = \text{visTo} - \text{visFrom} + 1$，画布宽度为 $W$，定义

$$
N_b = \max\left(2,\, 2W \right), \qquad
s = \frac{n}{N_b}
$$

第 $b$ 个桶为样本索引区间

$$
B_b = \left\{ i \in \mathbb{Z} :\; \text{visFrom} + \lfloor b s \rfloor \;\le\; i \;\le\; \text{visFrom} + \lfloor (b+1) s \rfloor - 1 \right\}, \qquad b = 0, \ldots, N_b - 1
$$

（相邻桶无缝衔接、覆盖全部可见样本：$\bigcup_b B_b = [\text{visFrom},\,\text{visTo}]$。）

每个桶输出两个点，按索引顺序排列：

$$
i_{\min}(b) = \operatorname*{arg\,min}_{i \in B_b} y_i, \qquad
i_{\max}(b) = \operatorname*{arg\,max}_{i \in B_b} y_i
$$

$$
\text{out} \gets \left( x_{i_{\min}(b)},\, y_{i_{\min}(b)} \right),\; \left( x_{i_{\max}(b)},\, y_{i_{\max}(b)} \right), \quad \text{按 } i_{\min}(b) \le i_{\max}(b) \text{ 排列}
$$

若两点重合（$y_{\min} = y_{\max}$ 且 $x_{\min} = x_{\max}$，即桶内所有点相同），只输出一个点。

**算法 2**：QWT7 MinMax 桶降采样（`qwtMinMaxBucketReduce`）

```text
输入: 可见序列 [visFrom..visTo]，线性映射 xMap/yMap，画布宽度 W
输出: 降采样折线

1. 若 n <= 2 * N_b：点数太少，回退到普通映射（整数对齐时 qwtMapPointsQuad，
   否则 qwtMapPointsNoRound，保留亚像素精度）
2. 桶数 N_b = max(2, 2W)；桶大小 s = n / N_b
3. 对每个桶 b = 0 .. N_b-1：
   a. 区间 [ floor(b*s), floor((b+1)*s) - 1 ]
   b. 求桶内 y 的 argmin 与 argmax（数据域比较，非像素域！）
   c. 输出两个极值点（屏幕坐标 = round(数据 x/y 经 xMap/yMap 变换)），
      按索引顺序排列；重合则只输出一个
4. 若数据源支持原始指针（QwtPointArrayData 等）且无 NaN：
   第 3b 步改用 qwtSimdArgMinMax（AVX2/SSE4.2/标量 运行时派发）
```

### 4.2 与经典 LTTB 的关系

| | 经典 LTTB | QWT7 MinMax 桶 |
|---|---|---|
| 选点准则 | 最大三角形面积（依赖下一桶质心） | 桶内 $y$ 极值（无跨桶依赖） |
| 遍历 | 两阶段滑窗（先算质心再选点） | 单遍，每桶独立 |
| 极值保留 | 否：不保证（QWT 的 `FilterPointsLTTB` 另有极值守卫，见 5.6 节） | 是：每桶极值必然保留 |
| 尖峰对 | 否：系统性丢弃（同桶二选一） | 是：上冲下冲同时保留 |
| SIMD 化 | 面积比较难以向量化 | argmin/argmax 天然可向量化 |
| NaN 语义 | 需要显式处理 | 预扫描 + NaN-aware 标量分支兜底；内核级 IEEE-754“天然忽略”不可靠（见 5.4 节与[SIMD 基准篇](simd-argminmax.md)） |

MinMax 桶是对 LTTB 的确定性近似：两者都以"索引域等数分桶 + 保留形状代表点"为骨架，区别在于代表点的选取准则。把面积准则换成极值准则之后，算法获得三个可证明的性质。

### 4.3 三条性质命题

**命题 1（全局极值保留）** MinMax 桶输出折线的 $y$ 值域与输入一致：

$$
\min_i y_i,\; \max_i y_i \;\in\; \left\{ y : \exists (x,y) \in \text{out} \right\}
$$

*证明*：全局最小值落在某个桶 $B_{b^*}$ 内，因而必是该桶的 $\operatorname*{arg\,min}$，被原样输出（即使与最大值重合，$y$ 值也保持不变）。$\square$

这是经典 LTTB 不具备的强保证：任何孤立尖峰只要是其所在桶的极值，就必然出现在输出中，尖峰对的双向笔画都会保留（上图右）。

**命题 2（无自交）** 对 $x$ 单调的输入，输出点按索引顺序排列，因此输出折线的 $x$ 坐标非降，折线不自交、不回溯。

**命题 3（分辨率与奈奎斯特匹配）** 设可见 $x$ 跨度为 $X$，则每桶在 $x$ 方向覆盖 $\Delta x_b \approx X/N_b = X/(2W)$，即半个像素列。每个桶输出上下两个极值点，相当于以每列 2 个极值对的采样率捕获包络；对周期大于 1 列（低于显示奈奎斯特频率）的震荡，每个波峰与波谷都能被完整捕获，包络不被截断。近奈奎斯特频率的内容（周期 1–2 列）仍保持极值，但桶间连线会有有限的弦偏差（见 6.3 节讨论）。

### 4.4 与 PixelColumnReduce（像素列桶）的对比

| | MinMax 桶（LTTB） | 像素列桶（Pixel） |
|---|---|---|
| 分桶维度 | 数据索引（等样本数） | 像素列（空间） |
| 代表点 | 桶内 $y$ 极值（真实 $x$ 保留） | 列内 first/min/max/last，极值放固定亚像素位（+0.25/+0.75） |
| 输出预算 | 2 点/桶 = 4W | ≤ 4 点/列 = 4W（通常 2） |
| $x$ 精度 | 经映射 + 取整，**无系统性偏移** | 固定 ±0.25 列偏移（对非对齐渲染有偏） |
| $y$ 比较域 | 数据域（双精度） | 像素域（整数） |
| 空间复杂度 | $O(N_b)$ | $O(W)$ |
| 适用性 | 通用（含浮点输出、导出、抗锯齿） | 整数对齐的 widget 渲染 |

关键差异：MinMax 桶在数据域比较 $y$，输出点的 $x$ 是真实数据位置的映射；像素列桶在像素域比较整数 $y$，并把极值钉在列内固定亚像素位置。前者的输出在浮点路径（`QPolygonF`，如 SVG/PDF 导出、非取整绘制）下是几何精确的；后者是专为整数光栅化优化的。

## 5. 工程实现

### 5.1 渲染管线中的位置

下图给出采样点在渲染管线中的完整路径：先由 `qwtFindVisibleRange` 二分裁剪可见区间，再按 `QwtPointMapper` 的标志优先级选择归约分支，最终生成的 `QPolygonF` 折线交给渲染平滑、裁剪与 `QPainter`。

```mermaid
flowchart TB
    A["QwtSeriesData&lt;QPointF&gt;<br/>N 个数据点"] --> B["qwtFindVisibleRange<br/>二分裁剪可见区间<br/>(单调 x，O(log N))"]
    B --> C{"QwtPointMapper 标志优先级"}
    C -->|"PixelColumnReduce"| D["qwtPixelColumnReduce<br/>≤ 4W 点"]
    C -->|"MinMaxReduce"| E["qwtMinMaxBucketReduce<br/>≈ 4W 点"]
    C -->|"LTTBReduce"| E2["qwtLttbReduce<br/>≈ 4W 点"]
    C -->|"WeedOutIntermediatePoints"| F["qwtMapPointsQuad<br/>两遍 Quad 归并"]
    C -->|"WeedOutPoints"| G["qwtToPolylineFiltered<br/>去重复"]
    C -->|"默认(无标志)"| H["qwtToPoints<br/>全量变换"]
    D --> I["QPolygonF 折线"]
    E --> I
    E2 --> I
    F --> I
    G --> I
    H --> I
    I --> J["渲染平滑<br/>(see 曲线平滑篇)"]
    J --> K["裁剪 / 拟合 / QPainter"]

    style E fill:#fdecea,stroke:#d62728
    style D fill:#e8f5e9,stroke:#2ca02c
```

`QwtPlotCurve::drawLines()`（`src/plot/qwt_plot_curve.cpp`）把用户级绘制属性映射为映射器标志：

| 用户级 `PaintAttribute` | 内部 `TransformationFlag` | 生效条件 |
|---|---|---|
| `FilterPoints` | `WeedOutPoints` | 恒生效 |
| `FilterPointsAggressive` | `WeedOutIntermediatePoints` + `WeedOutPoints` | 仅当整数对齐取整（`doAlign`） |
| `FilterPointsPixel` | `PixelColumnReduce` | 恒生效 |
| `FilterPointsLTTB` | `LTTBReduce` | 恒生效 |
| `FilterPointsMinMaxLTTB` | `MinMaxReduce` | 恒生效 |

`toPolygonF()` 中的选择优先级（`src/plot/qwt_point_mapper.cpp:1502`）：

> `PixelColumnReduce` > `LTTBReduce` > `MinMaxReduce` > `WeedOutIntermediatePoints` > `WeedOutPoints`

即同时开启多个属性时，像素列桶覆盖 LTTB，LTTB 覆盖 MinMax 桶，MinMax 桶覆盖 Quad 归并，依此类推。默认开启 `ClipPolygons | FilterPointsLTTB`。

### 5.2 可见区间裁剪：二分搜索

对单调 $x$ 且线性映射的数据，可见区间由两次二分确定：

$$
i_{\text{left}} = \min\left\{ i : x_i \ge \min(x_0', x_1') \right\}, \qquad
i_{\text{right}} = \max\left\{ i : x_i \le \max(x_0', x_1') \right\}
$$

各向外扩 1 个点作为交叠。单调性用至多 50 个均匀探针点快速验证（非单调或非线性映射则跳过，退化为全区间扫描）。复杂度 $O(\log N) + O(50)$：当 $N = 10^7$ 而可见窗口只有 $10^4$ 点时，这一层把降采样的输入缩小了三个数量级。

### 5.3 三重路径

`qwtMinMaxBucketReduce` 按数据源的能力选择三条路径：

```mermaid
flowchart TD
    A["桶循环开始"] --> B{"线性映射且能提取<br/>原始 Y 指针?"}
    B -->|"否"| C["通用路径<br/>虚函数 sample(i) 逐点访问"]
    B -->|"是"| D["非有限 y 预扫描<br/>(可见区间一遍)"]
    D --> E{"区间内存在非有限 y?"}
    E -->|"否"| F["SIMD 快速路径<br/>qwtSimdArgMinMax(raw.y+start, count)<br/>+ 每桶 x 后置校验"]
    E -->|"是"| G["标量快速路径<br/>原始指针 + isfinite 双坐标检查"]

    style F fill:#e8f5e9,stroke:#2ca02c
    style G fill:#fff3e0,stroke:#ff9800
    style C fill:#eceff1,stroke:#607d8b
```

- **SIMD 快速路径**：数据源是 `QwtPointArrayData<double>`、`QwtCPointerData<double>`、`QwtValuePointData<double>`、`QwtCPointerValueData<double>` 之一时，通过 `dynamic_cast` 提取连续的 `double*` 数组，每个桶一次 `qwtSimdArgMinMax()` 拿到 argmin/argmax。$y$ 值比较在数据域进行，屏幕坐标单独变换。每桶输出前对胜出样本的 $x$ 做 `isfinite` 后置校验（仅当存在原始 $x$ 指针）：x 为 NaN/Inf 的胜出样本会经 `qRound(NaN)=0` 产出伪顶点，命中时该桶改用标量循环重算。
- **标量快速路径**：存在非有限 $y$ 时，SIMD 语义与"忽略 NaN"不符（见 5.4），退化为逐元素比较 + `!std::isfinite` 双坐标检查（x 或 y 非有限的样本都跳过，与通用路径语义一致）。
- **通用路径**：无法提取原始指针时，逐点调用虚函数 `sample(i)`，每桶线性扫描维护 min/max。

只有 $y$ 值的数据（`setRawSamples(yData, size)`）没有 $x$ 指针：屏幕 $x$ 直接用样本索引计算 $sx = \text{round}(i \cdot xCnv + xOff)$。

`qwtLttbReduce()`（v7.5.0 起为真 LTTB；当前开发版带极值守卫，见 5.6 节）在流水线中的位置相同：两趟扫描（先桶均值并记录每桶极值，后三角形选择），数据源支持原始指针快路径，否则走通用 `sample()` 路径，没有 SIMD 变体，因为面积判据不像 argmin/argmax 那样易于向量化。它的基础桶预算为 $N_b = 4W$、每桶输出一个面积代表点，与 MinMax 的 $2 \times 2W$ 输出预算相当；极值守卫最多再补 `max(2, xPixels)` 个点（正常情况下即至多 W 个），因此输出上限是 5W 而不是无界增长。

### 5.4 SIMD 加速：向量化 argmin/argmax

`qwt_simd_argminmax.h/.cpp`（位于 `src/core/`；v7.5.1 起 AVX2 内核独立在 `qwt_simd_argminmax_avx2.cpp` 并以 `/arch:AVX2` 编译，见[SIMD 基准篇](simd-argminmax.md) 4.5b）提供通用的 SIMD argmin/argmax，运行时 CPUID 检测一次，函数指针静态派发：

| CPU 特性 | 向量宽 | 每轮元素 | 核心指令 |
|---|---|---|---|
| AVX2 | 256 bit | 4 × double | `_mm256_loadu_pd` / `_mm256_cmp_pd` / `_mm256_blendv_pd` / `_mm256_min_pd` |
| SSE4.2 | 128 bit | 2 × double | `_mm_loadu_pd` / `_mm_cmp_pd` / `_mm_blendv_pd` / `_mm_min_pd` |
| 标量 | — | 1 × double | 普通比较 |

向量化内循环的数学结构：并行维护 4（或 2）个 lane 的跑者值向量与索引向量：

$$
\mathbf{m}^{(k+1)}_j = \min\left( \mathbf{m}^{(k)}_j,\, v_{4k+j} \right), \qquad
\mathbf{i}^{(k+1)}_j = \begin{cases} 4k + j & v_{4k+j} < \mathbf{m}^{(k)}_j \\ \mathbf{i}^{(k)}_j & \text{otherwise} \end{cases}
$$

比较用有序谓词 `_CMP_LT_OQ`（ordered, quiet）：$\mathrm{NaN} < x$ 与 $x < \mathrm{NaN}$ 均为假，NaN 永远不会赢得比较。但值向量走的 `minpd`/`maxpd` 硬件指令在任一操作数为 NaN 时返回第二操作数，NaN 可覆盖累加值，待后续真值将其恢复后便与索引向量脱节。因此 NaN 不会污染值结果（输出值仍是某个真实元素，尽管极值可能丢失），但索引语义在多 lane 归约下不可靠，存在索引指向 NaN 元素的组合输出（定量矩阵见[SIMD 基准篇](simd-argminmax.md) 2.3 节），这正是渲染管线必须先做 NaN 预扫描的原因。向量循环结束后做水平归约（跨 lane 求最小/最大），尾部不足一个向量宽的元素由标量循环收尾。最后若公开入口看到的结果仍含 NaN（例如全 NaN 输入），返回哨兵值 $\{0, 0, \text{DBL\_MAX}, -\text{DBL\_MAX}\}$。

```cpp
// src/core/qwt_simd_argminmax_avx2.cpp —— AVX2 路径的核心循环
__m256d minVec    = _mm256_set1_pd(DBL_MAX);
__m256d maxVec    = _mm256_set1_pd(-DBL_MAX);
__m256d minIdxVec = _mm256_set_pd(3.0, 2.0, 1.0, 0.0);
__m256d maxIdxVec = _mm256_set_pd(3.0, 2.0, 1.0, 0.0);

for (; i + 4 <= count; i += 4) {
    const __m256d vals   = _mm256_loadu_pd(data + i);
    const __m256d curIdx = _mm256_set_pd(i + 3.0, i + 2.0, i + 1.0, i + 0.0);

    const __m256d cmpMin = _mm256_cmp_pd(vals, minVec, _CMP_LT_OQ);
    minIdxVec            = _mm256_blendv_pd(minIdxVec, curIdx, cmpMin);
    minVec               = _mm256_min_pd(minVec, vals);

    const __m256d cmpMax = _mm256_cmp_pd(vals, maxVec, _CMP_GT_OQ);
    maxIdxVec            = _mm256_blendv_pd(maxIdxVec, curIdx, cmpMax);
    maxVec               = _mm256_max_pd(maxVec, vals);
}
```

*为什么需要 NaN 预扫描？* SIMD 路径与标量路径在"存在 NaN"时的输出语义不同：标量路径可以跳过 NaN 并把非 NaN 极值作为结果；SIMD 的 min/max 指令对 NaN 的行为是返回另一操作数（$\min(\mathrm{NaN}, x) = x$），但多 lane 之间无法保证"全局第一个非 NaN"的索引语义。预扫描一遍（$O(n)$，与桶循环同阶）换来语义一致与分支消除，用一遍顺序扫描替代了每桶的分支判断。

**加速比**：AVX2 单桶 argmin/argmax 相对标量理论 3–4×；但对桶内样本很少的输入（AVX2 内核独立编译后的实测判据为 < 8 元素/桶，见[SIMD 基准篇](simd-argminmax.md) 4.5b），向量加载与水平归约的固定开销可能抵消并行收益，这也是 4.1 节"$n \le 2N_b$ 时回退普通映射"阈值存在的原因之一。

### 5.5 AdaptiveColumnReduce：密度门控的有序像素列削减

`qwtAdaptiveColumnReduce()`（v7.5.1 起，对应 `FilterPointsAdaptive` / `QwtPointMapper::AdaptiveColumnReduce`）不按样本数分固定数量的桶，而是按**设备像素列**聚类，并让输出点数跟随曲线在屏幕上的竖直行程。它是为"每个峰有大量过采样样本的平滑曲线"设计的；逻辑如下：

1. **密度门控**：记设备像素列预算 `xPixels = round((xMap.p2()-xMap.p1())*dpr)+1`。若可见有效样本数 $n \le 2\cdot xPixels$（约每列不超过 2 个样本），直接 1:1 映射全部样本，不做任何削减，因此放大后总能恢复原始采样。
2. **按列分簇**：否则把相邻且映射后位于同一设备像素列（`qRound(px*dpr)` 相等）的连续样本作为一个簇。扫描每个簇一次，记录首样本、尾样本、簇内 y 最小/最大样本（带真实亚像素坐标）、有效样本数与竖直跨度 `span`（单位：设备像素）。
3. **平坦簇**：只有 1 个样本、或 `span <= 1` 设备像素的簇只输出首样本。一列内的单调缓坡因此塌成一个点。
4. **保形有序选择（默认路径）**：对更高的簇，保留首样本；按原始样本顺序，凡其设备像素 y 与上一个保留点的 y 相差至少 1 像素的样本都保留；最后保留尾样本。输出的每个点都是真实样本，保留原始顺序和真实亚像素坐标，竖直偏差被限制在 1 设备像素以内；连接下一列的弦与未降采样折线画出的弦一致，因此不会出现像素列包围盒算法那样的"斜坡变台阶"。
5. **高频噪声回退**：容差选择另有一个数量上限 `K = 4 + round(span)`。若一个簇内满足容差的点超过 `K` 个（典型于同一列内的高频噪声），就放弃有序选择，改用有序的首/最小/最大/尾四点包络：首、尾固定，min/max 按靠近首或尾的方向排列。这样每个簇最多输出 `K+1` 个点，噪声不会把单列输出撑到样本数。

**预算与代价**：Adaptive 没有"宽度乘以常数"的硬预算。最坏情况下每列可输出约 `K+1 = 5 + span` 个点，总输出随**竖直像素行程**增长，而不是随输入点数或宽度增长。对简单平滑光谱，这种行程往往小于 4W，Adaptive 会输出比 LTTB 更少的点；但对密集多峰、高频振荡或全幅噪声数据，它可能明显超过 4W。实测（984 px 逻辑宽度、DPR=1）：一组窄峰测试数据输出 12,631 点（原 LTTB 3,656）；1.23M 合成光谱只输出 2,477 点（LTTB 为 3,656）；1M 的 50 周期正弦输出 73,391 点（LTTB 为 3,656）。mapper 阶段 Adaptive 不需要面积计算，常见数据上的耗时通常低于 LTTB；整帧则取决于最终输出点数，可能比 LTTB 快，也可能慢数倍，见 6.4 节。

NaN/Inf 样本在映射阶段被跳过（与其它削减路径一致）；`RoundPoints` 开启时输出顶点按 `dpr` 取整到设备像素网格，关闭时保留真实亚像素坐标。

### 5.6 极值守卫：当前 `FilterPointsLTTB` 的 4W + W 设计

3.5 节的失效模式来自经典 LTTB 的面积准则：每个桶只留一个面积最大点，桶内极值可能在不相邻的桶边界相位下被跳过。当前默认的 `qwtLttbReduce()` 保留经典 $4W$ 桶的面积选择作为基折线，并在其上增加一个确定性的**极值守卫**：

1. **第 1 趟（同时算均值和极值）**：在计算每桶坐标均值、有效样本数的同一遍循环中，记录该桶 y 最小（`minIndex`）与 y 最大（`maxIndex`）样本的下标、映射坐标和值。每个有效样本只增加两次比较，不额外调用 `sample()` 或坐标变换。
2. **第 2 趟（面积选择）**：与经典 LTTB 完全相同：首桶保留全局首个有效样本，中间桶保留与"上一个已选点和下一有效桶均值"构成最大三角形面积的点，末桶保留全局最后一个有效样本。基折线每个有效桶一个点，预算仍为 $4W$。
3. **计算偏差**：对每桶的 min/max 极值（若已经等于该桶面积点、首样本或末样本则跳过），把它与基折线在该处的弦比较：若极值样本在面积点之前，弦由"上一个非空桶面积点 → 当前桶面积点"确定；在面积点之后，则由"当前桶面积点 → 下一个非空桶面积点"确定。偏差 `error` 取映射坐标下的竖直距离；数据通常按 x 单调，弦在候选点 x 处线性插值，退化（竖直弦）或非单调 x 时回退到较近端点。偏差不超过 `1/dpr` 个绘制坐标单位（即 1 设备像素）的极值不会丢可见形状，直接忽略。
4. **优先级与硬预算**：候选极值按"全局可见 min/max 最优先，其次 error 从大到小，同 error 按桶号、样本号"排序。实现用一个小顶堆只保留最优的 `max(2, xPixels)` 个候选（xPixels 为设备像素列数）：宽度正常时最多每列多 1 个点，全局 min/max 各自占用最高优先级（预算至少为 2，足以同时保留二者）。因此输出总数被严格限定为

   $$M_{\max} = 4\cdot xPixels + \max(2, xPixels) \le 5\cdot xPixels \quad (xPixels \ge 2).$$

5. **有序合并**：选中的补点按其所在桶、样本顺序插回基折线（样本号小于当前桶面积点的排在其前，其余排在其后），输出仍是按样本顺序访问原始样本的子序列；连续映射到同一坐标的重复点仍像原来一样合并。首尾样本的端点保证不变。

**性质与边界**：全局可见最大/最小样本只要没有被基折线准确画出（偏差超过 1 设备像素）就一定会进入输出；某个桶的极值只要偏差超过阈值，就与其他候选按误差竞争预算，误差最大的那些会被保留。该守卫不是"每桶无条件保留 min/max"：预算固定为 $W$ 个补点，噪声/密集多峰中误差很小的额外极值可能仍被舍弃——这是为保持 4W+W 可预期性能所做的取舍。相对地，`FilterPointsMinMaxLTTB` 仍是无条件保留每桶 min/max 并走 SIMD 的确定性极值方案。守卫只在当前默认 `FilterPointsLTTB` 的 `LTTBReduce` 路径中生效，不改变 MinMax/Pixel/Adaptive。

**验证（当前开发版实测）**：

- 一组测试数据：在 71 个逻辑宽度 899–969（对应设备列数约 900–970）上，旧版 LTTB 丢失三个跟踪峰顶的宽度数分别为 8/8/16；新版为 0/0/0。扩展到 600–1200 共 601 个宽度，旧版丢失 11/11/186，新版仍为 0/0/0；DPR=2 的 300–600 宽度扫描旧版 6/6/84、新版 0/0/0。
- 1,000,000 点合成信号中埋入 50 个仅 3 个样本宽、幅度逐级增大的窄峰：旧版 LTTB 保留 47/50 个峰顶，守卫版 50/50；输出 3,653 点，低于 $5W=4,505$ 的上限。
- 在噪声数据上守卫用满 $W$ 个补点（如该测试数据 3,656→4,570 点），但输出永不超过 4W+W；`RoundPoints`、DPR=2、NaN、低于阈值回退等既有行为的回归测试全部通过。

## 6. 实验：像素级保真度

### 6.1 设计

- **度量**：第 2 节的列包络、覆盖率与干净列比例，包络按 8×8 超采样光栅化计算（参考模型 = 抗锯齿线光栅化器）。
- **信号**（$N = 100{,}000$，画布 900×500 px，与 QWT7 示例同构）：
  1. **band-limited**：多分量正弦（`sin(x/700)`、`sin(x/330)`、`sin(x/250)` 三个分量，周期约 39.6 / 18.7 / 14.1 列），最高约 0.07 周期/列（低于奈奎斯特）；
  2. **peaks + noise**：慢变包络 + 窄峰 + 白噪声（逼近真实频谱）；
  3. **spike pairs**：24 个 ±3.5 的 2-样本尖峰对（LTTB 的病理信号）；
  4. **uneven x**：窄峰 + 采样间距 ±40% 波动的非均匀 x；
  5. **white noise**：纯白噪声（最坏情况）。
- **输出预算**：统一 ≈ 3600 点（= 4W）；像素列桶按算法定义输出 ≤ 4W。
- **复现**：全部实验脚本与数值见 `docs/assets/algorithms/`（`downsampling_experiment.py`、`figures.py`）。

### 6.2 结果

#### 表 1：列包络指标（N = 100,000，900×500 画布）

| 信号 | 算法 | 输出点 | 覆盖率 | 最差列 | 平均误差(px) | p99(px) | 最大(px) | 干净列 |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| band-limited | uniform | 3705 | 0.495 | 0.000 | 14.4 | 32.5 | 36.2 | 0.1% |
| | LTTB 经典 | 3600 | 0.625 | 0.000 | 13.0 | 33.9 | 40.0 | 3.0% |
| | **MinMax** | 3600 | 0.875 | 0.392 | 5.7 | 23.0 | 30.0 | 29.0% |
| | pixel col | 1800 | 0.995 | 0.714 | 0.5 | 5.5 | 8.0 | 85.8% |
| peaks + noise | uniform | 3705 | 0.453 | 0.008 | 9.1 | 46.5 | 127.0 | 0.2% |
| | LTTB 经典 | 3600 | 0.856 | 0.008 | 4.3 | 45.8 | 137.5 | 18.6% |
| | **MinMax** | 3600 | 0.989 | 0.526 | 1.3 | 17.1 | 59.0 | 79.9% |
| | pixel col | 1800 | 0.998 | 0.864 | 0.3 | 3.0 | 89.5 | 97.4% |
| spike pairs | uniform | 3705 | 0.446 | 0.002 | 8.8 | 229.6 | 232.1 | 4.1% |
| | LTTB 经典 | 3600 | 0.853 | 0.008 | 10.1 | **228.3** | 230.0 | 59.0% |
| | **MinMax** | 3600 | 0.994 | 0.667 | 1.0 | 2.0 | 227.0 | 97.3% |
| | pixel col | 1800 | 0.998 | 0.500 | 5.9 | 111.0 | 117.0 | 94.6% |
| uneven x | uniform | 3705 | 0.444 | 0.000 | 12.9 | 93.8 | 482.0 | 0.4% |
| | LTTB 经典 | 3600 | 0.863 | 0.000 | 6.3 | 104.6 | 482.0 | 14.4% |
| | **MinMax** | 3600 | 0.990 | 0.000 | 2.1 | 25.1 | 261.0 | 75.0% |
| | pixel col | 1800 | 0.999 | 0.773 | 0.6 | 4.0 | 205.0 | 98.0% |
| white noise | uniform | 3705 | 0.447 | 0.001 | 107.4 | 201.0 | 233.1 | 0.0% |
| | LTTB 经典 | 3600 | 0.871 | 0.001 | 39.0 | 118.1 | 204.1 | 4.4% |
| | **MinMax** | 3600 | 0.997 | 0.814 | 9.0 | 74.0 | 128.0 | 61.0% |
| | pixel col | 1800 | 0.999 | 0.761 | 0.3 | 11.0 | 80.0 | 98.3% |

![四种策略的保真度对比（左：覆盖率；右：平均包络误差，对数轴）](../../assets/algorithms/fig_lttb_fidelity.png)

#### 表 2：桶预算与保真度（peaks + noise，MinMax 桶）

| 桶预算 | 桶数 | 输出点 | 覆盖率 | 干净列 | 平均误差(px) |
|---|---|---:|---:|---:|---:|
| 0.25 × 2W | 450 | 900 | 0.677 | 31.2% | 9.0 |
| 0.5 × 2W | 900 | 1800 | 0.926 | 63.8% | 3.9 |
| **1 × 2W（默认）** | 1800 | 3600 | 0.989 | 79.9% | 1.3 |
| 2 × 2W | 3600 | 7200 | 0.995 | 88.8% | 0.8 |
| 4 × 2W | 7200 | 14400 | 0.998 | 93.4% | 0.4 |
| 8 × 2W | 14400 | 28800 | 1.000 | 96.9% | 0.2 |

![桶预算与保真度的关系：默认的 2W 位于拐点](../../assets/algorithms/fig_lttb_budget.png)

### 6.3 讨论

**1. 像素级保真度排序。** 由高到低为 pixel column、MinMax、LTTB 经典、uniform。像素列桶在"像素级精确"指标上几乎总是最优，这是必然的：它直接在像素域优化每列的竖直包络。MinMax 桶以 2× 的点数（3600 vs 1800）取得 29%–97% 的干净列（取决于信号），这是"数据域保真"的代价。

**2. 像素级不等于视觉级。** 指标本身也包含度量伪差。表 1 中的非零误差主要来自三类效应：

- **边界归因伪差**：8× 超采样把"恰好擦过次像素网格角点"的像素计为已涂色；降采样折线的长斜线段在极值附近会跨越列边界。此类差异对应 < 2% 覆盖率的次像素着色，人眼不可感知。
- **弦偏差**：桶内两点之间的连线是直线；对曲率显著的近奈奎斯特内容（周期 1–2 列），弦偏离真实曲线的量级约为

$$
\varepsilon_{\text{chord}} \approx \frac{A (\pi f \Delta x_b)^2}{8}
$$

其中 $A$ 为振幅、$f$ 为频率（周期/列）、$\Delta x_b \approx 0.5$ 列，$f \approx 0.45$ 周期/列时约 $0.06A$，仅像素级可见。

- **极值列偏移**：极值点的 $x$ 经取整后最多移动半列；当极值恰在列边界附近时，其竖直笔画可能出现在相邻列（除尖峰对信号外，MinMax 的最大误差大多集中在这几列）。

**3. 为什么 QWT7 默认 `FilterPointsLTTB` 而不是 pixel？** 自 v7.5.0 起默认算法是真 LTTB：它在映射后的屏幕坐标上选择，对窄峰形状的保真是所有策略中最好的，永远保留曲线首尾点，并且与 MinMax 一样在浮点渲染路径（`QPolygonF`、PDF/SVG 导出、非取整绘制）下输出精确的映射坐标，而像素列桶的固定 +0.25/+0.75 亚像素摆放会引入系统性偏移。MinMax 桶变体（`FilterPointsMinMaxLTTB`，v7.4.2 及之前的默认）在需要确定性极值保证或 SIMD argmin/argmax 速度时仍有价值。此外 LTTB 是社区熟知的名字，用户容易理解它的含义。

**4. 桶预算 2W 位于性能-质量拐点上**（表 2）：预算减半（0.5×）干净列从 80% 掉到 64%，翻倍（2×）仅提升 9 个百分点却多画 2 倍的点。这与"每列 2 桶 = 4 点/列"的奈奎斯特论证一致：低于显示极限的内容已被完全采样，继续加桶只是为亚像素细节付费。

**5. 失效模式**：① 尖峰对中相邻两列都含极值时，MinMax 的连线可能在两列间形成 1 列的"斜拉"伪差（该信号的最大误差列全部属于此类）；② 白噪声信号上 MinMax 的干净列降到 61%，噪声的包络被完整保留，但桶间连线引入了额外的竖直线段；③ 近奈奎斯特内容（如宽度约 1 列的窄峰）出现可见的包络软化。

```mermaid
flowchart TD
    subgraph 决策["如何选择降采样属性"]
        A{"可见点数远多于 4 × 画布宽度?"} -->|"否"| B["不需要降采样<br/>（算法会回退 / Adaptive 密度门控 1:1）"]
        A -->|"是"| C{"必须固定输出点数 / 帧时间上界?"}
        C -->|"是"| D{"必须无条件保留每桶极值、并要 SIMD 速度?"}
        D -->|"是"| E["FilterPointsMinMaxLTTB"]
        D -->|"否"| F["FilterPointsLTTB（默认）<br/>4W + W 极值守卫，保形"]
        C -->|"否，画质优先"| G{"过采样平滑光谱 / 每峰很多点?"}
        G -->|"是"| H["FilterPointsAdaptive<br/>（输出随竖直行程变化，需实测）"]
        G -->|"否"| F
        F -->|"只要像素列包络 / 噪声"| I["FilterPointsPixel"]
    end
```

### 6.4 当前实现的性能对比与选型

第 6.2 节的表 1、表 2 来自早期实验（QWT 7.2.1 + Qt 5.15、680×490、MinMax/经典 LTTB），适合解释保真度，但不代表当前默认 LTTB（真 LTTB + 极值守卫），也没有 Adaptive 的数据。下面补充当前开发版的测量；机器和负载会让绝对毫秒漂移，**同一次运行内的相对关系才是本节的结论**，也不要与 1.2 节旧机器的数字直接比较。

**测量条件**：Windows 11 x64，MSVC 2019 Release，Qt 6.7.3；`QElapsedTimer` 计时的离屏 `QwtPlot::render()`，窗口 984×802、canvas 935×777，2 px 蓝色抗锯齿折线，点线网格，固定坐标范围；数据源为 `QVector<QPointF>`（通用 `sample()` 路径），DPR=1；每种组合预热 3 帧后取 9–21 帧中位数，整套测试在同一进程内完成。纯削减用 `QwtPointMapper::toPolygonF()` 单独测量。

> **关于数据集名称。** 表 3、表 4 中的 `chartbench 1M` 行以及正文中的"chartbench 数据"指的是对比基准程序 [`chartbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/chartbench) 生成的一组数据，该程序现位于独立仓库 [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark)。这些标签沿用原实验的命名，未作改动。

**表 3：纯削减耗时（ms / 输出点数）**

| 数据 | 当前默认 `FilterPointsLTTB` | `FilterPointsMinMaxLTTB` | `FilterPointsAdaptive` | `FilterPointsPixel` | 无降采样 |
|---|---:|---:|---:|---:|---:|
| 测试数据 | 0.85 / 4,570 | 0.19 / 3,656 | 0.53 / 12,631 | 0.21 / 1,828 | 0.16 / 全部原始点 |
| 合成光谱 200k | 5.08 / 3,758 | 2.09 / 3,656 | 2.78 / 2,214 | 2.18 / 1,828 | 2.76 / 199,751 |
| 合成光谱 1.23M | 93.6 / 3,807 | 39.5 / 3,656 | 52.5 / 2,477 | 43.2 / 1,828 | 55.7 / 1,229,231 |
| chartbench 1M | 59.0 / 4,570 | 21.3 / 3,656 | 31.4 / 3,607 | 24.4 / 1,828 | 33.9 / 1,000,000 |
| 50 周期正弦 1M | 48.2 / 3,656 | 20.4 / 3,656 | 55.6 / 73,391 | 26.9 / 1,828 | 34.1 / 1,000,000 |
| 白噪声 1M | 61.4 / 4,570 | 21.5 / 3,656 | 55.3 / 4,738 | 24.9 / 1,828 | 34.0 / 1,000,000 |

**表 4：整帧 `QwtPlot::render` 耗时（当前默认 LTTB = 1.00×，括号内为本次运行的 ms）**

| 数据 | 当前默认 `FilterPointsLTTB` | `FilterPointsMinMaxLTTB` | `FilterPointsAdaptive` | `FilterPointsPixel` | 无降采样 |
|---|---:|---:|---:|---:|---:|
| 测试数据，DPR=1 | 1.00×（51.4） | 0.96×（49.1） | 1.11×（57.0） | 0.95×（48.7） | 1.23×（63.1） |
| 测试数据，DPR=2 | 1.00×（164.6） | 1.07×（176.9） | **0.85×**（140.4） | 1.12×（184.4） | 0.89×（146.9） |
| 合成光谱 200k | 1.00×（23.1） | 0.53×（12.2） | 0.57×（13.3） | 0.41×（9.6） | 11.3×（260.4） |
| 合成光谱 1.23M | 1.00×（93.7） | 0.57×（53.2） | **0.61×**（57.0） | 0.56×（52.6） | 16.3×（1526） |
| chartbench 1M | 1.00×（92.3） | 0.51×（47.4） | **0.54×**（49.9） | 0.51×（46.8） | 23.8×（2201） |
| 50 周期正弦 1M | 1.00×（72.5） | 0.64×（46.7） | **2.37×（171.8）** | 1.19×（86.1） | 20.2×（1463） |

读数：

1. **纯削减阶段**：当前 `FilterPointsLTTB` 做两趟全量扫描（均值/极值 + 面积选择），比带 SIMD argmin/argmax 的 `FilterPointsMinMaxLTTB` 慢约 2–4 倍；通常也比 Adaptive 慢（Adaptive 不需要面积计算，常见数据上更快），Pixel 也很快。true LTTB 是画质策略，不是速度冠军。
2. **整帧由输出几何与光栅化主导**。对 200k–1.23M 的平滑合成光谱和 chartbench 数据，Adaptive 输出点更少，整帧仅为默认 LTTB 的 0.54–0.61×（快 1.6–1.9 倍）；但 50 周期正弦上 Adaptive 输出 73,391 点（20 倍），整帧变成 2.37×，是默认 LTTB 的反例。**Adaptive 快不快取决于数据的竖直像素行程，不能一概而论。**
3. **对这份测试数据**：当前默认 LTTB 输出 4,570 点，整帧与 MinMax/Pixel 基本同档（0.95–0.96×）；Adaptive 虽然 mapper 更快（0.53 vs 0.85 ms），输出涨到 12,631 点，DPR=1 整帧为 1.11×，但 DPR=2 下反而是 0.85×（与两倍像素分辨率下各算法的光栅化分布有关）。所以这份测试数据在 DPR=1 下换 Adaptive 大约多 10% 时间，不是“换 Adaptive 一定变快”，也不是“一定慢很多”。
4. **`FilterPointsPixel`** 的 mapper 最快、输出最少（1,828 点），整帧多数数据也最快或接近最快；代价是像素列包络的包络/阶梯形状，不是形状保真算法。**`FilterPointsMinMaxLTTB`** 在固定预算下通常是最快的保形备选，但可能把窄峰压成竖线。
5. **白噪声等最坏情况**：整帧可能到秒级（表中未列整帧），因为每条线段都从画布一端跨到另一端；此时纯削减时间的快慢没有意义，减少输出点数/平滑/限制刷新率才是手段。这也是自适应预算只在平滑数据上占优的原因。

**按场景选型：**

| 场景 | 推荐 | 理由 |
|---|---|---|
| 通用科学曲线、波形、光谱，想要默认安全且帧时间可预期 | **`FilterPointsLTTB`（默认）** | 真 LTTB 保形 + 极值守卫；基础 4W，最多再 W 个补点；窄峰不再被跳过；无需配置 |
| 过采样平滑光谱、示波器曲线，每个峰很多点，画质优先且能接受输出随竖直行程变化 | **`FilterPointsAdaptive`** | 列内按 1 设备像素容差保形，斜坡不变台阶；常见数据比默认更快、更接近原图；多峰/高频数据可能变慢数倍，需实测 |
| 固定输出预算、要求每桶极值绝对保留、愿意用一点形状换速度 | **`FilterPointsMinMaxLTTB`** | 每桶必留 min/max，AVX2/SSE argmin/argmax 最快；代价是窄峰可能塌缩成竖线、峰肩丢失 |
| 纯噪声/以像素列包络为唯一目标、或硬件/后端只适合最少顶点 | **`FilterPointsPixel`** | mapper 最快、输出点最少（每列最多 4 点）；斜坡可能有阶梯感、位置固定亚像素偏移 |
| 点数少于约 4×画布宽度，或放大到每列不到 2 点 | **无需降采样** | LTTB/MinMax/Pixel 自动回退普通映射，Adaptive 密度门控直接 1:1 保留 |
| 导出 PDF/SVG | **`FilterPointsLTTB` / `FilterPointsAdaptive`** | 保留亚像素坐标；`FilterPointsPixel` 的固定亚像素包络不适合要求几何精确的导出 |
| 旧代码在用 `FilterPointsAggressive` / `FilterPointsPixel` | 迁移到 `FilterPointsAdaptive`（或保持 LTTB 默认） | `FilterPointsAggressive` 已标记 deprecated，且只在像素对齐时生效；`FilterPointsPixel` 同样 deprecated；`FilterPoints` 只去重复点，在密集数据上往往比不降采样更慢 |

## 7. 代码实践

### 7.1 基本用法

`FilterPointsLTTB` 是默认开启的，显式设置亦无妨：

```cpp
#include <qwt_plot.h>
#include <qwt_plot_curve.h>
#include <qwt_point_data.h>

QwtPlot* plot = new QwtPlot;

QwtPlotCurve* curve = new QwtPlotCurve("sensor-a");
curve->setSamples(xData, yData, 5000000);   // 5M points, double arrays
curve->attach(plot);

// 默认已开启；下面两行等价于默认行为
curve->setPaintAttribute(QwtPlotCurve::ClipPolygons, true);
curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, true);

// 需要像素级包络最稳时切换到像素列桶
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsPixel, true);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);

// 改用 v7.4.2 及之前 FilterPointsLTTB 所用的 MinMax 桶规则：
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsMinMaxLTTB, true);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);

// 过采样平滑光谱、画质优先（输出点数随竖直像素行程变化）：
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsAdaptive, true);
// curve->setPaintAttribute(QwtPlotCurve::FilterPointsLTTB, false);

// 平滑渲染（与降采样组合，见《曲线渲染平滑》）
curve->setSmoothAlgorithm(QwtPlotCurve::GaussianSmoothing);
curve->setSmoothWindow(15);
```

> **警告 — 属性互斥**
>
> `FilterPointsAdaptive`、`FilterPointsPixel`、`FilterPointsLTTB`、`FilterPointsMinMaxLTTB`、`FilterPointsAggressive` 同时开启时由 `QwtPointMapper` 内部优先级裁决：`Adaptive > Pixel > LTTB > MinMax > Aggressive`。不要同时开，生效语义即优先级最高者。

### 7.2 直接使用 SIMD 工具

`qwtSimdArgMinMax` 是 core 模块的公共 API，可在自己的算法里复用：

```cpp
#include <qwt_simd_argminmax.h>
#include <vector>

const std::vector<double> v = /* ... */;

// 一次调用同时拿到 argmin/argmax（AVX2 / SSE4.2 / 标量 自动派发）
const QwtArgMinMaxResult r = qwtSimdArgMinMax(v.data(), int(v.size()));

// r.minIdx / r.maxIdx：最小值/最大值所在下标（相对指针起始偏移）
// r.minVal / r.maxVal：对应的值；结果仍为 NaN 时（如全 NaN 输入）返回 {0, 0, DBL_MAX, -DBL_MAX}
```

### 7.3 调参建议

| 场景 | 推荐 |
|---|---|
| 一般波形、频谱（默认） | `FilterPointsLTTB`，无需额外设置；真 LTTB + 极值守卫，4W+W 上限 |
| 过采样平滑光谱、画质优先、可接受输出随竖直行程变化 | `FilterPointsAdaptive`；常见数据更接近原图，密集多峰可能更慢，见 6.4 |
| 固定预算、每桶极值绝对保留、要 SIMD 速度 | `FilterPointsMinMaxLTTB`；可能把窄峰压成竖线 |
| 像素级包络最稳、噪声优先、最少点数 | `FilterPointsPixel` |
| 需要导出 PDF/SVG（浮点路径） | `FilterPointsLTTB` 或 `FilterPointsAdaptive`（亚像素精确映射） |
| 数据点数 < 4 × 画布宽度 | 无需降采样（降采样算法会自行回退普通映射；Adaptive 密度门控） |
| 性能基准 | [`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench)（独立仓库；不含 Adaptive）；Adaptive 可用 `examples/gallery/2D/downsample_demo` 的逐次绘制耗时观察，完整当前对比见 6.4 |

## 8. 小结

MinMax 桶在 $N_b = 2W$ 时的实测结果：在 100 万点曲线上，重绘从 262 ms/帧降到 133 ms/帧，保住约 99% 的列包络，代价是输出点数是像素列桶的两倍。经典 LTTB 没有极值保证，同一桶内的尖峰对会丢掉一个方向的笔画；QWT 当前默认的 `FilterPointsLTTB` 在 $N_b = 4W$ 真 LTTB 基折线上增加了极值守卫（每桶记录 min/max，按与相邻选中点连线的竖直偏差补点，最多 W 个额外点），在接近原 LTTB 的固定预算下保住显著极值与全局极值，见 5.6 节。`FilterPointsMinMaxLTTB` 仍是无条件保留每桶极值并走 SIMD 的确定性方案；`FilterPointsAdaptive` 则为过采样平滑曲线提供更接近原始的画质，但输出随竖直像素行程变化，不保证固定预算（5.5、6.4 节）。

## 9. 参考文献

1. Steinarsson, S. *Downsampling Time Series for Visual Representation.* MSc thesis, University of Iceland, 2013.
2. QWT7 源码：`src/plot/qwt_point_mapper.cpp`（`qwtLttbReduce`、`qwtMinMaxBucketReduce`、`qwtAdaptiveColumnReduce`、`qwtPixelColumnReduce`、`qwtFindVisibleRange`）、`src/core/qwt_simd_argminmax.cpp`。
3. QWT7 基准示例：[`renderbench`](https://github.com/czyt1988/qt-plot-benchmark/tree/main/renderbench)（各降采样方法的实时耗时与批量对比；不含 Adaptive；现位于独立仓库 [qt-plot-benchmark](https://github.com/czyt1988/qt-plot-benchmark)）、`examples/gallery/2D/downsample_demo`（含 Adaptive 的逐次绘制耗时）。
4. QWT7 NaN 渲染示例：`examples/gallery/2D/nanperf`（NaN 比例可调，对五种绘制属性组合做扫描对比：`ClipPolygons` 基线、`FilterPoints`、`FilterPointsAggressive`、`FilterPointsPixel`、`FilterPointsLTTB`）。
5. CHANGES.md，v7.3.0："Added `FilterPointsPixel` and `FilterPointsLTTB` paint attributes…"

*配套阅读：* [曲线渲染平滑：高斯卷积、Savitzky-Golay 回归与特征保护](curve-smoothing.md) 说明降采样之后的像素噪声如何被移除。
