# amalgamate（生成按模块拆分及全量的合并文件）

Qwt 提供两类合并文件：

- `src-amalgamate/modules/`：`QwtCore.h/.cpp`、`QwtPlot2D.h/.cpp`（包含 widgets）、`QwtPlot3D.h/.cpp`。三者都只包含本模块的实现；2D 和 3D 头文件包含 `QwtCore.h`，实现仍由 `QwtCore.cpp` 提供。
- `src-amalgamate/QwtPlot.h/.cpp`：保留的全量入口。它由上述六个分量文件再次合并生成，并不是单独从源码生成的一套文件。

amalgamate工具可以把一个工程所有的cpp文件合并为一个超大的cpp文件，把所有h文件合并为一个头文件，这样整个工程只有1个h文件和1个cpp文件，直接引入工程即可使用，对于那种无需编译为库的情况非常方便

SARibbon借助[https://github.com/vinniefalco/Amalgamate.git](https://github.com/vinniefalco/Amalgamate.git) 这个工具，实现工程文件的合并

使用说明：

```
NAME

   amalgamate - produce an amalgamation of C/C++ source files.

  SYNOPSIS

   amalgamate [-s]
     [-w {wildcards}]
     [-f {file|macro}]...
     [-p {file|macro}]...
     [-d {name}={file}]...
     [-i {dir}]...
     {inputFile} {outputFile}

  DESCRIPTION

   Produces an amalgamation of {inputFile} by replacing #include statements with
   the contents of the file they refer to. This replacement will only occur if
   the file was located in the same directory, or one of the additional include
   paths added with the -i option.

   Files included in angle brackets (system includes) are only inlined if the
   -s option is specified.

   If an #include line contains a macro instead of a string literal, the list
   of definitions provided through the -d option is consulted to convert the
   macro into a string.

   A file will only be inlined once, with subsequent #include lines for the same
   file silently ignored, unless the -f option is specified for the file.

  OPTIONS

    -s                Process #include lines containing angle brackets (i.e.
                      system includes). Normally these are not inlined.

    -w {wildcards}    Specify a comma separated list of file name patterns to
                      match when deciding to inline (assuming the file can be
                      located). The default setting is "*.cpp;*.c;*.h;*.mm;*.m".

    -f {file|macro}   Force reinclusion of the specified file or macro on
                      all appearances in #include lines.

    -p {file|macro}   Prevent reinclusion of the specified file or macro on
                      subsequent appearances in #include lines.

    -d {name}={file}  Use {file} for macro {name} if it appears in an #include
                      line.

    -i {dir}          Additionally look in the specified directory for files when
                      processing #include lines.

    -v                Verbose output mode
```

# 编译amalgamate

从[https://github.com/vinniefalco/Amalgamate.git](https://github.com/vinniefalco/Amalgamate.git)把工程克隆下来，直接用vs进行编译即可，编译完会生成`Amalgamate.exe`

# 合并模板

所有模板位于 `tools/amalgamate/`：

- 每个模块有 header 清单（`QWTAmalgam*Headers.h`）、头文件模板（`QWTAmalgam*.h`）、头文件间接层（`QWTAmalgam*HeaderGlue.h`）和源文件模板（`QWTAmalgam*.cpp`）。
- `QWTAmalgamCoreRemap.h` 把 core 头文件映射为对 `QwtCore.h` 的包含，使 2D、3D 模块头文件只依赖 core 模块头，而不是再次内联一份 core。
- 全量模板 `QWTAmalgamTemplate.h/.cpp` 只包含 `src-amalgamate/modules/` 下已经生成的六个模块文件，负责第二次合并。

合并 cpp 时要注意头文件不能再次被内联。模板使用 Amalgamate 的 `@remap` 机制标记“已经由模块头文件提供”的源码头文件；相关说明可参考 Amalgamate 原始文档。修改源码头文件列表时，应同步修改对应模块的 `Headers`、`h` 和 `cpp` 模板。

# 重新生成

在 Git Bash 中运行：

```bash
cd tools
./Amalgamate.sh
```

脚本按以下顺序生成全部八个文件：

1. `src-amalgamate/modules/QwtCore.h/.cpp`
2. `src-amalgamate/modules/QwtPlot2D.h/.cpp`
3. `src-amalgamate/modules/QwtPlot3D.h/.cpp`
4. 由上述六个文件合成 `src-amalgamate/QwtPlot.h/.cpp`

脚本会合并重复的模块依赖包含，并把输出统一为 CRLF。`src-amalgamate` 下的文件（包括 `modules/` 中的六个文件）均为生成结果，不要手工编辑。
