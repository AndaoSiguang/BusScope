# BusScope 项目约定

- Qt 6.8.3 桌面应用（Windows + Linux 双平台）；C++17；CMake 3.25+。
- 项目规划见 `doc/PLAN.md`，架构与目录约定见 `doc/ARCHITECTURE.md`。
- 根 `CMakeLists.txt` + `CMakePresets.json`（预设名 `busscope`，构建目录 `${sourceDir}/build`）；源码在 `src/`：`src/app` 为可执行薄壳，`src/core` 为 `busscopecore` 静态库。
- CMake 写法统一遵循用户级 skill `modern-cmake`（CMake 4.x 教程目标式风格）。
