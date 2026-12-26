<p align="center"><a href="./README.md">English</a> &nbsp;&middot;&nbsp; <b>简体中文</b></p>

# Qwt 合并文件使用说明

`src-amalgamate` 同时提供两种用法：直接引入原有的全量文件，或者按需引入三个模块的分量文件。全量 `QwtPlot.h/.cpp` 就是由 `modules` 下的六个分量文件再次合并生成的。

## 如何选择

| 需要的功能 | 在代码中包含 | 加入编译的 `.cpp` |
|---|---|---|
| 只用 core 基础工具 | `QwtCore.h` | `modules/QwtCore.cpp` |
| 2D 绘图和 widgets | `QwtPlot2D.h` | `modules/QwtCore.cpp`、`modules/QwtPlot2D.cpp` |
| 只用 3D 绘图 | `QwtPlot3D.h` | `modules/QwtCore.cpp`、`modules/QwtPlot3D.cpp` |
| 2D 和 3D 都用 | `QwtPlot2D.h`、`QwtPlot3D.h` | `modules` 下的三个 `.cpp` |
| 沿用全量入口 | `QwtPlot.h` | `QwtPlot.cpp` |

补充说明：

- **2D 包含 widgets。** `QwtPlot2D` 是完整的 2D 模块，包含 `QwtDial`、`QwtKnob`、`QwtSlider` 等控件，也包含极坐标、SVG 和 OpenGL 画布。
- **3D 不依赖 2D。** `QwtPlot3D` 只依赖 core，所以只使用 3D 时不需要加入任何 2D 或 widgets 的源文件。
- **头文件会自动包含 core。** `QwtPlot2D.h` 和 `QwtPlot3D.h` 会自行包含 `QwtCore.h`；但 core 的实现仍由 `QwtCore.cpp` 提供，必须一起加入编译。
- **全量与分量二选一。** 不要在同一目标中同时加入 `QwtPlot.cpp` 和 `modules` 下的 `.cpp`，它们包含相同实现，会发生符号重复；也不要在自己的源文件中 `#include` 这些 `.cpp`。
- **core 单独使用时**只需链接 Qt Core 和 Qt Gui，不必引入 widgets 或其他可选 Qt 模块。

目录结构如下：

```text
src-amalgamate/
├── QwtPlot.h/.cpp         全量合并入口（原有用法，保持不变）
├── README.md
├── README-CN.md
└── modules/
    ├── QwtCore.h/.cpp
    ├── QwtPlot2D.h/.cpp
    └── QwtPlot3D.h/.cpp
```

## 在 CMake 中引入

下面以“2D 绘图 + widgets”为例，给出完整可用的目标配置。假设 `src-amalgamate` 位于项目根目录：

```cmake
cmake_minimum_required(VERSION 3.10)
project(qwt_amalgam_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(QT NAMES Qt6 Qt5 COMPONENTS Core REQUIRED)
find_package(Qt${QT_VERSION_MAJOR} 5.12 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Svg
    Concurrent
    OpenGL
    PrintSupport
)
find_package(OpenGL REQUIRED)
if(QT_VERSION_MAJOR EQUAL 6)
    find_package(Qt6 REQUIRED COMPONENTS OpenGLWidgets)
endif()

set(QWT_AMALGAMATE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src-amalgamate")

set(QWT_AMALGAMATE_SOURCES
    "${QWT_AMALGAMATE_DIR}/modules/QwtCore.h"
    "${QWT_AMALGAMATE_DIR}/modules/QwtCore.cpp"
    "${QWT_AMALGAMATE_DIR}/modules/QwtPlot2D.h"
    "${QWT_AMALGAMATE_DIR}/modules/QwtPlot2D.cpp"
)

add_executable(qwt_amalgam_demo
    main.cpp
    ${QWT_AMALGAMATE_SOURCES}
)

target_include_directories(qwt_amalgam_demo PRIVATE
    "${QWT_AMALGAMATE_DIR}/modules"
)

target_link_libraries(qwt_amalgam_demo PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Svg
    Qt${QT_VERSION_MAJOR}::Concurrent
    Qt${QT_VERSION_MAJOR}::OpenGL
    Qt${QT_VERSION_MAJOR}::PrintSupport
    OpenGL::GLU
)

if(QT_VERSION_MAJOR EQUAL 6)
    target_link_libraries(qwt_amalgam_demo PRIVATE Qt6::OpenGLWidgets)
endif()

if(MSVC)
    target_compile_options(qwt_amalgam_demo PRIVATE /bigobj /utf-8)
endif()
```

对应的 `main.cpp` 只需要包含用到的模块头文件，例如：

```cpp
#include "QwtPlot2D.h"
```

切换到其他组合时，只需要换用上表中的 `.h` 和 `.cpp`：

- **core**：保留 `QwtCore.h/.cpp`，链接 `Qt::Core` 和 `Qt::Gui` 即可。
- **core + 3D**：改为 `QwtCore.h/.cpp` 和 `QwtPlot3D.h/.cpp`；头文件的包含路径不变，Qt 库可以沿用上面的配置。
- **core + 2D + 3D**：把 `QwtPlot3D.h/.cpp` 也加入 `QWT_AMALGAMATE_SOURCES`，同一个目标中只需要一份 `QwtCore.cpp`。
- **全量入口**：改为 `QwtPlot.h/.cpp`，包含目录指向 `src-amalgamate` 而不是 `modules`。

注意事项：

- 必须在目标上开启 `CMAKE_AUTOMOC`（或 `AUTOMOC`），生成的合并头文件仍包含带 `Q_OBJECT` 的类。
- MSVC 需要 `/bigobj`。即使已经拆分，单个 `QwtPlot2D.cpp` 仍是较大的翻译单元。
- 这些是直接加入工程的合并源文件，不是安装好的 `qwt::plot` / `qwt::plot3d` 库目标，不需要使用 `find_package(qwt)`。
- 全量入口和分量入口都由 `tools/Amalgamate.sh` 生成，不要手工编辑生成结果。
