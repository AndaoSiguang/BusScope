# BusScope 架构设计

> 本文档记录已拍板的架构决策与工程结构基线；需求、里程碑与验收标准见 `doc/PLAN.md`。
> CMake 通用写法遵循 `modern-cmake` skill；本文只写 BusScope 自身的结构与边界。

- 平台：Windows + Linux
- Qt：6.8.3（MinGW 13.1 / Linux 系统 Qt）
- 语言标准：C++17
- 构建：CMake >= 3.25 + CMakePresets.json（预设 `busscope`，构建目录 `${sourceDir}/build`）

## 1. 架构基线（M0 拍板）

| 决策       | 结论                                                                                                                    |
| -------- | --------------------------------------------------------------------------------------------------------------------- |
| 头文件放哪    | 默认与 `.cpp` 放在同一模块目录（教程风格），通过 `PUBLIC FILE_SET HEADERS` 暴露给消费者；只有插件 ABI / 对外安装接口才放入 `include/busscope/<模块>/` 并使用命名空间路径 |
| UI 代码组织  | 主窗口与业务/模型放静态库 `busscopecore`；可执行目标 `busscope` 只留 `main.cpp`（保证 M7 可写单测）                                               |
| 界面方式     | M8 之前只用 Qt Widgets + 纯代码布局，不用 `.ui`、不做 QML/Widgets 混搭                                                                 |
| CMake 结构 | 根 CML 只做 `project`/`find_package`/`option`/`add_subdirectory`；每个目标一个 `CMakeLists.txt`                                 |
| 构建产物     | 全部输出到 `build/`，不入库；插件输出统一到 `build/plugins`                                                                            |

## 2. 目录结构

> 上面第 2.2 节的全景图是目标边界图，不是「M0 就要全部建好」。M0 实际只建下面 2.1 的目录；模块内部的子文件夹（如 `models/`）只是文件分类，不是新 CMake 目标。

### 2.1 M0 实际目录（含 core 内部）

```text
BusScope/
├── CMakeLists.txt                  # 根：cmake_minimum_required、project、find_package(Qt6)、add_subdirectory(src)
├── CMakePresets.json               # 预设 busscope（C++17，binaryDir=${sourceDir}/build）
├── CMakeUserPresets.json           # 本机私有，不提交
├── .gitignore                      # build/、CMakeUserPresets.json、*.user、.qtcreator/
├── AGENTS.md
├── doc/
│   ├── PLAN.md
│   └── ARCHITECTURE.md
├── src/
│   ├── CMakeLists.txt              # add_subdirectory(app)、add_subdirectory(core)
│   ├── app/
│   │   ├── CMakeLists.txt          # 可执行目标 busscope
│   │   └── main.cpp
│   └── core/                       # 静态库 busscopecore
│       ├── CMakeLists.txt
│       ├── mainwindow.h
│       ├── mainwindow.cpp
│       ├── models/                 # M1 起：PacketTableModel 等（仍在 busscopecore 内）
│       ├── delegates/              # M3 起：自定义 Delegate
│       ├── widgets/                # M3/M5 起：十六进制视图、曲线控件（拆 charts 前）
│       └── settings/               # M0/M1 起：QSettings 封装、布局保存恢复
├── resources/
│   ├── icons/
│   └── themes/
└── build/                          # 生成物，不入库
```

`core/` 内部先按文件类型/功能分子目录即可，这些子目录都编译进同一个 `busscopecore`，不会产生跨库链接成本。头文件默认与源文件同目录，通过本模块 CMake 的 `PUBLIC FILE_SET HEADERS`（`BASE_DIRS .`）暴露给 `app` 等消费者。

示例：

```cmake
# src/core/CMakeLists.txt
add_library(busscopecore STATIC)
target_sources(busscopecore
    PRIVATE mainwindow.cpp models/packet_table_model.cpp
    PUBLIC FILE_SET HEADERS
        BASE_DIRS .
        FILES mainwindow.h models/packet_table_model.h
)
target_link_libraries(busscopecore PUBLIC Qt6::Widgets)
```

### 2.2 后续里程碑按需新增（完整目标边界）

```text
BusScope/
├── src/
│   ├── app/                        # 可执行目标 busscope（仅 main.cpp）
│   ├── core/                       # busscopecore：Widgets 前端与交互编排
│   ├── transport/                  # M2：busscope_transport（ITransport + Mock/Tcp/Serial）
│   ├── protocol/                   # M4：busscope_protocol（帧解析/CRC）
│   │   └── include/busscope/protocol/   # 仅插件 ABI 等对外接口头文件
│   ├── storage/                    # M6：busscope_storage（记录/回放/CSV/SQLite）
│   └── dashboard/                  # M8：QML 仪表盘模块与桥接
├── plugins/                        # M4：协议插件（MODULE 目标，输出 build/plugins）
├── resources/                      # 图标、QSS、qrc/qt_add_resources
├── translations/                   # M7：.ts/.qm
├── tests/                          # QtTest / M8 QtQuickTest
├── cmake/                          # M7：CMake 模块、打包配置模板
└── build/                          # 生成物，不入库
```

各服务模块内部同样默认扁平放（头文件与 `.cpp` 同目录），例如 `src/transport/`：`itransport.h`、`mock_transport.h/.cpp`、`tcp_transport.h/.cpp`、`serial_transport.h/.cpp`；确有对外/插件接口时才用 `include/busscope/<模块>/`。

目录随里程碑逐步建立，不提前创建空模块：

| 里程碑 | 新增目录/目标 |
|---|---|
| M0 | `src/app`、`src/core`、`resources/`、根 CML/preset/.gitignore |
| M1–M3 | 在 `core/` 内增加 `models/`、`delegates/`、`widgets/`；`tests/` 可开始添加单测 |
| M2 | `src/transport/` → `busscope_transport` |
| M4 | `src/protocol/` → `busscope_protocol`、`plugins/` → 插件 MODULE 目标 |
| M6 | `src/storage/` → `busscope_storage` |
| M7 | `translations/`、`cmake/` 打包配置、导出/安装规则 |
| M8 | `src/dashboard/` → QML 模块 + `tests/qml/` |

### 2.3 头文件路径规则（深路径 vs 扁平）

目录深度与“是否现代 CMake”无关；现代 CMake 通过 target 和 `FILE_SET HEADERS` 表达接口，物理路径只决定头文件的 include 命名空间。

CMake 机制：

```cmake
target_sources(busscopecore
    PRIVATE mainwindow.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS .
            FILES mainwindow.h
)
```

- `BASE_DIRS` 会成为该目标（及其消费者，取决于 `PRIVATE`/`PUBLIC`/`INTERFACE`）的 include 根目录；
- `BASE_DIRS .` 时，消费者写 `#include "mainwindow.h"`；
- `BASE_DIRS include` 且文件放 `include/busscope/<模块>/foo.h` 时，消费者写 `#include <busscope/<模块>/foo.h>`；
- 物理多深，CMake 都能工作；深路径只用于管理“对外命名空间”。

判断规则：

| 条件 | 路径选择 |
|---|---|
| 头文件会被安装/导出，供其他项目 `find_package` 使用 | 深路径 `include/busscope/<模块>/...` |
| 头文件是跨 `.dll`/`.so` 插件或外部 ABI 契约 | 深路径 + 独立最小接口目标 |
| 存在与其他模块/第三方同名头冲突风险或需要公共命名空间 | 加命名空间路径 |
| 仅项目内部模块之间的接口（如 `mainwindow.h`） | 留在模块目录扁平放，`FILE_SET HEADERS` 暴露即可 |
| 仅模块内部私有实现 | 与 `.cpp` 同目录，不放入 `PUBLIC` 头文件集 |

BusScope 的落地约定：

- `src/core/`、`src/transport/` 等内部模块：头文件默认与 `.cpp` 同目录（可按功能分子文件夹，如 `core/models/`，但仍在同一目标内）；
- `src/protocol/include/busscope/protocol/`（M4）：仅放插件 ABI 等对外接口头文件；
- 只有出现“安装/导出/外部 ABI”真实需求时才迁移到 `include/busscope/<模块>/`，不提前建深路径。

## 3. 目标与依赖方向

```text
busscope (EXE，仅 main.cpp)
    └── PRIVATE busscopecore, Qt6::Widgets...

busscopecore (STATIC)            # MainWindow / Model / 设置
    ├── PRIVATE busscope_transport（M2）
    ├── PRIVATE busscope_protocol（M4）
    ├── PRIVATE busscope_storage（M6）
    └── Qt6::Widgets / Network / Sql ...

busscope_transport (STATIC)      # ITransport、Mock/Tcp/Serial
    └── Qt6::Core / Network / SerialPort

busscope_protocol (STATIC)       # 帧解析、CRC16、插件接口，不依赖 Widgets
    └── Qt6::Core（或纯标准库）

busscope_storage (STATIC)        # 记录、回放、导出、SQLite
    ├── PRIVATE busscope_protocol
    └── Qt6::Core / Sql

plugins/<name> (MODULE)          # 协议插件，独立加载
    └── busscope_protocol_api（INTERFACE，插件头文件）
        Qt6::Core

src/dashboard (QML module, M8)
    └── busscopecore / 数据模型
```

约束：

- 依赖只能自上而下，禁止反向依赖；`protocol` 不得依赖 UI/Widgets。
- 每个库用作用域关键字表达接口：实现细节 `PRIVATE`，对外接口/头文件 `PUBLIC` 或 `INTERFACE`。
- 跨模块头文件通过 `target_sources(... PUBLIC FILE_SET HEADERS BASE_DIRS ... FILES ...)` 暴露，不靠全局 include 目录；模块内部默认头文件与源文件同目录，只有插件 ABI/对外安装接口使用 `include/busscope/<模块>/`。
- 插件边界只暴露纯 C++/Qt 稳定接口，禁止把 `QString`、`std::vector` 等 STL/Qt 容器跨 ABI 边界传递（M4 实现时遵守，具体接口在 M4 定义）。
- 业务/数据模型不依赖具体传输方式；传输层、协议层、存储层之间通过明确接口解耦。

## 4. 命名约定

- 目标名：可执行 `busscope`；库 `busscope_<模块>` 或 `busscopecore`；测试 `tst_<主题>`。
- 目录与文件名小写；模块内部头文件直接使用文件名，只有对外/插件头文件使用 `busscope/<模块>/...` 命名空间路径。
- 安装/导出命名空间（M7 需要时）：`BusScope::`。

## 5. 模块拆分准则（何时拆分目标）

核心判断：

> 当一个东西被“第二个使用者”需要，而那个使用者不需要它所在模块的其余部分（尤其是不需要的依赖）时，就该拆。

拆分的对象是 **CMake 目标**，不是文件夹。先在模块内用子目录整理文件不改变依赖关系；只有依赖边界需要改变时才新建目标。

### 5.1 拆分触发条件

满足以下至少 2 条，且是当前或下个里程碑真实发生的需求时才拆：

1. **出现第二个消费者**：另一个模块、QML、插件或测试只需要其中一部分，不需要原模块其余内容；
2. **依赖污染**：不拆会导致消费者被迫链接不需要的东西（Widgets、QtCharts、SerialPort、Sql、整个主窗口）；
3. **无界面/跨平台测试困难**：测试某段逻辑不得不创建 `QApplication`/窗口或真实设备；
4. **需要独立替换或设为可选**：例如 QtCharts 原型替换为自绘、串口支持可选；
5. **改动放大**：改一个小功能牵动大量无关文件，或出现反向/循环依赖压力；
6. **构建/部署变重**：某个重依赖通过很小的功能泄漏到主程序。

### 5.2 不应拆分的情形

- 只是“以后可能有人复用”或“看起来更整齐”；
- 只有一个消费者，拆完原模块仍要链接回来，没有消除任何依赖；
- 仅仅想按 `models/`、`views/`、`utils/` 分目录——分目录不等于拆目标；
- 拆分带来的头文件边界、CMake 与链接维护成本超过当前收益。

### 5.3 候选拆分与触发示例

| 候选模块 | 留在原处时 | 触发拆分的情形 | 拆分后边界 |
|---|---|---|---|
| `busscope_models` | M1–M3 表格/树 Model 与 `MainWindow` 同在 `busscopecore`，只有一个消费者 | M8 QML 仪表盘或无 GUI 单测需要 Model，但 QML 不应被迫依赖 Widgets/主窗口 | Model 与数据适配只依赖 `Qt6::Core`；`core`、`dashboard`、`tests` 共同链接它 |
| `busscope_domain` | `Frame` 定义在 `protocol`，`core`/`storage` 都使用它，短期依赖可接受 | 插件或 `storage` 为使用共享类型被迫链接整个解析器；共享类型散落导致修改扩散或反向依赖 | 纯数据结构（`Frame`/`Sample`/`Channel` 等）独立，`protocol`/`storage`/`core`/`protocol_api` 指向它 |
| `busscope_charts` | M5 曲线控件写在 `core`，QtCharts 依赖会进入 `core` 且永久保留 | QtCharts 版本要整体替换为 `QPainter` 自绘，或曲线控件需独立复用/可选依赖 | 曲线控件作为独立 UI 组件目标，对外提供稳定接口；`core` 只依赖接口 |
| `busscope_transport_serial` 等 | 所有传输实现都在 `busscope_transport`，统一依赖 `Qt6::SerialPort` | 未安装 SerialPort 的环境仍需构建/测试 Mock 或 TCP；串口成为可选能力 | 可选传输实现单独成目标，或通过编译选项隔离 |
| `busscope_session` / `busscope_applogic` | M6 录制/回放编排以槽和连接形式留在 `core` | 编排长成与界面无关的状态机，需要无 GUI 单测，或被 QML 复用 | 不依赖 Widgets 的应用流程层，`core` 只做界面绑定 |

### 5.4 里程碑内的既定新增（非从 core 拆分）

以下模块本身就有独立职责与边界，按里程碑直接新增，不是等 `core` 膨胀后再拆：

- M2 `src/transport`：隔离串口/TCP/线程/重连，`core` 不直接接触 `QSerialPort`/`QTcpSocket`；
- M4 `src/protocol` + `plugins`：解析器无 UI 依赖可单测，插件有 ABI 与运行时加载边界；
- M6 `src/storage`：文件格式、SQLite、迁移独立且可测；
- M8 `src/dashboard`：QML 模块独立打包与测试。

### 5.5 真正拆分时的操作

1. 新建模块目录与 `CMakeLists.txt`，定义新目标；
2. 把对外头文件移到新模块，用 `FILE_SET HEADERS` 暴露（默认与源文件同目录；涉及 ABI/安装接口时放 `include/busscope/<模块>/`）；
3. 修改消费者与测试的 `target_link_libraries`，保证依赖方向仍为自上而下且无循环；
4. 若只是头文件/接口约束，可用 `INTERFACE` 目标，不必新建静态库；
5. 同步更新本文档第 2～3 节及 `doc/PLAN.md` 中相关进度说明。

## 6. 本文档的维护方式

- M0 完成时确认第 1～4 节与实际工程一致。
- 后续每个里程碑如果新增/改动模块边界、目录或依赖方向，在同一次 commit 更新本文档对应章节。
- 需求、范围与验收不在本文档重复维护，统一引用 `doc/PLAN.md`。
