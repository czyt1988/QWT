# QwtPicker的状态机

在图形交互系统中，用户的操作往往由一串有序事件组成。比如：

- **拖拽操作**：按下鼠标 → 移动鼠标 → 释放鼠标
- **矩形选择**：点击第一个点 → 移动鼠标 → 点击第二个点
- **多边形绘制**：点击多个点 → 右键结束

如果没有状态机管理，我们需要在事件处理函数中维护大量`if-else`分支和状态变量，代码会变得复杂且难以维护。

Qwt的`QwtPicker`就使用状态机来管理交互过程，对应的实现位于`qwt_picker_machine.h/cpp`文件中

## QwtPicker状态机的优势

状态机将事件序列的处理与具体的业务操作分离：

- 状态机负责识别完整的事件序列
- `QwtPicker`负责执行具体的绘制、选择等操作

`QwtPicker`所有状态机都继承自`QwtPickerMachine`，提供统一的`transition()`接口，`QwtPicker`无需关心具体是哪种交互模式。

新增交互模式只需继承`QwtPickerMachine`并实现状态转换逻辑，无需修改`QwtPicker`核心代码。

自动管理交互过程中的状态转换，避免手动维护状态变量带来的错误。

## QwtPicker状态机工作原理

`QwtPicker`的状态机机制采用了观察者模式与状态模式的组合：

```txt
事件流: QEvent → QwtPicker → QwtPickerMachine → Commands → QwtPicker方法
```

`QwtPicker`作为事件过滤器安装在父组件上，它接收父窗口的事件，然后分发给对应的`widgetXXXEvent`方法，并调用状态机进行转换。

具体绘图动作被`QwtPicker`抽象成如下几种状态：

| 状态 | 描述 |
| - | - |
|begin()| 开始选择|
|append()| 添加点 |
|move()| 移动点 |
| remove()| 删除点 |
| end()| 结束选择 |

移动点、删除点、添加点由哪些操作组成，则由状态机管理：例如点击一个点，移动鼠标，释放鼠标，结束选择。这样`QwtPicker`就不必同时处理鼠标/键盘事件和状态转换。

状态机处理核心为`transition`方法，`QwtPicker`中的`widgetXXXEvent`方法都是调用`transition`方法

```cpp
void QwtPicker::transition(const QEvent* event)
{
    if (!m_data->stateMachine)
        return;

    // 状态机分析事件，返回命令序列
    const QList<QwtPickerMachine::Command> commandList = 
        m_data->stateMachine->transition(*this, event);

    // 获取当前鼠标位置
    QPoint pos;
    switch (event->type()) {
        case QEvent::MouseButtonPress:
        case QEvent::MouseMove:
            pos = static_cast<const QMouseEvent*>(event)->pos();
            break;
        default:
            pos = parentWidget()->mapFromGlobal(QCursor::pos());
    }

    // 执行状态机返回的命令
    for (int i = 0; i < commandList.count(); i++) {
        switch (commandList[i]) {
            case QwtPickerMachine::Begin:
                begin();        // 开始选择
                break;
            case QwtPickerMachine::Append:
                append(pos);    // 添加点
                break;
            case QwtPickerMachine::Move:
                move(pos);      // 移动点
                break;
            case QwtPickerMachine::Remove:
                remove();       // 移除点
                break;
            case QwtPickerMachine::End:
                end();          // 结束选择
                break;
        }
    }
}
```

上面的`transition()`方法，就是状态机处理核心，它接收一个事件，返回一个命令序列`commandList`,而各种状态机的实例都继承自`QwtPickerMachine`，并实现`transition()`方法，返回命令序列。

下面的流程图展示了这条路径：

```mermaid
flowchart TD
    A[用户交互事件<br>鼠标/键盘事件] --> B{QwtPicker事件过滤器}
    
    B --> C[事件分发到对应方法]
    C --> D{widgetMousePressEvent等}
    
    D --> E[调用transition方法]
    E --> F{QwtPickerMachine<br>状态管理器}
    
    subgraph F [状态机内部处理]
        F1[接收事件] --> F2[匹配事件模式]
        F2 --> F3[状态转换逻辑]
        F3 --> F4[生成命令序列]
        F4 --> F5[更新内部状态]
    end
    
    F --> G[返回命令序列<br>Begin/Append/Move/Remove/End]
    
    G --> H[QwtPicker执行命令]
    
    subgraph H [命令执行器]
        H1[begin] --> H2[append]
        H2 --> H3[move]
        H3 --> H4[remove]
        H4 --> H5[end]
    end
    
    H --> I[具体业务逻辑]
    
    subgraph I [QwtPicker业务处理]
        I1[更新pickedPoints数组]
        I2[显示/隐藏橡皮筋]
        I3[更新追踪器显示]
        I4[发出相应信号]
    end
    
    I --> J[状态反馈]
    J --> F
    
    style F fill:#e1f5fe
    style H fill:#f3e5f5
    style I fill:#e8f5e8
```

以`QwtPickerDragPointMachine`为例：

```cpp
QList<QwtPickerMachine::Command> QwtPickerDragPointMachine::transition(
    const QwtEventPattern& eventPattern, const QEvent* event)
{
    QList<QwtPickerMachine::Command> cmdList;

    switch (event->type()) {
        case QEvent::MouseButtonPress:
            if (eventPattern.mouseMatch(QwtEventPattern::MouseSelect1,
                static_cast<const QMouseEvent*>(event))) {
                if (state() == 0) {  // 初始状态
                    cmdList += Begin;   // 开始选择
                    cmdList += Append;  // 添加第一个点
                    setState(1);       // 进入拖拽状态
                }
            }
            break;
            
        case QEvent::MouseMove:
        case QEvent::Wheel:
            if (state() != 0)          // 如果在拖拽状态
                cmdList += Move;       // 持续移动
            break;
            
        case QEvent::MouseButtonRelease:
            if (state() != 0) {
                cmdList += End;        // 结束选择
                setState(0);           // 回到初始状态
            }
            break;
    }
    return cmdList;
}
```

处理鼠标拖拽操作的状态机，时序图如下：

```mermaid
sequenceDiagram
    participant User as 用户
    participant System as 事件系统
    participant Picker as QwtPicker
    participant Machine as 状态机(DragPointMachine)
    participant Actions as QwtPicker动作

    Note over User,Actions: t0: 鼠标按下时刻
    
    User->>System: 鼠标按下
    System->>Picker: widgetMousePressEvent()
    Picker->>Machine: transition(鼠标按下事件)
    Note right of Machine: 状态0 → 状态1
    Machine-->>Picker: [Begin, Append]
    Picker->>Actions: begin()
    Picker->>Actions: append(pos)
    Note over Actions: 激活选择器<br>添加第一个点

    Note over User,Actions: t1-t3: 鼠标移动过程
    
    loop 每次鼠标移动
        User->>System: 鼠标移动
        System->>Picker: widgetMouseMoveEvent()
        Picker->>Machine: transition(鼠标移动事件)
        Note right of Machine: 保持状态1
        Machine-->>Picker: [Move]
        Picker->>Actions: move(pos)
        Note over Actions: 更新最后一个点位置<br>实时重绘橡皮筋
    end

    Note over User,Actions: t4: 鼠标释放时刻
    
    User->>System: 鼠标释放
    System->>Picker: widgetMouseReleaseEvent()
    Picker->>Machine: transition(鼠标释放事件)
    Note right of Machine: 状态1 → 状态0
    Machine-->>Picker: [End]
    Picker->>Actions: end()
    Note over Actions: 结束选择<br>验证并发出selected信号
```

在`QwtPickerMachine`中，`setState()`函数的参数代表状态机的内部状态，这些状态值是由各个状态机自己定义和维护的，没有统一的含义。不同的状态机使用不同的状态值来表示其特定的交互阶段

像`QwtPickerDragPointMachine`,它有状态值`0`和`1`，分别表示初始状态和拖拽状态。

可以使用状态转换图来描述状态转换，`QwtPickerDragPointMachine`的状态转换图如下：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化完成
    状态0 --> 状态1: 鼠标按下 → Begin + Append
    状态1 --> 状态1: 鼠标移动 → Move
    状态1 --> 状态0: 鼠标释放 → End
```

状态机把事件类型转换为图表操作中的各个状态，完成事件分发。

将复杂的交互逻辑分解为：
- 事件识别（状态机）
- 命令执行（QwtPicker）
- 绘图（橡皮筋、追踪器）

```mermaid
graph TB
    A[事件类型] --> B{状态机处理}
    
    subgraph A [输入事件类型]
        A1[QEvent::MouseButtonPress]
        A2[QEvent::MouseButtonRelease]
        A3[QEvent::MouseMove]
        A4[QEvent::KeyPress]
        A5[QEvent::KeyRelease]
        A6[QEvent::Wheel]
        A7[QEvent::Enter]
        A8[QEvent::Leave]
    end
    
    B --> C[DragPointMachine]
    B --> D[ClickPointMachine]
    B --> E[DragRectMachine]
    B --> F[TrackerMachine]
    
    subgraph C [拖拽点选择状态机]
        C1[按下: Begin + Append<br>进入状态1]
        C2[移动: Move<br>保持状态1]
        C3[释放: End<br>返回状态0]
        C4[按键: 切换状态]
    end
    
    subgraph D [点击点选择状态机]
        D1[按下: Begin + Append + End<br>单次完成]
        D2[移动: 无操作]
        D3[释放: 无操作]
    end
    
    subgraph E [拖拽矩形选择状态机]
        E1[按下: Begin + Append + Append<br>进入状态2]
        E2[移动: Move<br>保持状态2]
        E3[释放: End<br>返回状态0]
    end
    
    subgraph F [追踪器状态机]
        F1[进入: Begin + Append<br>进入状态1]
        F2[移动: Move<br>保持状态1]
        F3[离开: Remove + End<br>返回状态0]
    end
    
    style A fill:#f5f5f5
    style C fill:#e8f5e8
    style D fill:#e3f2fd
    style E fill:#fff3e0
    style F fill:#f3e5f5
```

## QwtPicker内置状态机介绍

### 1. QwtPickerTrackerMachine（追踪器状态机）

#### 用途
实时追踪鼠标位置并显示信息，不进行任何选择操作

#### 状态转换过程

下面的列表按 `QEvent` 类型给出 `QwtPickerTrackerMachine::transition()` 产生的命令序列与目标状态：进入控件或移动鼠标发出 `Begin` + `Append`，持续移动发出 `Move`，离开控件发出 `Remove` + `End`：

```cpp
初始状态: 0 (未追踪)
- QEvent::Enter / QEvent::MouseMove → [Begin, Append] → 状态1
- QEvent::MouseMove (状态1) → [Move] → 状态1  
- QEvent::Leave → [Remove, End] → 状态0
```

#### 状态转换图

下面的状态转换图将同一逻辑可视化；图中各状态的含义（状态 0 = 未追踪，状态 1 = 追踪中）由 `QwtPickerTrackerMachine` 在其 `transition()` 实现中通过 `setState()` 自行定义：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化
    状态0 --> 状态1: 进入/移动 → Begin + Append
    状态1 --> 状态1: 移动 → Move
    状态1 --> 状态0: 离开 → Remove + End
```

#### 适用场景
- 坐标显示
- 鼠标悬停提示
- 实时数值显示
- 测量工具的位置反馈

### 2. QwtPickerClickPointMachine（点击点选择状态机）

#### 用途
通过单次点击选择一个点

#### 状态转换过程

`QwtPickerClickPointMachine::transition()` 一步完成选择：匹配 `MouseSelect1` 的鼠标按下或匹配 `KeySelect1` 的按键会一次性发出 `Begin`、`Append`、`End` 并停留在状态 0，不存在中间状态：

```cpp
初始状态: 0 (等待点击)
- QEvent::MouseButtonPress (匹配MouseSelect1) → [Begin, Append, End] → 状态0
- QEvent::KeyPress (匹配KeySelect1) → [Begin, Append, End] → 状态0
```

#### 状态转换图

下图把这个单步状态机表现为状态 0 上的自环；状态值由 `QwtPickerClickPointMachine` 内部的 `setState()` 调用维护：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化
    状态0 --> 状态0: 鼠标按下/按键 → Begin + Append + End
```

#### 适用场景
- 点选数据点
- 标记特定位置
- 简单的坐标选择
- 快速定位操作

### 3. QwtPickerDragPointMachine（拖拽点选择状态机）

#### 用途
通过拖拽操作精确选择点位置

#### 状态转换过程

`QwtPickerDragPointMachine::transition()` 在匹配 `MouseSelect1` 的按下时启动拖拽（`Begin` + `Append`，进入状态 1），用 `Move` 跟踪鼠标移动与滚轮事件，释放时以 `End` 结束；匹配 `KeySelect1` 的按键在状态 0/1 之间切换，以支持键盘操作：

```cpp
初始状态: 0 (等待开始)
- QEvent::MouseButtonPress (匹配MouseSelect1) → [Begin, Append] → 状态1
- QEvent::MouseMove (状态1) → [Move] → 状态1
- QEvent::Wheel (状态1) → [Move] → 状态1
- QEvent::MouseButtonRelease (状态1) → [End] → 状态0
- QEvent::KeyPress (匹配KeySelect1) → 切换状态0/1
```

#### 状态转换图

下面的状态转换图概括了这些规则；状态 0（空闲）与状态 1（拖拽中）是 `QwtPickerDragPointMachine` 在其 `transition()` 实现里通过 `setState()` 赋予的值：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化
    状态0 --> 状态1: 鼠标按下 → Begin + Append
    状态1 --> 状态1: 鼠标移动/滚轮 → Move
    状态1 --> 状态0: 鼠标释放 → End
    状态0 --> 状态1: 按键 → Begin + Append
    状态1 --> 状态0: 按键 → End
```

#### 适用场景
- 精确位置选择（如实时Panner）
- 需要微调的点选择
- 拖拽定位工具
- 高精度测量

### 4. QwtPickerClickRectMachine（点击矩形选择状态机）

#### 用途
通过两次点击确定矩形区域

#### 状态转换过程

`QwtPickerClickRectMachine::transition()` 跨越三个状态：第一次按下发出 `Begin` + `Append`（状态 1），第一次释放追加对角点（状态 2），再次按下才发出 `End` 回到状态 0。矩形由两次独立点击确定：

```cpp
初始状态: 0 (等待第一次点击)
- QEvent::MouseButtonPress (匹配MouseSelect1) → [Begin, Append] → 状态1
- QEvent::MouseMove (状态1) → [Move] → 状态1
- QEvent::MouseButtonRelease (状态1) → [Append] → 状态2
- QEvent::MouseButtonPress (状态2) → [End] → 状态0
- 键盘事件有对应的多步骤转换
```

#### 状态转换图

下图展示了这一“两次点击”时序；状态 0/1/2 正是 `QwtPickerClickRectMachine` 通过 `setState()` 维护的值，分别表示空闲、第一角已定、矩形待确认：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化
    状态0 --> 状态1: 第一次按下 → Begin + Append
    状态1 --> 状态1: 移动 → Move
    状态1 --> 状态2: 第一次释放 → Append
    状态2 --> 状态0: 第二次按下 → End
```

#### 适用场景
- 精确矩形区域选择
- 需要精确定位的缩放区域
- 坐标对齐的矩形绘制
- 建筑图纸测量

### 5. QwtPickerDragRectMachine（拖拽矩形选择状态机）

#### 用途
通过拖拽操作快速选择矩形区域

#### 状态转换过程

`QwtPickerDragRectMachine::transition()` 在首次 `MouseSelect1` 按下时发出 `Begin` + `Append` + `Append` 并直接跳到状态 2，此后鼠标移动产生 `Move`（实时改变橡皮筋矩形），释放产生 `End`；`KeySelect1` 在状态 0/2 之间切换：

```cpp
初始状态: 0 (等待开始)
- QEvent::MouseButtonPress (匹配MouseSelect1) → [Begin, Append, Append] → 状态2
- QEvent::MouseMove (状态2) → [Move] → 状态2
- QEvent::MouseButtonRelease (状态2) → [End] → 状态0
- QEvent::KeyPress (匹配KeySelect1) → 切换状态0/2
```

#### 状态转换图

下图与点击矩形状态机形成对照：它完全跳过状态 1；状态值由 `QwtPickerDragRectMachine` 通过 `setState()` 赋予：状态 0（空闲）与状态 2（拖拽出实时矩形）：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化
    状态0 --> 状态2: 鼠标按下 → Begin + Append + Append
    状态2 --> 状态2: 鼠标移动 → Move
    状态2 --> 状态0: 鼠标释放 → End
    状态0 --> 状态2: 按键 → Begin + Append + Append
    状态2 --> 状态0: 按键 → End
```

#### 适用场景
- 快速矩形区域选择
- 交互式缩放
- 区域截图工具
- 批量选择操作

### 6. QwtPickerDragLineMachine（拖拽线段选择状态机）

#### 用途
通过拖拽操作选择线段

#### 状态转换过程

`QwtPickerDragLineMachine::transition()` 与拖拽矩形状态机类似，但选择的是一条线段：首次按下发出 `Begin` + `Append` + `Append`（起点与终点）进入状态 1，移动时以 `Move` 更新终点，释放时发出 `End`；`KeySelect1` 切换状态 0/1：

```cpp
初始状态: 0 (等待开始)
- QEvent::MouseButtonPress (匹配MouseSelect1) → [Begin, Append, Append] → 状态1
- QEvent::MouseMove (状态1) → [Move] → 状态1
- QEvent::MouseButtonRelease (状态1) → [End] → 状态0
- QEvent::KeyPress (匹配KeySelect1) → 切换状态0/1
```

#### 状态转换图

下面的状态转换图展示了这一两点拖拽过程；状态 0 与状态 1 由 `QwtPickerDragLineMachine` 自己的 `setState()` 调用定义，分别表示空闲与正在拖拽线段终点：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化
    状态0 --> 状态1: 鼠标按下 → Begin + Append + Append
    状态1 --> 状态1: 鼠标移动 → Move
    状态1 --> 状态0: 鼠标释放 → End
    状态0 --> 状态1: 按键 → Begin + Append + Append
    状态1 --> 状态0: 按键 → End
```

#### 适用场景
- 距离测量工具
- 线段绘制
- 方向指示器
- 角度测量

### 7. QwtPickerPolygonMachine（多边形选择状态机）

### 用途
通过多次点击创建多边形区域

#### 状态转换过程

`QwtPickerPolygonMachine::transition()` 逐个收集顶点：第一次 `MouseSelect1` 按下发出 `Begin` + `Append` + `Append`（状态 1），之后每次按下用 `Append` 追加顶点，移动用 `Move` 预览当前边，匹配 `MouseSelect2` 的按下以 `End` 闭合多边形：

```cpp
初始状态: 0 (未开始)
- QEvent::MouseButtonPress (匹配MouseSelect1) → [Begin, Append, Append] → 状态1
- QEvent::MouseButtonPress (状态1, 匹配MouseSelect1) → [Append] → 状态1
- QEvent::MouseMove (状态1) → [Move] → 状态1
- QEvent::MouseButtonPress (匹配MouseSelect2) → [End] → 状态0
- 键盘事件有对应的多边形绘制逻辑
```

#### 状态转换图

下图展示了状态 1 中的顶点累积循环，以及经由第二个鼠标按键退出的路径；各状态由 `QwtPickerPolygonMachine` 通过 `setState()` 调用维护：

```mermaid
stateDiagram-v2
    [*] --> 状态0: 初始化
    状态0 --> 状态1: 第一次按下 → Begin + Append + Append
    状态1 --> 状态1: 后续按下 → Append
    状态1 --> 状态1: 移动 → Move
    状态1 --> 状态0: 右键/第二按键 → End
```

#### 适用场景
- 复杂区域选择
- 多边形绘制工具
- 自定义形状标注
- 地理信息系统区域选择

## 追踪文本的布局

追踪器状态机决定拾取器的信息显示：鼠标进入画布时 `QwtPickerTrackerMachine` 发出 `Begin` 与 `Append`，移动时发出 `Move`，追踪文本因此跟随光标。`QwtPlotSeriesDataPicker` 用它组织文本内容——每条曲线一行（`色块 名称: 数值`），再加一行携带共同 X 值的表头——并在需要时把这些行按列排布，而不是永远堆在单列里。

### 单列布局的保留条件

只要所有行都能放进拾取区的高度，就保持单列，此时追踪文本与以前完全一致：`valueString()` 生成的 HTML 以及重写了它的子类都不受影响。只有当单列会比绘图区更高时，行才会拆到多列，这正是曲线很多而绘图区很矮时仍然能读到数值的原因。

### 列优先顺序与列数

各行按列优先分配：下一列接着上一列的最后一行往下排，因此阅读顺序仍然是自上而下。

```text
单列，绘图区较矮              同样这些行排成两列
┌──────────────────┐          ┌──────────────────┬──────────────────┐
│ X = 12.5         │          │ X = 12.5         │ ■ d: 7.8         │
│ ■ a: 1.2         │   --->   │ ■ a: 1.2         │ ■ e: 9.0         │
│ ■ b: 3.4         │  被裁剪  │ ■ b: 3.4         │                  │
│ ■ c: 5.6         │          │ ■ c: 5.6         │                  │
└──────────────────┘          └──────────────────┴──────────────────┘
```

列数取「能同时放进拾取区高度与宽度的最小列数」，因此各曲线并排显示，而不是把末尾的行裁掉。布局由三个选项控制：

| 方法 | 默认值 | 说明 |
| ---- | ------ | ---- |
| `setTextColumnLayoutEnabled()` | `true` | `isTextColumnLayoutEnabled()` 查询开关；设为 `false` 则回到原来的单列文本 |
| `setMaxTextColumns()` | `4` | 列数上限；`0`（或负值）表示不限，但绘图区宽度仍然生效 |
| `setTextColumnSpacing()` | `12` 像素 | 两列之间的间距 |

文本框同样不会超出拾取区：比所在列更宽的行在右边缘用省略号截断；曲线名过长时先截断名称，保证数值完整显示。

### `+N more` 行

即使在最宽的排法下仍有行放不下，也不会把行硬挤进框里。拾取器绘制能放下的行，并在最后一个单元格用一行加粗的 `+N more` 报告剩余条数；这一行排在下一条阅读顺序所在的位置，因此剩余数量始终可见。

```text
┌──────────────────┬──────────────────┐
│ X = 12.5         │ ■ d: 7.8         │
│ ■ a: 1.2         │ +3 more          │
│ ■ b: 3.4         │                  │
│ ■ c: 5.6         │                  │
└──────────────────┴──────────────────┘
```

当拾取区窄到只能放下一列时，规则相同：该列的最后一个单元格报告被省略的行数。

### 查询布局

`textColumnCount()` 返回当前特征点、追踪字体与拾取区下追踪文本使用的列数（单列布局为 1）；`textColumnLayout()` 返回整个排布的几何信息：使用的列数、满列的行数、可见行与被省略行，以及每一列的宽度与文本的整体高度。

```cpp
QwtPlotSeriesDataPicker* picker = new QwtPlotSeriesDataPicker(plot->canvas());
picker->setPickMode(QwtPlotSeriesDataPicker::PickYValue);

// 最多六列，列间距 16 像素
picker->setMaxTextColumns(6);
picker->setTextColumnSpacing(16);

// 当前文本的排布，按追踪字体与拾取区实测
const QwtPlotSeriesDataPicker::TextColumnLayout layout = picker->textColumnLayout();
qDebug() << layout.columns << "columns," << layout.hiddenRows << "rows left out";
```

排布计算本身由静态函数 `calculateTextColumnLayout()` 提供。它接收每行的自然宽度、行高、列间距、可用尺寸、最大列数以及溢出行的宽度，因此宿主或测试无需创建拾取器、也无需绘图就能预判排布结果。

> **说明 — 布局跟随绘图区尺寸**
>
> 列数是按当前拾取区测量的，绘图区缩放时会随之变化；`textColumnLayout()` 返回的几何信息始终描述当前尺寸下的排布。

## 总结

所有内置状态机都把事件映射为同样的五个命令（begin、append、move、remove、end），各自定义自己的状态值。新增交互模式时，继承 QwtPickerMachine 并实现 transition() 即可，`QwtPicker` 本身不需要修改。