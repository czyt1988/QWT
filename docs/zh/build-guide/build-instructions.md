# QWT构建说明

> **提示**
>
> 你可以不把QWT编译为动态库，而是直接把生成的合并源文件加入工程：既可以使用全量的`QwtPlot.h` + `QwtPlot.cpp`，也可以只使用`src-amalgamate/modules/`下需要的模块文件（`QwtCore`、`QwtPlot2D`、`QwtPlot3D`）。选择方式和 CMake 配置见 [合并文件使用说明](https://github.com/czyt1988/QWT/blob/dev/src-amalgamate/README-CN.md)。

把 QWT 构建为动态库需要 C++ 构建工具。如果你不熟悉 C++ 的构建，可以直接把合并源文件引入工程：全量入口或分模块文件均可，直接引入的 CMake 示例见[引入 Qwt](../use-guide/import-qwt.md)。

## CMake构建说明

### 编译选项说明

| 编译选项 | 默认值 | 说明 |
|---------|--------|------|
| `QWT_CONFIG_QWTPLOT` | `ON` | 启用 QwtPlot 相关类，这些类是使用 QwtPlot 所需的核心组件 |
| `QWT_CONFIG_QWTPOLAR` | `ON` | 启用 QwtPolar 类，这些类用于使用极坐标图。注意：此选项依赖于 `QWT_CONFIG_QWTPLOT` |
| `QWT_CONFIG_QWTWIDGETS` | `ON` | 启用除 QwtPlot 外的其他控件（如滑块、刻度盘等）相关类 |
| `QWT_CONFIG_QWTSVG` | `ON` | 启用 SVG 图像显示和导出功能，允许在图表上显示 SVG 图像或将图表导出为 SVG 文档 |
| `QWT_CONFIG_QWTOPENGL` | `ON` | 启用 OpenGL 画布支持，允许使用 OpenGL 渲染图表 |
| `QWT_CONFIG_QWTPLOT_3D` | `ON` | 启用 3D 绘图模块（Plot+Item 架构，需 OpenGL 3.3+ Core Profile） |
| `QWT_CONFIG_BUILD_EXAMPLE` | `ON` | 构建统一示例图库（`qwt_examples`）以及保留的独立诊断示例 |
| `QWT_CONFIG_BUILD_PLAYGROUND` | `ON` | 构建实验性代码 |
| `QWT_CONFIG_BUILD_STATIC_EXAMPLE` | `ON` | 构建静态链接示例。注意：构建静态示例会需要相对较长的编译时间 |
| `QWT_CONFIG_BUILD_TESTS` | `OFF` | 构建测试程序 |

> **提示**
>
> QWT 7.1 之后的版本把 Michael Bieber 编写的 QwtPlot3D（版权 (C) 2003–2005）整合进来，代码来自 [https://github.com/SciDAVis/qwtplot3d](https://github.com/SciDAVis/qwtplot3d)，采用 QwtPlot3D 许可证（[COPYING-qwtplot3D](https://github.com/czyt1988/QWT/blob/dev/COPYING-qwtplot3D)）。自 7.3 系列起 3D 模块经过大幅重写（Plot + Item 架构、VBO/VAO + GLSL 3.3 Core 着色器，不再使用旧版固定管线），已不是原始的 QwtPlot3D；详见[署名与上游](../attribution.md)。

### 基本构建步骤

1. 确保已安装 Qt 5.12 或更高版本
2. 安装`CMake`工具，并确认其路径（例如：`C:\Program Files (x86)\cmake3.27.9\bin\cmake.exe`）。
3. 确认你的Qt版本路径和编译器。以Qt5.14.2 MSVC 2017版本为例。
4. 找到Qt安装路径下`Qt5Config.cmake`所在的文件夹（例如：`C:\Qt\Qt5.14.2\5.14.2\msvc2017_64\lib\cmake\Qt5`）。
5. 打开命令行，切换到`qwt`所在目录，执行以下命令：
    
    ```shell
    cmake -B build -S . -G "Visual Studio 15 2017" -A x64 -DQt5_DIR="C:\Qt\Qt5.14.2\5.14.2\msvc2017_64\lib\cmake\Qt5"
    ```
 
    > **提示**
    >
    > 如果`cmake.exe`不在环境变量中，上例子需指定完整的程序路径。例如cmake安装路径为`C:\Program Files (x86)\cmake3.27.9\bin\cmake.exe`,那 么上例子应该写为：
    > ```shell
    > "C:\Program Files (x86)\cmake3.27.9\bin\cmake.exe" -B build -S . -G "Visual Studio 15 2017" -A x64 -DQt5_DIR="C:\Qt\Qt5.14. 2\5.14.2\msvc2017_64\lib\cmake\Qt5"
    > ```

6. 执行完成后，可以执行安装命令，把库安装到指定目录：

```shell
cmake --build build --target install --config Debug
cmake --build build --target install --config Release
```

> **提示**
>
> 如果你对cmake命令行不熟悉，可以使用`Qt Creator`或`Visual Studio`等工具进行构建。
