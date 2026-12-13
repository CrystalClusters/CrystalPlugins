# CrystalPlugins

> v1.0.0 · [版本发行说明](CHANGELOG.md)

水晶簇插件体系协议与加载器内核（亦是水晶簇引擎的微内核底座），纯 C 编写。

`CrystalPlugins` 借鉴“Mod 加载器”理念：内核本身不包含任何图形、窗口、UI 或业务逻辑，只定义模块如何被加载、注入宿主服务、按索引安全分发、组合依赖以及在不改变句柄地址的前提下完成热重载与状态迁移。所有引擎能力或通用应用功能均以独立 `.plg` 插件形式按需装配。

## 核心特性

- **纯 C ABI**：固定宽度类型与不透明句柄（`CCPLUGIN`），公共头文件不引入 `<Windows.h>` 等系统头污染，原生兼容 C 与 C++ 接入。
- **稳定句柄与原地热重载**：句柄层与运行时层分离，`cc_plugin_reload` 通过原子引用计数排空在途调用、由新插件 `plugin_move` 接管状态并原地切换运行时，依赖方持有的句柄地址全程不变。
- **宿主服务表注入**：通过 `CCHOSTSERVICETABLE` 向插件注入 `CrystalStd` 基础设施与 `services.plugin.*` 插件管理接口，隔离不同模块的 C 运行时边界。
- **包装头宏复用**：支持 `#ifndef CC_CALL_PLUGIN_API` 宏约定，同一份插件包装头可同时在宿主和其他插件中复用。
- **跨平台一致**：面向 Windows、Linux 与 Android（ELF / PE 动态库统一约定 `.plg` 后缀）。

## 目录结构

```text
CHANGELOG.md    版本发行说明
CCMake/         CCMake 可执行文件与项目构建脚本（.mc / .mk）
depends/        CrystalStd 底层标准库依赖（头文件与各平台静态库）
docs/           插件协议规范与测试文档
include/        对外公共头文件（crystal_plugins.h）
src/
├── core/       插件加载器内核源码
├── demo/       最小宿主与演示插件（demo_plugin.plg）
└── test/       插件协议自动化测试与 fixture 插件
out/            构建产物（不纳入版本管理）
```

## 构建前准备

> CrystalClusters 体系的软件，大部分自带工具链环境。

本项目的工具链依赖下载地址：

[百度网盘](https://pan.baidu.com/s/5WPi94jXf8ajy7JjkgtJmQQ)

**使用说明：**

从网盘中下载对应平台、架构的压缩包（`.zip`），放到项目根目录，就地解压即可（确保生成 `toolchain/` 目录）。

## 依赖项

- [CCMake](https://github.com/CrystalClusters/CCMake) — 水晶簇内部项目构建工具
- [CrystalStd](https://github.com/CrystalClusters/CrystalStd) — 水晶簇底层标准库

上述项目均归属于 [CrystalClusters](https://github.com/CrystalClusters) 组织。

## 构建

默认执行 `debug` 构建（`-O0 -g3 -Wall -Wextra`）；传入 `release` 时启用优化与严格告警（`-O2 -DNDEBUG -DCC_RELEASE -Wall -Wextra -Werror`）。Windows 两种模式均额外追加 `-fexec-charset=GBK`。

### 单平台本机开发构建

```bat
:: Windows 原生构建 (out\windows_amd64_bin\)
build.bat
build.bat release
```

```bash
# Linux 原生构建 (out/linux_amd64_bin/)
bash build.sh
bash build.sh release

# Android Termux 终端原生构建 (out/android_arm64_termux_bin/)
bash build_termux.sh
bash build_termux.sh release
```

**开发构建主要产物（位于 `out/<平台>_bin/`）：**

```text
out/<平台>_bin/
├── libCrystalPlugins.a      插件加载器静态库
├── CrystalDemo(.exe)        最小演示宿主
├── demo_plugin.plg          最小演示插件
├── CrystalPluginsTest(.exe) 协议测试程序
└── test_plugins/*.plg       协议测试 fixture 插件
```

### Linux 一站式全平台交叉编译与发行构建

在配齐便携 `toolchain/`（包含 `x86-64-glibc-stable`、`mingw-gcc-cross`、`android-ndk-llvm`，无需配置系统环境变量）的 Linux `x86_64` 宿主机上，可直接通过 `CCMake` 一键交叉编译所有受支持平台并生成纯净发行目录（仅含下游开发所需的头文件、各平台静态库及协议文档，不含测试产物）：

```bash
# 一键生成多平台发行包
bash release.sh

# 发行前额外执行全平台完整宿主与插件链接校验
bash release.sh --verify-link
```

**发行产物结构（位于 `release/CrystalPlugins-v<版本>/`）：**

```text
release/CrystalPlugins-v1.0.0/
├── include/
│   └── crystal_plugins.h
├── linux_amd64_bin/
│   └── libCrystalPlugins.a
├── windows_amd64_bin/
│   └── libCrystalPlugins.a
├── android_arm64_bin/
│   └── libCrystalPlugins.a
├── android_arm32_bin/
│   └── libCrystalPlugins.a
├── android_x86_64_bin/
│   └── libCrystalPlugins.a
├── android_arm64_termux_bin/
│   └── libCrystalPlugins.a
├── docs/
│   └── 水晶簇插件协议.md
├── CHANGELOG.md
└── LICENSE
```

## 宿主链接说明

外部项目链接 `libCrystalPlugins.a` 与 `libCrystalStd.a` 时，须将 `-lCrystalPlugins` 置于 `-lCrystalStd` 之前，并对 `libCrystalStd.a` 启用 `--whole-archive`（否则 `CrystalStd` 的自动初始化/逆初始化构造器会被归档抽取规则丢弃）：

```bash
# Linux
gcc ... -lCrystalPlugins -Wl,--whole-archive -lCrystalStd -Wl,--no-whole-archive -lpthread -ldl -lm

# Windows (MinGW64)
gcc ... -lCrystalPlugins -Wl,--whole-archive -lCrystalStd -Wl,--no-whole-archive -lws2_32 -liphlpapi

# Android (NDK APP)
clang ... -lCrystalPlugins -Wl,--whole-archive -lCrystalStd -Wl,--no-whole-archive -ldl -lm -llog

# Android (Termux 终端)
clang ... -lCrystalPlugins -Wl,--whole-archive -lCrystalStd -Wl,--no-whole-archive -ldl -lm
```

## 演示与测试

运行最小演示宿主：

```bat
out\windows_amd64_bin\CrystalDemo.exe
```

```bash
./out/linux_amd64_bin/CrystalDemo
```

运行协议自动化测试（覆盖加载、分发、依赖组合、释放、原地热重载、并发排空与非法输入拦截）：

```bat
test.bat
test.bat ALL
test.bat RELOAD
test.bat DEPENDENCY
```

```bash
bash test.sh
bash test.sh ALL
bash test.sh RELOAD
bash test.sh DEPENDENCY
```

测试覆盖插件协议本身，不覆盖后续业务插件。用例与目录说明见 [测试文档](docs/tests/README.md)。

## 文档与规范

- [水晶簇插件协议 V1.0](docs/水晶簇插件协议.md)
- [协议测试用例文档](docs/tests/plugin_protocol.md)
- [代码编写规范](https://github.com/CrystalClusters/CrystalStd/blob/main/docs/%E4%BB%A3%E7%A0%81%E9%A3%8E%E6%A0%87%E6%8C%87%E5%8D%97.md)

## 许可证

本项目使用 [MIT License](LICENSE)。
