# 版本控制

这是一个版本控制的仓库

## 实现说明

默认产品版本为 `v0.1.0`。其唯一维护位置是 `version.h` 中的三个 `PRODUCT_VERSION_*` 宏。发布新的产品版本时，请修改这些宏，并同步更新本文档中显示的版本号。

产品版本与 CMake 的 `PROJECT_VERSION` 用途不同。产品版本用于标识应用程序的发布版本；`PROJECT_VERSION` 是由顶层 `CMakeLists.txt` 配置的源码树基准版本，它会作为基础版本嵌入，但不会覆盖产品版本。

`version_info.cmake` 是源码元数据快照，其中包含当前 Git HEAD 的 12 位提交 ID 和提交时间。该提交时间是 Git 为 HEAD 记录的时间，而非构建时间或当前系统时间。

可在任意工作目录中使用以下命令手动刷新快照：

```sh
/path/to/version/gen_version_info.sh
```

CMake 会读取此快照，但不会访问 `.git`、运行 Git 或调用生成脚本。如果 `version_info.cmake` 不存在，或其中任一值为空，生成的 `version_config.h` 会将对应值设为 `unknown`，从而确保配置和编译仍能以可复现的方式完成。

## 嵌入现有 CMake 工程

将本目录放入业务工程，例如：

```text
your_project/
├── CMakeLists.txt
└── your_project/
    └── version/
        ├── CMakeLists.txt
        ├── gen_version_info.sh
        ├── version.cc
        ├── version.h
        ├── version_config.h.in
        └── version_info.cmake
```

将 `version.cc` 中包含自身头文件的路径改为实际工程路径：

```cpp
#include "your_project/version/version.h"
```

然后在顶层 `CMakeLists.txt` 中先加载版本目录，将 `version.cc` 加入需要使用版本信息的目标，并同时加入源码根目录和生成头文件目录：

```cmake
cmake_minimum_required(VERSION 3.16)
project(your_project VERSION 1.0.0 LANGUAGES CXX)

add_subdirectory(your_project/version version_generated)

add_executable(your_app
    src/main.cc
    your_project/version/version.cc)

target_include_directories(your_app PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_BINARY_DIR}/version_generated")
```

其中，源码根目录用于查找 `your_project/version/version.h`，`version_generated` 用于查找 CMake 根据 `version_config.h.in` 生成的 `version_config.h`。

## 在业务代码中使用

包含版本头文件后，可以输出简要信息或面板，也可以读取单个字段：

```cpp
#include <iostream>

#include "your_project/version/version.h"

int main() {
  // 适合 --version：产品版本、提交时间和提交 ID。
  std::cout << Version::PrintText();

  // 适合程序启动时展示完整版本面板。
  std::cout << Version::PrintPanel();

  // 需要拼接到日志、诊断信息或协议字段时，读取单个值。
  const Version& info = Version::Instance();
  std::cout << "version: " << info.version() << '\n'
            << "base version: " << info.base_version() << '\n'
            << "commit time: " << info.commit_time() << '\n'
            << "commit id: " << info.commit_id() << '\n';
}
```

`version()` 返回由 `PRODUCT_VERSION_MAJOR`、`PRODUCT_VERSION_MINOR` 和 `PRODUCT_VERSION_PATCH` 组成的产品版本；`base_version()` 返回顶层 CMake 的 `PROJECT_VERSION`。这些访问器返回的引用由进程内的 `Version` 单例持有，调用方无需释放，也不应修改。

发布新版本时，只需更新 `version.h` 中的产品版本宏以及本 README 中显示的产品版本号。当源码快照需要指向更新的 Git HEAD 时，请运行 `gen_version_info.sh`。顶层的 `PROJECT_VERSION` 仍作为独立维护的项目基准版本。
