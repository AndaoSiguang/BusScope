# BusScope 编码规范

> 精简版，重点统一命名；新写/重构代码按此执行，历史代码可随重构逐步迁移。

## 命名规范

| 对象 | 命名规则 | 正确示例 | 反例 |
|---|---|---|---|
| 类 / 结构体 | PascalCase | `MainWindow`、`PacketTableModel` | `mainwindow`、`packet_model` |
| 接口类 | `I` + PascalCase | `ITransport`、`IProtocolPlugin` | `transport_interface` |
| 成员函数 | lowerCamelCase，动词开头 | `createFileUi()`、`saveSettings()` | `CreateMenu()`、`save_settings()` |
| 槽函数 | lowerCamelCase，动作 | `openFile()`、`closeEvent()` | `on_open_file()` |
| 信号函数 | lowerCamelCase，描述已发生事件 | `dataReceived()`、`connectionStateChanged()` | `sendData()`（像命令） |
| 成员变量 | `m_` + lowerCamelCase | `m_logEdit`、`m_viewMenu` | `log_edit`、`menubar` |
| 局部变量 / 参数 | lowerCamelCase，语义化 | `exitAction`、`logEdit`、`parent` | `a`、`tmp`、`label_central` |
| 编译期常量 | `k` + PascalCase | `kDefaultWidth`、`kMaxRows` | `DEFAULT_WIDTH`（统一选一种） |
| 枚举类型 | PascalCase，优先 `enum class` | `enum class ConnectionState` | `enum connection_state` |
| 枚举值 | PascalCase | `ConnectionState::Disconnected` | `DISCONNECTED` |
| 文件名 / 目录 | 小写；多词用 `snake_case` | `packet_table_model.h`、`transport/` | `PacketTableModel.h` |
| Qt `objectName` | PascalCase，固定英文，不翻译 | `"LogDock"`、`"FileToolbar"` | `"日志窗口"`、`"dock1"` |
| QSettings key | `/` 分隔的固定英文路径 | `"MainWindow/geometry"` | `"窗口/尺寸"` |
| CMake 目标 | 小写 `snake_case` | `busscope`、`busscopecore`、`busscope_transport` | `BusScope`（可执行目标名按已有约定保留小写） |

## 局部变量 / 参数的词序规则

统一原则：**对象/控件用“名词在前、限定词在后”；动作/函数用“动词在前、对象在后”。**

| 类型 | 规则 | 正确示例 | 反例 |
|---|---|---|---|
| 控件、菜单、工具栏、dock 等对象 | 名词 + 限定词（lowerCamelCase） | `logDock`、`centralLabel`、`fileMenu`、`fileToolbar`、`logEdit`、`printToolbar` | `dockLog`、`labelCentral`、`menuFile` |
| `QAction` 变量 | 动词 + 名词 + `Action` | `openFileAction`、`openProjectAction`、`exitAction`、`directPrintAction` | `fileOpenAction`、`fileOpen`、`action_open_file` |
| 函数 / 槽 / 信号（动作） | 动词 + 对象 | `openFile()`、`createFileUi()`、`saveSettings()`、`dataReceived()` | `fileOpen()`（函数） |
| bool 状态变量 | `is` / `has` / `can` / `should` + 描述 | `isConnected`、`hasUnsavedChanges`、`canUndo` | `connectedFlag`、`fileOpen` |
| 数量 / 下标 | 名词 + `Count` / `Index` | `rowCount`、`currentIndex` | `countRows`、`idx` |
| 迭代临时变量 | 语义化名词；短循环允许 `i`/`row` | `for (int row = 0; ...)` | 到处都是 `i`/`tmp` |

所以 `openFile` 和 `fileOpen` 二选一时：

- **动作对象 `QAction`**：用 `openFileAction`（动词开头，说明“打开文件这个动作”）；
- **表示“文件打开状态”的 bool**：用 `isFileOpen`（不要用 `openFile`）；
- **函数名**：用 `openFile()`（动词开头）；
- **表示文件相关控件/对象**：用 `fileMenu`、`fileToolbar`（名词开头）。

## 额外约定

1. **控件、菜单、工具栏的指针尽量用语义化局部变量**；只有需要跨函数访问时才提升为成员，如 `QAction *m_exitAction = nullptr;`。
2. **用户可见文字用 `tr()`**，技术标识（`objectName`、QSettings key）不用 `tr()`。
3. **文件名**：新文件使用小写 `snake_case`；已有 `mainwindow.h/.cpp` 可以保留，不必为了改名折腾。
4. **不要使用**：
   - 匈牙利命名法：`strName`、`pWidget`；
   - 类型/位置后缀：`label_central`、`log_edit`、`bottom_state`；
   - 变量/函数名用下划线连接：`open_file`、`exit_program`（下划线只用于文件名）；
   - `NULL` / `0` 当空指针，统一 `nullptr`。

## 当前代码命名对照

| 现在 | 改成 |
|---|---|
| `open_file` | `openFileAction` |
| `open_project` | `openProjectAction` |
| `exit_program` | `exitAction` |
| `director_print` | `directPrintAction` |
| `logDock` / `dockWidget` | 局部变量 `logDock`；若作为成员则 `m_logDock` |
| `log_edit` | `logEdit`；若作为成员则 `m_logEdit` |
| `label_central` | `centralLabel` |
| `bottom_state` | 不需要变量，直接 `statusBar()->showMessage(...)` |
| `fileToolBar` / `printToolBar` | `fileToolbar` / `printToolbar` |
| `MainWindow` 辅助函数 | `createFileUi()`、`createLogUi()`、`createCentralWidget()`、`createStatusBar()`、`loadSettings()`、`saveSettings()` |
