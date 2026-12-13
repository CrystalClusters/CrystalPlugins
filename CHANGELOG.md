# 版本发行说明

每次发版在本文件顶部追加一节。

## v1.0.0（2026-12-13）

- **协议与核心接口**：确立水晶簇插件协议 V1.0，提供 `cc_plugin_import`、`cc_plugin_release`、`cc_plugin_info`、`cc_plugin_reload` 与 `cc_plugin_dispatch` 五个宿主核心接口及标准错误码（`CC_PLUGIN_OK` / `CC_PLUGIN_ERR_*`）。
- **稳定句柄与原地热重载**：拆分外层句柄与内层运行时结构，支持调用引用计数排空、超时回滚、状态版本迁移以及依赖方无感原地热重载；句柄内部托管依赖列表深拷贝。
- **服务表与宏约定**：通过 `CCHOSTSERVICETABLE.plugin` 注入插件管理子表，提供 `CCAPI` / `CCHID` 符号可见性宏与 `CC_CALL_PLUGIN_API` 包装头重定向约定，公共头文件移除平台系统头污染并兼容 C++ 引入。
- **跨平台与构建**：基于 `CCMake` 与 `CrystalStd v1.1.1` 实现 Windows / Linux / Android（NDK 多架构与 Termux 终端双体系）一致路径与动态库封装，支持 `debug` 与 `release` 双模式构建及 Linux 一站式全平台交叉发行。
- **演示与测试**：提供最小演示宿主与 `demo_plugin.plg`，内置覆盖加载、分发、依赖、释放、热重载、并发与非法输入的自动化协议测试套件。
