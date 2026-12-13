# 插件协议用例

本文描述插件协议测试用例。全部用例使用公共 `crystal_plugins.h`，不访问插件内部结构。

接口表校验只覆盖导入阶段。热重载测试假定新插件保持既有接口组和索引兼容，旧状态版本识别属于测试插件 `plugin_move` 的责任。

## PLG-IMPORT-001 加载并读取插件信息

- 状态：自动
- 前置：`lifecycle_v1.plg` 已构建
- 步骤：加载插件，读取信息，调用探测与状态设置接口，释放插件
- 预期：句柄有效，插件名称和版本正确，初始状态正确，释放成功
- 代码：[test_import.c](../../src/test/cases/test_import.c)
- 平台：Windows、Linux

## PLG-IMPORT-002 拒绝不存在的插件路径

- 状态：自动
- 前置：测试程序中不存在 `missing_plugin.plg`
- 步骤：尝试加载不存在的插件
- 预期：返回 `NULL`
- 代码：[test_import.c](../../src/test/cases/test_import.c)
- 平台：Windows、Linux

## PLG-IMPORT-003 复用脏内存块时句柄与上下文正常清零

- 状态：自动
- 前置：`lifecycle_v1.plg` 已构建
- 步骤：通过 `ccalloc` 申请并写满非零字节的内存块后释放回空闲链表，随后加载插件、调用探测接口并释放插件
- 预期：句柄状态与宿主上下文输出字段均已清零，加载、分发与释放全部成功
- 代码：[test_import.c](../../src/test/cases/test_import.c)
- 平台：Windows、Linux

## PLG-IMPORT-004 传入绝对路径时不受 `argv_0` 影响

- 状态：自动
- 前置：`lifecycle_v1.plg` 已构建
- 步骤：将测试插件路径解析为绝对路径，同时传入非空 `argv_0` 调用 `cc_plugin_import`
- 预期：加载器直接按绝对路径打开插件而不重复拼接 `argv_0` 目录，探测与释放成功
- 代码：[test_import.c](../../src/test/cases/test_import.c)
- 平台：Windows、Linux

## PLG-DISPATCH-001 调用接口并传递上下文

- 状态：自动
- 前置：`lifecycle_v1.plg` 已构建
- 步骤：设置状态值，然后通过探测接口读取
- 预期：设置接口返回 `0`，读取值为 `42`
- 代码：[test_dispatch.c](../../src/test/cases/test_dispatch.c)
- 平台：Windows、Linux

## PLG-DISPATCH-002 拒绝非法接口索引

- 状态：自动
- 前置：插件已加载
- 步骤：使用空句柄、非法接口组、非法接口索引和空上下文调用
- 预期：全部返回非零值，且不执行合法接口
- 代码：[test_dispatch.c](../../src/test/cases/test_dispatch.c)
- 平台：Windows、Linux

## PLG-DEPEND-001 依赖方通过服务表调用原地重载插件

- 状态：自动
- 前置：`lifecycle_v1.plg`、`lifecycle_v2.plg` 与 `dependent.plg` 已构建
- 步骤：加载插件 A 和依赖 A 的插件 B，通过 B 调用 A，然后原地热重载 A 并再次通过 B 调用
- 预期：A 的句柄地址不变，B 通过同一句柄分别看到 A 的 v1 和 v2 实现
- 代码：[test_dependency.c](../../src/test/cases/test_dependency.c)
- 平台：Windows、Linux

## PLG-DEPEND-002 栈上依赖描述失效后依赖插件自身热重载

- 状态：自动
- 前置：`lifecycle_v1.plg`、`dependent.plg` 与 `future_v9.plg` 已构建
- 步骤：在子函数栈帧上构造 `CCPLUGINDEPENDS` 加载依赖插件 B，返回后覆盖栈内存，随后将 B 原地热重载到 `future_v9` 并继续调用依赖接口
- 预期：加载器托管的依赖快照保持有效，B 热重载成功且仍能正常调用插件 A
- 代码：[test_dependency.c](../../src/test/cases/test_dependency.c)
- 平台：Windows、Linux

## PLG-RELEASE-001 正常释放插件

- 状态：自动
- 前置：`lifecycle_v1.plg` 已加载
- 步骤：调用 `cc_plugin_release`
- 预期：返回 `0`
- 代码：[test_release.c](../../src/test/cases/test_release.c)
- 平台：Windows、Linux

## PLG-RELEASE-002 释放等待在途调用结束

- 状态：自动
- 前置：插件已加载且延迟接口可用
- 步骤：线程调用 100 ms 延迟接口，随后释放插件
- 预期：释放等待调用完成，返回 `0`，在途调用完成
- 代码：[test_release.c](../../src/test/cases/test_release.c)
- 平台：Windows、Linux

## PLG-RELOAD-001 迁移状态并替换插件

- 状态：自动
- 前置：`lifecycle_v1.plg` 与 `lifecycle_v2.plg` 已构建
- 步骤：在 v1 设置状态值，然后热重载到 v2
- 预期：返回 `CC_PLUGIN_OK`，原句柄切换到 v2，状态值保留，迁移次数为 `1`
- 代码：[test_reload.c](../../src/test/cases/test_reload.c)
- 平台：Windows、Linux

## PLG-RELOAD-002 迁移失败时保留旧插件

- 状态：自动
- 前置：旧插件可迁移，`move_fail.plg` 已构建
- 步骤：尝试热重载到迁移失败插件
- 预期：返回非零错误码，旧句柄仍可调用，状态未被破坏
- 代码：[test_reload.c](../../src/test/cases/test_reload.c)
- 平台：Windows、Linux

## PLG-RELOAD-003 排空超时后恢复旧插件

- 状态：自动
- 前置：插件延迟接口可用
- 步骤：延迟调用进行中时，以 5 ms 超时发起热重载
- 预期：热重载返回非零错误码，在途调用结束后旧插件恢复可调用
- 代码：[test_reload.c](../../src/test/cases/test_reload.c)
- 平台：Windows、Linux

## PLG-RELOAD-004 拒绝不兼容的旧状态版本

- 状态：自动
- 前置：`future_v9.plg` 与 `lifecycle_v2.plg` 已构建
- 步骤：从状态版本 9 的插件热重载到只识别旧版本的 v2 插件
- 预期：新插件主动拒绝迁移并输出提示，返回非零错误码，旧句柄保持有效
- 代码：[test_reload.c](../../src/test/cases/test_reload.c)
- 平台：Windows、Linux

## PLG-CONC-001 热重载等待在途调用并拒绝新调用

- 状态：自动
- 前置：插件延迟接口可用
- 步骤：延迟调用进行中时启动热重载，并尝试调用旧句柄
- 预期：热重载期间的新调用返回非零，热重载等待旧调用后成功
- 代码：[test_concurrency.c](../../src/test/cases/test_concurrency.c)
- 平台：Windows、Linux

## PLG-CONC-002 热重载期间拒绝释放旧插件

- 状态：自动
- 前置：插件延迟接口可用
- 步骤：延迟调用进行中时启动热重载，然后尝试释放旧句柄
- 预期：释放返回非零，热重载完成后原句柄可正常释放
- 代码：[test_concurrency.c](../../src/test/cases/test_concurrency.c)
- 平台：Windows、Linux

## PLG-INVALID-001 拒绝缺少清理接口的插件

- 状态：自动
- 前置：`missing_clear.plg` 已构建
- 步骤：加载缺少 `plugin_clear` 的插件
- 预期：加载返回 `NULL`
- 代码：[test_invalid.c](../../src/test/cases/test_invalid.c)
- 平台：Windows、Linux

## PLG-INVALID-002 拒绝无效接口表

- 状态：自动
- 前置：`invalid_api.plg` 已构建
- 步骤：加载函数表为空的插件
- 预期：加载失败并完整回收初始化资源
- 代码：[test_invalid.c](../../src/test/cases/test_invalid.c)
- 平台：Windows、Linux

## PLG-INVALID-003 拒绝不可迁移插件重载

- 状态：自动
- 前置：`no_move.plg` 已构建
- 步骤：尝试热重载未导出 `plugin_move` 的插件
- 预期：返回非零错误码，旧插件保持有效
- 代码：[test_invalid.c](../../src/test/cases/test_invalid.c)
- 平台：Windows、Linux

## PLG-INVALID-004 拒绝限制热重载的接口组

- 状态：自动
- 前置：`restricted.plg` 已构建
- 步骤：尝试热重载接口组 `prop = 1` 的插件
- 预期：返回非零错误码，旧插件保持有效
- 代码：[test_invalid.c](../../src/test/cases/test_invalid.c)
- 平台：Windows、Linux

## PLG-INVALID-005 拒绝空依赖数组的非法依赖描述

- 状态：自动
- 前置：`dependent.plg` 已构建
- 步骤：传入 `depends_count > 0` 但 `depends = NULL` 的依赖描述导入插件
- 预期：返回 `NULL`
- 代码：[test_invalid.c](../../src/test/cases/test_invalid.c)
- 平台：Windows、Linux

## PLG-INVALID-006 拒绝空路径热重载参数

- 状态：自动
- 前置：`lifecycle_v1.plg` 已加载
- 步骤：向 `cc_plugin_reload` 传入空字符串 `""` 作为新插件路径
- 预期：直接返回 `CC_PLUGIN_ERR_PARAM`，且原插件保持可用并可正常释放
- 代码：[test_invalid.c](../../src/test/cases/test_invalid.c)
- 平台：Windows、Linux
