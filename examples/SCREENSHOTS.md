# 一键更新文档截图

本项目文档（`docs/assets/screenshots/`、`docs/assets/screenshots-3D/`）中的例子截图
全部由统一入口 `qwt_examples` 生成，无需手动截图。

## 快速开始

```powershell
# 1) 构建统一示例程序
cmake --build build --config Release --target qwt_examples

# 2) 一键重新生成全部截图（写入 docs/assets/screenshots{,-3D}）
powershell -NoProfile -ExecutionPolicy Bypass -File examples\update-screenshots.ps1

# 或者通过 CMake target（Windows）：
cmake --build build --target update-screenshots
```

`-Only` 可匹配页面 id、旧的例子名或别名（支持通配符）：

```powershell
# 只更新一个页面
... update-screenshots.ps1 -Only 2d/spectrogram

# 按类别/名称通配
... update-screenshots.ps1 -Only "*3d*"
... update-screenshots.ps1 -Only spectrogram

# 指定构建目录 / 先自动构建缺失的目标
... update-screenshots.ps1 -BuildDir D:\qwt\build -Build
```

注意事项：

- 截图时窗口会短暂弹出，运行期间不要移动鼠标或切换窗口。
- 脚本强制 `QT_SCREEN_SCALE_FACTORS=1`，与桌面缩放无关。
- 失败的条目不会破坏旧截图（先写临时文件，成功后才替换）。
- GIF 动图、尚未迁移的 playground 例子的截图不在本脚本范围内，原因见
  `screenshots-manifest.json` 的 `skipped` 段。

## 统一入口

所有交互式 2D/3D 示例都是 `qwt_examples` 的页面。不带参数启动时显示分类导航；
也可以直接打开某一页或使用自检命令：

```powershell
qwt_examples
qwt_examples --page 2d/sinusplot
qwt_examples --list-pages
qwt_examples --validate-pages --source-root .
qwt_examples --smoke-test
```

构建、页面注册和 `--page` id 的完整说明见 `examples/README.md`。

### 截图协议

```text
qwt_examples --page <page-id> --screenshot <file.png>
             [--screenshot-delay <ms>] [--size <WxH>] [--variant <name>]
```

| 参数 | 作用 |
|------|------|
| `--page <id>` | 必填；要截图的页面，例如 `2d/spectrogram` |
| `--screenshot <file>` | 延时后 grab 当前页面、保存 PNG 并退出（成功 0 / 失败非 0） |
| `--screenshot-delay <ms>` | 截图前等待 UI 稳定的时间，默认 1500ms（实时/3D 页面会加大） |
| `--size <WxH>` | 截图前调整窗口大小，保证输出尽量可复现（页面最小尺寸可能令实际输出更大） |
| `--variant <name>` | 选择页面定义的视觉变体（某个 tab、某种绘图样式等） |

截图模式由 `examples/gallery/main.cpp` 统一处理：隐藏图库的导航/工具栏，显示当前页面，
调用页面注册的变体处理器，等待延时后抓图。页面本身不需要再调用截图助手。

### 页面变体

页面在 `qwt_example_page.cpp` 的 `QWT_EXAMPLE_PAGE` 注册中提供可选的
`applyVariant(QWidget* page, const QString& variant)` 处理器。

| 页面 id | 变体 |
|---------|------|
| `2d/barchart` | `grouped` / `stacked` |
| `2d/controls` | `sliders` / `wheel-thermo` / `knob` / `dial`（4 个 tab） |
| `2d/dials` | `compass` / `cockpit` |
| `2d/friedberg` | `bar` / `tube` |
| `2d/rasterview` | `nearest` / `bilinear` / `bicubic`（重采样模式） |
| `2d/spectrogram` | `contour`（勾选等高线） |
| `2d/curvesmoothing` | `zoom-hump` / `zoom-narrow-peak` / `zoom-dip` / `no-downsampling` |
| `2d/figuregrid` | `drag` / `preview` / `live` / `spacing` / `reenter` / `noalign`，用于手动截图 |
| `3d/qwtplot3d` | `plot` |

`3d/waterfall3d` 不用 variant，而是直接接受原有参数：
`qwt_examples --page 3d/waterfall3d --style N --capacity N`。

### 页面自带的 headless 模式

- `2d/colormap` 保留批量导出：`qwt_examples --page 2d/colormap --colormap-export <dir>`
  一次写出 22 张预设图 + `overview.png` + `colormap.png`。脚本通过 manifest 的 `raw` 条目调用它。
- `2d/downsample_demo` 保留诊断/对比批处理：
  `qwt_examples --page 2d/downsample_demo --downsample-batch <dir> [--dots] [--dpr <n>] [--noround] [--nosplit]`
  （`--batch` 作为兼容别名仍可识别）。它按数据集/算法/视图组合写出 PNG 并汇报映射点数；
  `--noround`、`--nosplit` 只影响本次批处理，结束后恢复。
- `3d/waterfall3d` 的自检与测帧入口仍在：
  `qwt_examples --page 3d/waterfall3d --selftest [dir]` 或 `qwt_examples --page 3d/waterfall3d --fps`。

## 清单与驱动脚本

- `screenshots-manifest.json`：每张截图一条记录 —— `page`（页面 id）或旧式
  `name`（尚未迁移的独立目标名）、输出路径（相对 `docs/assets`）、窗口尺寸、延时、
  变体、额外参数；`skipped` 段记录无法自动生成的截图及原因。
- `update-screenshots.ps1`：读清单 → 按页面 id/旧目标名定位 `qwt_examples` 或独立
  可执行文件（自动兼容 Debug 的 `d` 后缀与 VS 多配置目录）→ 从 `CMakeCache.txt`
  探测 Qt bin 目录加入 PATH → 对页面自动追加 `--page <id>` → 逐个运行、超时强杀
  → 汇总 OK/FAIL/MISSING，有失败时退出码非 0。

## 如何新增一张截图

1. 按 `examples/README.md` 把页面注册进 `qwt_examples`（或直接使用现有页面）。
2. 在 `screenshots-manifest.json` 的对应页面下加一条 shot
   （`output`、`size`、可选 `delay`/`variant`/`args`）。
3. 运行 `update-screenshots.ps1 -Only <页面 id 或例子名>` 验证，然后提交新截图。
